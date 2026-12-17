@echo off
rem run *.bawk files - expected failures - 1st argument is version of wmawk to run
rem IF ERRORLEVEL n is true if errorlevel >=n
rem this had to be used as %errorlevel% was not set as expected in for loop
if "%1"=="" goto noparam:
rem now check all *.bawk files - these are expected to fail to compile. *.bout files contain expected output
set berre=0
set berrc=0
set bfilecnt=0
for %%F in (*.bawk) DO ( 
	echo  file %%F basename is %%~dpnF
	rem give wmawk2 a filename just in case no errors are detected and the script actually runs - otherwise could sit waiting for input from stdin 
	%1 -f %%F mawktest.dat 2> temp.bout1
	if NOT ERRORLEVEL 2 (
		 set /A "berre=berre+1"
		 echo   Error: compiled OK - so errors missed
		)
	rem error messages make name as 1st arg - fix this eg [..\wmawk2: printf1.bawk: line 9: wrong number of arguments to printf, needs 2, has 1 ]
	%1 "{$1=\"wmawk2:\";print}" temp.bout1> temp.bout
	comp %%~dpnF.bout temp.bout /m >NUL
	if ERRORLEVEL 1 (
		 set /A "berrc=berrc+1"
		 echo   Error: error messages different to refernce copy
		)
	set /A "bfilecnt=bfilecnt+1"
	)
echo  %bfilecnt% .bawk files tested
echo   %berre% cases found where compiler did not detect errors
echo   %berrc% cases found differences in error messages vs baseline
if NOT %berre% == 0 goto errorb0
if NOT %berrc% == 0 goto errorb1
echo all OK
exit /b
:noparam
echo Error - missing paramater (wmawk to run)
exit /b
:errorb0
echo Wmawk2 exit code was OK in %berre% cases - which is wrong as errors were expected
exit /b
:errorb1
echo Test failed - incorrect error reporting from wmawk2 in %berrc% cases
exit /b