set year=%date:~6,4%
set month=%date:~3,2%
set day=%date:~0,2%
set vers=%year%.%month%.%day%
set file_name=C27_%vers%.SCNC.ldr

del /Q ..\..\..\Inst\Firmware\SCNC\Current\C27*.ldr

copy .\version\C27.SCNC.ldr ..\..\..\Bin\Firmware\SCNC\
copy .\version\C27.SCNC.ldr ..\..\..\Inst\Firmware\SCNC\
copy .\version\C27.SCNC.ldr ..\..\..\Bin\Firmware\SCNC\Stable\%file_name%
copy .\version\C27.SCNC.ldr ..\..\..\Inst\Firmware\SCNC\Stable\%file_name%
copy .\version\C27.SCNC.ldr ..\..\..\Inst\Firmware\SCNC\Current\%file_name%
copy .\RELEASE_NOTES.txt ..\..\..\Inst\Firmware\SCNC\Current\C27_RELEASE_NOTES.txt
pause