@echo off
rem ============================================
rem  C Primer Plus 全语法学习系统 一键构建脚本
rem  直接双击或运行 build.bat 即可编译
rem ============================================
cd /d "%~dp0"

echo 正在编译 C Primer Plus 全语法学习系统...
gcc -std=c11 -Wall -Wextra -pedantic -O2 -Iinclude src\*.c -o cpp_demo.exe -lm

if errorlevel 1 (
    echo.
    echo 编译失败，请检查上面的错误信息。
    pause
    exit /b 1
)

echo.
echo 编译成功！运行方式：双击 cpp_demo.exe 或输入 cpp_demo
pause
