//==================================================
//              SOCKET CONNECTION
//==================================================

const socket = io();

//==================================================
//              DOM ELEMENTS
//==================================================

const codeBox = document.getElementById("code");
const outputBox = document.getElementById("output");
const termInput = document.getElementById("term-input");
const filename = document.getElementById("filename");
const currentFile = document.getElementById("currentFile");
const lineNumbers = document.getElementById("lineNumbers");
const runBtn = document.getElementById("runBtn");
const statusText = document.getElementById("status-text");

let isRunning = false;

//==================================================
//              STATUS MANAGEMENT
//==================================================

function setStatus(type, text) {
    document.body.classList.remove("ready", "running", "error");
    document.body.classList.add(type);
    statusText.textContent = text;
}

// Initial Status
setStatus("ready", "Ready");

//==================================================
//         UPDATE FILE NAME & TITLE
//==================================================

function updateFileName() {
    const name = filename.value;
    currentFile.textContent = name;
    document.title = `${name} - @Wicked IDE`;
}

filename.addEventListener("input", updateFileName);

//==================================================
//              LINE NUMBER HANDLING
//==================================================

function updateLineNumbers() {
    const count = codeBox.value.split("\n").length;
    let numbers = "";
    for (let i = 1; i <= count; i++) {
        numbers += i + "<br>";
    }
    lineNumbers.innerHTML = numbers;
}

codeBox.addEventListener("input", updateLineNumbers);
codeBox.addEventListener("scroll", () => {
    lineNumbers.scrollTop = codeBox.scrollTop;
});

//==================================================
//              TAB SUPPORT
//==================================================

codeBox.addEventListener("keydown", function (e) {
    if (e.key === "Tab") {
        e.preventDefault();
        const start = codeBox.selectionStart;
        const end = codeBox.selectionEnd;

        codeBox.value =
            codeBox.value.substring(0, start) +
            "    " +
            codeBox.value.substring(end);

        codeBox.selectionStart = codeBox.selectionEnd = start + 4;
        updateLineNumbers();
    }
});

//==================================================
//              RUN CODE
//==================================================

function runCode() {
    outputBox.innerHTML = "";
    isRunning = true; 
    setStatus("running", "Running...");
    runBtn.disabled = true;
    runBtn.innerHTML = '<i class="fa-solid fa-spinner fa-spin"></i> Running';

    socket.emit("run_code", {
        filename: filename.value,
        code: codeBox.value
    });

    termInput.focus();
}

//==================================================
//              STOP CODE (FIXED)
//==================================================

function stopCode() {
    isRunning = false; 
    socket.emit("stop_code");

    outputBox.innerHTML += "<br><span style='color: #e74c3c;'>--- Execution Stopped by Mahrab ---</span><br>";
    outputBox.scrollTop = outputBox.scrollHeight;

    setStatus("ready", "Ready");
    runBtn.disabled = false;
    runBtn.innerHTML = '<i class="fa-solid fa-play"></i> Run';
}

//==================================================
//              SOCKET EVENTS
//==================================================

socket.on("output", function (msg) {
    if (!isRunning) return;

    const formattedMsg = msg.data
        .replace(/ /g, '&nbsp;')
        .replace(/\n/g, '<br>');
        
    outputBox.innerHTML += formattedMsg;
    outputBox.scrollTop = outputBox.scrollHeight;
});

socket.on("finished", function () {
    isRunning = false;
    setStatus("ready", "Ready");
    runBtn.disabled = false;
    runBtn.innerHTML = '<i class="fa-solid fa-play"></i> Run';
});

//==================================================
//              TERMINAL INPUT
//==================================================

function handleKeyPress(e) {
    if (e.key === "Enter") {
        const value = termInput.value;
        const escapedValue = value.replace(/ /g, '&nbsp;').replace(/</g, '&lt;').replace(/>/g, '&gt;');
        
        outputBox.innerHTML += escapedValue + "<br>";
        outputBox.scrollTop = outputBox.scrollHeight;

        socket.emit("user_input", {
            input: value
        });

        termInput.value = "";
    }
}

//==================================================
//              UTILITY FUNCTIONS
//==================================================

function clearTerminal() {
    outputBox.innerHTML = `
    <div class="terminal-banner">
        <span>🔥 @Wicked Interactive Terminal</span>
    </div>
    `;
}

function copyCode() {
    navigator.clipboard.writeText(codeBox.value).then(function () {
        setStatus("ready", "Code Copied");
        setTimeout(function () {
            setStatus("ready", "Ready");
        }, 1500);
    });
}

function saveFile() {
    const blob = new Blob([codeBox.value], { type: "text/plain" });
    const url = URL.createObjectURL(blob);
    const a = document.createElement("a");
    a.href = url;
    a.download = filename.value;
    document.body.appendChild(a);
    a.click();
    document.body.removeChild(a);
    URL.revokeObjectURL(url);
}

function scrollOutput() {
    outputBox.scrollTop = outputBox.scrollHeight;
}

function focusTerminal() {
    termInput.focus();
}

clearTerminal();

//==================================================
//              GLOBAL KEYBOARD SHORTCUTS
//==================================================

document.addEventListener("keydown", function (e) {
    if (e.ctrlKey && e.key === "Enter") {
        e.preventDefault();
        runCode();
    }
    else if (e.ctrlKey && e.key.toLowerCase() === "s") {
        e.preventDefault();
        saveFile();
    }
    else if (e.ctrlKey && e.shiftKey && e.key.toLowerCase() === "c") {
        e.preventDefault();
        copyCode();
    }
    else if (e.ctrlKey && e.key.toLowerCase() === "l") {
        e.preventDefault();
        clearTerminal();
    }
    else if (e.ctrlKey && e.shiftKey && e.key.toLowerCase() === "r") {
        e.preventDefault();
        runCode();
    }
    else if (e.ctrlKey && e.shiftKey && e.key.toLowerCase() === "x") {
        e.preventDefault();
        stopCode();
    }
});

//==================================================
//              DRAG & DROP FILE SUPPORT
//==================================================

document.addEventListener("dragover", function (e) {
    e.preventDefault();
});

document.addEventListener("drop", function (e) {
    e.preventDefault();
    const file = e.dataTransfer.files[0];
    if (!file) return;

    const reader = new FileReader();
    reader.onload = function (event) {
        codeBox.value = event.target.result;
        filename.value = file.name;
        updateFileName();
        updateLineNumbers();
    };
    reader.readAsText(file);
});

//==================================================
//              WINDOW EVENTS & STARTUP
//==================================================

window.addEventListener("resize", updateLineNumbers);

window.addEventListener("load", function () {
    updateLineNumbers();
    updateFileName();
    codeBox.focus();
});