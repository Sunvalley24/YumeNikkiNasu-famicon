@echo off
C:\cc65\bin\cc65.exe -Oirs main.c --add-source
C:\cc65\bin\ca65.exe crt0.s
C:\cc65\bin\ca65.exe main.s
C:\cc65\bin\ld65.exe -C nes.cfg -o nasu.nes crt0.o main.o
pause
