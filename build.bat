@echo off

set EXE_FILE_NAME=breakout

set WORKING_DIR=%~dp0
set SOURCE_DIR=%WORKING_DIR%src
set BUILD_DIR=%WORKING_DIR%build

if exist "%BUILD_DIR%" (
	rmdir %BUILD_DIR% /s /q
	mkdir %BUILD_DIR%
) else (
	mkdir %BUILD_DIR%
)

set __Win32_INCLUDES=-luser32 -lgdi32 -luser32

clang -std=c17 %__WIN32_INCLUDES% %SOURCE_DIR%\*.c -o %BUILD_DIR%\%EXE_FILE_NAME%.exe
