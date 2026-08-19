import os
import subprocess
import threading
import queue
import platform

from flask import Flask, render_template
from flask_socketio import SocketIO

app = Flask(__name__)
app.config["SECRET_KEY"] = "secret!"

socketio = SocketIO(
    app,
    cors_allowed_origins="*",
    async_mode="threading"
)

running_process = None
output_queue = None


@app.route("/")
def index():
    return render_template("index.html")


def enqueue_output(out, q):
    try:
        for line in iter(out.readline, ''):
            q.put(line)
    except Exception:
        pass
    finally:
        try:
            out.close()
        except:
            pass


@socketio.on("run_code")
def handle_run_code(data):
    global running_process, output_queue

    code = data.get("code", "")
    temp_filename = "temp_code.wkd"

    with open(temp_filename, "w", encoding="utf-8") as f:
        f.write(code)

    try:
        if running_process and running_process.poll() is None:
            try:
                if platform.system() == "Windows":
                    subprocess.run(["taskkill", "/F", "/T", "/PID", str(running_process.pid)], capture_output=True)
                else:
                    running_process.kill()
            except Exception:
                pass
            running_process = None

        env = os.environ.copy()
        env["PYTHONUNBUFFERED"] = "1"

        running_process = subprocess.Popen(
            ["wicked.exe", temp_filename],
            stdin=subprocess.PIPE,
            stdout=subprocess.PIPE,
            stderr=subprocess.STDOUT,
            text=True,
            encoding="utf-8",
            errors="replace",
            env=env
        )

        output_queue = queue.Queue()
        t = threading.Thread(target=enqueue_output, args=(running_process.stdout, output_queue), daemon=True)
        t.start()

        def emit_output_loop():
            global running_process, output_queue
            while running_process and running_process.poll() is None:
                try:
                    while True:
                        if output_queue.empty():
                            break
                        line = output_queue.get_nowait()
                        socketio.emit("output", {"data": line})
                except queue.Empty:
                    pass
                threading.Event().wait(0.02)
            
            try:
                while output_queue and not output_queue.empty():
                    line = output_queue.get_nowait()
                    socketio.emit("output", {"data": line})
            except queue.Empty:
                pass

            socketio.emit("finished")

        threading.Thread(target=emit_output_loop, daemon=True).start()

    except Exception as e:
        socketio.emit("output", {"data": f"\nExecution Error : {str(e)}\n"})
        running_process = None
        socketio.emit("finished")


@socketio.on("user_input")
def handle_user_input(data):
    global running_process

    if not running_process or running_process.poll() is not None:
        return

    user_input = data.get("input", "")

    try:
        running_process.stdin.write(user_input + "\n")
        running_process.stdin.flush()
    except Exception as e:
        socketio.emit("output", {"data": f"\nInput Error : {str(e)}\n"})


@socketio.on("stop_code")
def handle_stop_code():
    global running_process, output_queue
    try:
        if running_process and running_process.poll() is None:
            pid = running_process.pid
            if platform.system() == "Windows":
                subprocess.run(["taskkill", "/F", "/T", "/PID", str(pid)], capture_output=True)
            else:
                running_process.kill()
        
        if output_queue:
            try:
                while not output_queue.empty():
                    output_queue.get_nowait()
            except:
                pass

        socketio.emit("output", {"data": "\n--- Execution Stopped ---\n"})
    except Exception as e:
        print(f"Stop Error: {e}")
    finally:
        running_process = None
        socketio.emit("finished")


if __name__ == "__main__":
    print("======================================")
    print("🔥 Wicked IDE Server Started")
    print("http://127.0.0.1:5000")
    print("======================================")

    socketio.run(
        app,
        debug=True,
        port=5000
    )