@echo off
cd /d "%~dp0"
set "PATH=C:\msys64\ucrt64\bin;%PATH%"
if not exist "C:\msys64\ucrt64\bin\g++.exe" (
 echo No se encontro el compilador de MSYS2 UCRT64.
 echo Instala GCC y SFML desde la terminal MSYS2 UCRT64.
 pause
 exit /b 1
)
"C:\msys64\ucrt64\bin\g++.exe" puzzle8_sfml.cpp -std=c++17 -O2 -o puzzle8.exe -lsfml-graphics -lsfml-window -lsfml-audio -lsfml-system
if errorlevel 1 (
 echo Error de compilacion. Verifica que SFML 3 este instalado en UCRT64.
 pause
 exit /b 1
)
.\puzzle8.exe
if errorlevel 1 pause
