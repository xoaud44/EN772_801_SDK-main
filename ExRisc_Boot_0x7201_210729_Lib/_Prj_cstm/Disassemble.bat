@echo off
path = C:\eyenix\cygwin\bin;%PATH%
make dis
echo.
WordDetection "output\ExRisc_Boot.dis" ".ispm_text" 0
pause