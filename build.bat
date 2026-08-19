@echo off

echo =================================
echo      Building Wicked Language
echo =================================


echo.
echo [1/4] Generating Parser...

bison -d parser.y


if errorlevel 1 (
    echo Bison failed!
    pause
    exit /b
)



echo.
echo [2/4] Generating Lexer...

flex lexer.l


if errorlevel 1 (
    echo Flex failed!
    pause
    exit /b
)



echo.
echo [3/4] Compiling...

gcc ^
-finput-charset=UTF-8 ^
-fexec-charset=UTF-8 ^
main.c ^
parser.tab.c ^
lex.yy.c ^
symbol_table.c ^
-o wicked.exe


if errorlevel 1 (
    echo Compilation failed!
    pause
    exit /b
)



echo.
echo =================================
echo       Build Successful!
echo       Output: wicked.exe
echo =================================


pause

