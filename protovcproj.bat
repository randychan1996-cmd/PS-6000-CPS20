@echo off
echo Setting up project ...

call %CPS_ROOT%\CPS\compile\pre_pro2vcproj.bat

echo -- qmake -tp vc -o dmsimulator.vcxproj dmsimulator.pro
qmake -tp vc -o dmsimulator.vcxproj dmsimulator.pro

rem
rem if app,use bellow:
rem echo -- qmake -t vcapp
rem qmake -t vcapp
rem
rem if mutil pro:
rem qmake -tp vc -o name1.vcxproj name1.pro
rem
echo qmake for vcxproj finished!

call %CPS_ROOT%\CPS\compile\post_pro2vcproj.bat

rem pause
