@echo off
rem basic wmawk2 test batch file - tests wmawk2 version given as param to batch file
rem Written by Peter Miller 21/5/2026
rem 17th Nov 2026 - adds checks on disassembled code not changing
rem 18th Nov 2026 - adds loop that checks *.bawk files - these files have errors that should be detected at compile time
rem 20th Nov 2026 - changed structure so not NOT stop on 1st error - keeps going and counts number of files that have errors
rem 24th Nov 2026 added option 1st param -d to stop testing -Wd (wmawk2 "dump" assembler")
rem warning : print_test.out is a large (1.4GB) file - so one of the temp.out files will be the same size
rem errorlevel==0 is good. <>0 is bad, so use "if not %errorlevel% == 0" (don't use "if %errorlevel% == 1" as many programs return different non-zero values depending on the actual error)
rem Warning - if using IF condition (
rem then even a close ) in an echo command will be considered the end of the IF ! and a later ")" will not give an error
if "%1"=="" goto noparam:
set nodump=0
if "%1"=="-d" (
	shift
	set nodump=1
	)
rem print version we are testing
echo Testing version:
%1 -W version
echo.
rem erre is errors in execution (different output to reference), errc is compilation errors, errd is differences between disassembly and reference
set erre=0
set errc=0
set errd=0
set filecnt=0
rem save start time, note that we need %% in the line below as % by itself is considered a batch file variable
set /A "filecnt=filecnt+1"
%1 "BEGIN{printf \"%%.18g\n\", systime(1)}" >start_time.out
if not %errorlevel% == 0 ( 
	echo errors in awk timing script
	set /A "errc=errc+1" 
	goto error0 
	)
echo testing program on command line
rem note that we need %%d in the line below as %d by itself is considered a batch file variable
%1  "BEGIN{for(i=0;i<10;++i) printf(\"i=%%d\n\",i)}" >temp.out
if not %errorlevel% == 0 ( 
	echo errors in awk script
	set /A "errc=errc+1" 
	goto error0 
	)
comp temp.out commline.out /m >NUL
if not %errorlevel% == 0 ( 
	echo incorrect output produced - different to reference version
	set /A "erre=erre+1" 
	goto error0 
	)
rem now check disassembled output
if %nodump% == 0 (
	%1 -Wd "BEGIN{for(i=0;i<10;++i) printf(\"i=%%d\n\",i)}" >temp.out
	comp temp.out commline.dis /m >NUL
	if not %errorlevel% == 0 ( 
		echo disassembled script different to reference version
		set /A "errd=errd+1" 
		goto error0 
		)
	)
echo  program on command line OK
:error0
echo.

echo testing input and field splitting
set /A "filecnt=filecnt+1"
%1 -f wc.awk mawktest.dat >temp.out
if not %errorlevel% == 0 ( 
	echo errors in awk script
	set /A "errc=errc+1" 
	goto error1 
	)
comp temp.out wc-awk.out /m >NUL
if not %errorlevel% == 0 ( 
	echo 1 incorrect output produced - different to reference version
	set /A "erre=erre+1" 
	goto error1
	)
if %nodump% == 0 (
	%1 -Wd -f wc.awk mawktest.dat >temp.out
	comp temp.out wc.dis /m >NUL
	if not %errorlevel% == 0 ( 
		echo disassembled script different to reference version
		set /A "errd=errd+1" 
		goto error1 
		)
	)

rem now try with stdin redirected
%1 -f wc.awk <mawktest.dat >temp.out
if not %errorlevel% == 0 ( 
	echo errors in awk script
	set /A "errc=errc+1" 
	goto error1 
	)
comp temp.out wc-awk.out /m >NUL
if not %errorlevel% == 0 ( 
	echo 2 incorrect output produced - different to reference version
	set /A "erre=erre+1" 
	goto error1 
	)
rem now try with input piped in
type mawktest.dat | %1 -f wc.awk  >temp.out
if not %errorlevel% == 0 ( 
	echo errors in awk script
	set /A "errc=errc+1" 
	goto error1
	)
comp temp.out wc-awk.out /m >NUL
if not %errorlevel% == 0 ( 
	echo 3 incorrect output produced - different to reference version
	set /A "erre=erre+1" 
	goto error1 
	)
rem now try with different binmodes, wc1 uses printf
rem binmode=0 via command line
%1 -Wb=0 -f wc1.awk mawktest.dat >temp.out
if not %errorlevel% == 0 ( 
	echo errors in awk script
	set /A "errc=errc+1" 
	goto error1 
	)
comp temp.out wc1-awk.out /m >NUL
if not %errorlevel% == 0 ( 
	echo 4 incorrect output produced - different to reference version
	set /A "erre=erre+1" 
	goto error1 
	)
if %nodump% == 0 (
	%1 -Wd -Wb=0 -f wc1.awk mawktest.dat >temp.out
	if not %errorlevel% == 0 ( 
		echo errors in awk script
		set /A "errc=errc+1" 
		goto error1 
		)
	comp temp.out wc1.dis /m >NUL
	if not %errorlevel% == 0 ( 
		echo 5 incorrect output produced - different to reference version
		set /A "erre=erre+1" 
		goto error1 
		)
	)
rem binmode=0 via command line #2
%1 -v BINMODE=0 -f wc1.awk mawktest.dat >temp.out
if not %errorlevel% == 0 ( 
	echo errors in awk script
	set /A "errc=errc+1" 
	goto error1 
	)
comp temp.out wc1-awk.out /m >NUL
if not %errorlevel% == 0 ( 
	echo 6 incorrect output produced - different to reference version
	set /A "erre=erre+1" 
	goto error1 
	)
rem binmode=0 via env variable
set WMAWK2BINMODE=0
%1 -f wc1.awk mawktest.dat >temp.out
if not %errorlevel% == 0 ( 
	echo errors in awk script
	set /A "errc=errc+1" 
	goto error1 
	)
comp temp.out wc1-awk.out /m >NUL
if not %errorlevel% == 0 ( 
	echo 7 incorrect output produced - different to reference version
	set /A "erre=erre+1" 
	goto error1 
	)
set WMAWK2BINMODE=
rem now try binmode=6 , this should match wc1-awk.out
rem binmode=6 via command line
%1 -Wb=6 -f wc1.awk mawktest.dat >temp.out
if not %errorlevel% == 0 ( 
	echo errors in awk script
	set /A "errc=errc+1" 
	goto error1 
	)
comp temp.out wc1-awk-binmode6.out /m >NUL
if not %errorlevel% == 0 ( 
	echo 8 incorrect output produced - different to reference version
	set /A "erre=erre+1" 
	goto error1 
	)
rem binmode=6 via command line #2
%1 -v BINMODE=6 -f wc1.awk mawktest.dat >temp.out
if not %errorlevel% == 0 ( 
	echo errors in awk script
	set /A "errc=errc+1" 
	goto error1 
	)
comp temp.out wc1-awk-binmode6.out /m >NUL
if not %errorlevel% == 0 ( 
	echo 9 incorrect output produced - different to reference version
	set /A "erre=erre+1" 
	goto error1 
	)
rem binmode=6 via env variable
set WMAWK2BINMODE=6
%1 -f wc1.awk mawktest.dat >temp.out
if not %errorlevel% == 0 ( 
	echo errors in awk script
	set /A "errc=errc+1" 
	goto error1 
	)
comp temp.out wc1-awk-binmode6.out /m >NUL
if not %errorlevel% == 0 ( 
	echo 10 incorrect output produced - different to reference version
	set /A "erre=erre+1" 
	goto error1 
	)
set WMAWK2BINMODE=0
rem binmode=6 via command line (check we override env variable)
%1 -Wb=6 -f wc1.awk mawktest.dat >temp.out
if not %errorlevel% == 0 ( 
	echo errors in awk script
	set /A "errc=errc+1" 
	goto error1 
	)
comp temp.out wc1-awk-binmode6.out /m >NUL
if not %errorlevel% == 0 ( 
	echo 11 incorrect output produced - different to reference version
	set /A "erre=erre+1" 
	goto error1 
	)
rem binmode=6 via command line #2
%1 -v BINMODE=6 -f wc1.awk mawktest.dat >temp.out
if not %errorlevel% == 0 ( 
	echo errors in awk script
	set /A "errc=errc+1" 
	goto error1 
	)
comp temp.out wc1-awk-binmode6.out /m >NUL
if not %errorlevel% == 0 ( 
	echo 12 incorrect output produced - different to reference version
	set /A "erre=erre+1" 
	goto error1 
	)
set WMAWK2BINMODE=
echo  input and field splitting OK
:error1
echo.
 
echo testing regular expression matching
set /A "filecnt=filecnt+1"
%1 -f reg0.awk mawktest.dat > temp.out
if not %errorlevel% == 0 ( 
	echo errors in awk script
	set /A "errc=errc+1" 
	goto error2 
	)
rem all outputs are merged into 1 file (temp.out) then checked at end of this section (so we must use temp.dis below to avoid overwriting this)
if %nodump% == 0 (
	%1 -Wd -f reg0.awk mawktest.dat > temp.dis
	comp temp.dis reg0.dis /m >NUL
	if not %errorlevel% == 0 ( 
		echo disassembled script different to reference version
		set /A "errd=errd+1" 
		goto error2 
		)
	)
%1 -f reg1.awk mawktest.dat >> temp.out
if not %errorlevel% == 0 ( 
	echo errors in awk script
	set /A "errc=errc+1" 
	goto error2 
	)
rem all outputs are merged into 1 file (temp.out) then checked at end of this section
if %nodump% == 0 (
	%1 -Wd -f reg1.awk mawktest.dat > temp.dis
	comp temp.dis reg1.dis /m >NUL
	if not %errorlevel% == 0 ( 
		echo disassembled script different to reference version
		set /A "errd=errd+1" 
		goto error2 
		)
	)
%1 -f reg2.awk mawktest.dat >> temp.out
if not %errorlevel% == 0 ( 
	echo errors in awk script
	set /A "errc=errc+1" 
	goto error2 
	)
rem all outputs are merged into 1 file (temp.out) then checked at end of this section
if %nodump% == 0 (
	%1 -Wd -f reg2.awk mawktest.dat > temp.dis
	comp temp.dis reg2.dis /m >NUL
	if not %errorlevel% == 0 ( 
		echo disassembled script different to reference version
		set /A "errd=errd+1" 
		goto error2 
		)
	)
%1 -f reg3.awk mawktest.dat >> temp.out
if not %errorlevel% == 0 ( 
	echo errors in awk script
	set /A "errc=errc+1" 
	goto error2 
	)
rem all outputs are merged into 1 file (temp.out) then checked here
comp temp.out reg-awk.out /m >NUL
if not %errorlevel% == 0 ( 
	echo incorrect output produced - different to reference version
	set /A "erre=erre+1" 
	goto error2 
	)
if %nodump% == 0 (
	%1 -Wd -f reg3.awk mawktest.dat > temp.dis
	comp temp.dis reg3.dis /m >NUL
	if not %errorlevel% == 0 ( 
		echo disassembled script different to reference version
		set /A "errd=errd+1" 
		goto error2 
		)
	)
echo  regular expression matching OK
:error2
echo.

echo testing arrays and flow of control
set /A "filecnt=filecnt+1"
%1 -f wfrq0.awk mawktest.dat > temp.out
if not %errorlevel% == 0 ( 
	echo errors in awk script
	set /A "errc=errc+1" 
	goto error3 
	)
comp temp.out wfrq-awk.out /m >NUL
if not %errorlevel% == 0 ( 
	echo incorrect output produced - different to reference version
	set /A "erre=erre+1" 
	goto error3 
	)
if %nodump% == 0 (	
	%1 -Wd -f wfrq0.awk mawktest.dat > temp.out
	comp temp.out wfrq0.dis /m >NUL
	if not %errorlevel% == 0 ( 
		echo disassembled script different to reference version
		set /A "errd=errd+1" 
		goto error3 
		)
	)
echo  array test OK
:error3
echo.

echo testing input/output with pipes
set /A "filecnt=filecnt+1"
%1 -f pipetest.awk  > temp.out
if not %errorlevel% == 0 ( 
	echo errors in awk script
	set /A "errc=errc+1" 
	goto error4 
	)
comp temp.out pipetest.out /m >NUL
if not %errorlevel% == 0 ( 
	echo incorrect output produced - different to reference version
	set /A "erre=erre+1" 
	goto error4 
	)
if %nodump% == 0 (
	%1 -Wd -f pipetest.awk  > temp.out
	comp temp.out pipetest.dis /m >NUL
	if not %errorlevel% == 0 ( 
		echo disassembled script different to reference version
		set /A "errd=errd+1" 
		goto error4 
		)
	)
echo  input/output with pipes test OK
:error4
echo.

echo testing function calls and general stress test
rem have to use gdecl.awk as gawk does not like \'s in decl.awk (not enough!)
set /A "filecnt=filecnt+1"
%1 -f ..\examples\gdecl.awk mawktest.dat >temp.out
if not %errorlevel% == 0 ( 
	echo errors in awk script
	set /A "errc=errc+1" 
	goto error5 
	)
comp temp.out decl-awk.out /m >NUL
if not %errorlevel% == 0 ( 
	echo incorrect output produced - different to reference version
	set /A "erre=erre+1" 
	goto error5
	)
if %nodump% == 0 (
	%1 -Wd -f ..\examples\decl.awk mawktest.dat >temp.out
	comp temp.out decl.dis /m >NUL
	if not %errorlevel% == 0 ( 
		echo disassembled script different to reference version
		set /A "errd=errd+1" 
		goto error5 
		)
	)
echo  general stress test passed
:error5
echo.

echo testing floating point exceptions
set /A "filecnt=filecnt+1"
%1 -f fpetest1.awk >temp.out
if not %errorlevel% == 0 ( 
	echo errors in awk script
	set /A "errc=errc+1" 
	goto error6 
	)
comp temp.out fpetest1.out /m >NUL
if not %errorlevel% == 0 ( 
	echo incorrect output produced - different to reference version
	set /A "erre=erre+1" 
	goto error6 
	)
if %nodump% == 0 (
	%1 -Wd -f fpetest1.awk >temp.out
	comp temp.out fpetest1.dis /m >NUL
	if not %errorlevel% == 0 ( 
		echo disassembled script different to reference version
		set /A "errd=errd+1" 
		goto error6 
		)
	)
%1 -f fpetest2.awk >temp.out
if not %errorlevel% == 0 ( 
	echo errors in awk script
	set /A "errc=errc+1" 
	goto error6
	)
comp temp.out fpetest2.out /m >NUL
if not %errorlevel% == 0 ( 
	echo incorrect output produced - different to reference version
	set /A "erre=erre+1" 
	goto error6 
	)
if %nodump% == 0 (
	%1 -Wd -f fpetest2.awk >temp.out
	comp temp.out fpetest2.dis /m >NUL
	if not %errorlevel% == 0 ( 
		echo disassembled script different to reference version
		set /A "errd=errd+1" 
		goto error6 
		)
	)
rem fpetest3 should create a nan - the format for this changed with 2v1 from "nan" to "-nan(ind)"
%1 -f fpetest3.awk >temp.out
if not %errorlevel% == 0 ( 
	echo errors in awk script
	set /A "errc=errc+1" 
	goto error6 
	)
comp temp.out fpetest3.out /m >NUL
if %errorlevel%==0 goto ok6
rem if files not identical, check line includes "nan"
find "nan" temp.out >NUL
if not %errorlevel% == 0 ( 
	echo incorrect output produced - different to reference version
	set /A "erre=erre+1" 
	goto error6 
	)
:ok6
if %nodump% == 0 (
	%1 -Wd -f fpetest3.awk >temp.out
	comp temp.out fpetest3.dis /m >NUL
	if not %errorlevel% == 0 ( 
		echo disassembled script different to reference version
		set /A "errd=errd+1" 
		goto error6 
		)
	)
echo  floating point exceptions test passed
:error6
echo.

echo testing stdin,stdout and stderr
set /A "filecnt=filecnt+1"
echo 1 2 3 | %1 -f stdin.awk  >temp1.out 2>temp2.out
if not %errorlevel% == 0 ( 
	echo errors in awk script
	set /A "errc=errc+1" 
	goto error7 
	)
comp temp1.out stdin1.out /m >NUL
if not %errorlevel% == 0 ( 
	echo incorrect output produced - different to reference version
	set /A "erre=erre+1" 
	goto error7 
	)
comp temp2.out stdin2.out /m >NUL
if not %errorlevel% == 0 ( 
	echo incorrect output produced - different to reference version
	set /A "erre=erre+1" 
	goto error7 
	)
del temp1.out
del temp2.out
if %nodump% == 0 (
	%1 -Wd -f stdin.awk >temp.out
	comp temp.out stdin.dis /m >NUL
	if not %errorlevel% == 0 ( 
		echo disassembled script different to reference version
		set /A "errd=errd+1" 
		goto error7 
		)
	)
echo  stdin,stdout and stderr test passed
:error7
echo.

echo test/time print,printf,sprintf and casting numbers to strings in awk program
set /A "filecnt=filecnt+1"
echo will print *'s relatively slowly... to match line below:
echo ***********
%1 -f print_test.awk >temp.out
if not %errorlevel% == 0 ( 
	echo errors in awk script
	set /A "errc=errc+1" 
	goto error8 
	)
comp temp.out print_test.out /m >NUL
if not %errorlevel% == 0 ( 
	echo incorrect output produced - different to reference version
	set /A "erre=erre+1" 
	goto error8 
	)
if %nodump% == 0 (
	%1 -Wd -f print_test.awk >temp.out
	comp temp.out print_test.dis /m >NUL
	if not %errorlevel% == 0 ( 
		echo disassembled script different to reference version
		set /A "errd=errd+1" 
		goto error8 
		)
	)
echo  test/time print,printf,sprintf and casting numbers to strings test passed
:error8
echo.

echo testing use of unicode characters
set /A "filecnt=filecnt+1"
rem program uses the environ variable below, and also uses/checks unicode.awk in the awk library
set wmawk2-env="Unicode$£€test"
%1 -f D:\AWK-library\unicode.awk -f Unicode$£€test.awk -- Dollar Pound Euro $ £ € >temp.out
if not %errorlevel% == 0 ( 
	echo errors in awk script
	set /A "errc=errc+1" 
	goto error9 
	)
comp temp.out Unicode$£€test.out /m >NUL
if not %errorlevel% == 0 ( 
	echo incorrect output produced - different to reference version
	set /A "erre=erre+1" 
	goto error9 
	)
if %nodump% == 0 (
	%1 -Wd -f D:\AWK-library\unicode.awk -f Unicode$£€test.awk -- Dollar Pound Euro $ £ € >temp.out
	comp temp.out Unicode.dis /m >NUL
	if not %errorlevel% == 0 ( 
		echo disassembled script different to reference version
		set /A "errd=errd+1" 
		goto error9 
		)
	)
echo  use of unicode characters test passed
:error9
echo.

echo testing reading a large file
set /A "filecnt=filecnt+1"
rem mainly a speed test, but does check reading numbers
%1 -f min-max-avg.awk print_test.out >temp.out
if not %errorlevel% == 0 ( 
	echo errors in awk script
	set /A "errc=errc+1" 
	goto error10 
	)
comp temp.out min-max-avg.out /m >NUL
if not %errorlevel% == 0 ( 
	echo incorrect output produced - different to reference version
	set /A "erre=erre+1" 
	goto error10 
	)
if %nodump% == 0 (	
	%1 -Wd -f min-max-avg.awk print_test.out >temp.out
	comp temp.out min-max-avg.dis /m >NUL
	if not %errorlevel% == 0 ( 
		echo disassembled script different to reference version
		set /A "errd=errd+1" 
		goto error10 
		)
	)
echo  reading a large file test passed
:error10
echo.

echo stress test of memory allocation 
set /A "filecnt=filecnt+1"
echo will print 6 *'s (slowly!) to match line below:
echo ******
rem mainly a memory allocation test, but does check a lot of functionality including recursive function calls in qsort and loading multiple programs 
%1 -f D:\AWK-library\median.awk -f D:\AWK-library\qsort.awk -f D:\AWK-library\prand.awk -f median_test.awk >temp.out
if not %errorlevel% == 0 ( 
	echo errors in awk script
	set /A "errc=errc+1" 
	goto error11 
	)
comp temp.out median_test.out /m >NUL
if not %errorlevel% == 0 ( 
	echo incorrect output produced - different to reference version
	set /A "erre=erre+1" 
	goto error11 
	)
if %nodump% == 0 (	
	%1 -Wd -f D:\AWK-library\median.awk -f D:\AWK-library\qsort.awk -f D:\AWK-library\prand.awk -f median_test.awk >temp.out
	comp temp.out median_test.dis /m >NUL
	if not %errorlevel% == 0 ( 
		echo disassembled script different to reference version
		set /A "errd=errd+1" 
		goto error11 
		)
	)
echo  stress test of memory allocation passed
:error11
echo.

echo test string handling , maths and time/date functions 
set /A "filecnt=filecnt+1"
%1 -f D:\AWK-library\strftime.awk  -f strftime_test.awk >temp.out
if not %errorlevel% == 0 ( 
	echo errors in awk script
	set /A "errc=errc+1" 
	goto error12 
	)
comp temp.out strftime_test.out /m >NUL
if not %errorlevel% == 0 ( 
	echo incorrect output produced - different to reference version
	set /A "erre=erre+1" 
	goto error12
	)
if %nodump% == 0 (
	%1 -Wd -f D:\AWK-library\strftime.awk  -f strftime_test.awk >temp.out
	comp temp.out strftime_test.dis /m >NUL
	if not %errorlevel% == 0 ( 
		echo disassembled script different to reference version
		set /A "errd=errd+1" 
		goto error12 
		)
	)
echo  test of string handling , maths and time/date functions  passed
:error12
echo.

echo testing bit manipulation functions  
set /A "filecnt=filecnt+1"
%1  -f bits_test.awk >temp.out
if not %errorlevel% == 0 ( 
	echo errors in awk script
	set /A "errc=errc+1" 
	goto error13 
	)
comp temp.out bits_test.out /m >NUL
if not %errorlevel% == 0 ( 
	echo incorrect output produced - different to reference version
	set /A "erre=erre+1" 
	goto error13 
	)
if %nodump% == 0 (
	%1  -Wd -f bits_test.awk >temp.out
	comp temp.out bits_test.dis /m >NUL
	if not %errorlevel% == 0 ( 
		echo disassembled script different to reference version
		set /A "errd=errd+1" 
		goto error13 
		)
	)
echo  test of  bit manipulation functions  passed
:error13
echo.

echo testing misc functions not already tested 
set /A "filecnt=filecnt+1"
%1  -f miscfun_test.awk >temp.out
if not %errorlevel% == 0 ( 
	echo errors in awk script
	set /A "errc=errc+1" 
	goto error14 
	)
comp temp.out miscfun_test.out /m >NUL
if not %errorlevel% == 0 ( 
	echo incorrect output produced - different to reference version
	set /A "erre=erre+1" 
	goto error14 
	)
if %nodump% == 0 (	
	%1  -Wd -f miscfun_test.awk >temp.out
	comp temp.out miscfun_test.dis /m >NUL
	if not %errorlevel% == 0 ( 
		echo disassembled script different to reference version
		set /A "errd=errd+1" 
		goto error14 
		)
	)
echo  test of misc functions not already tested passed
:error14
echo.

echo uniq-words1.awk - using FS on a large file
set /A "filecnt=filecnt+1"
%1  -f uniq-words1.awk print_test.out >temp.out
if not %errorlevel% == 0 ( 
	echo errors in awk script
	set /A "errc=errc+1" 
	goto error15 
	)
comp temp.out uniq-words.out /m >NUL
if not %errorlevel% == 0 ( 
	echo incorrect output produced - different to reference version
	set /A "erre=erre+1" 
	goto error15 
	)
if %nodump% == 0 (
	%1  -Wd -f uniq-words1.awk print_test.out >temp.out
	comp temp.out uniq-words1.dis /m >NUL
	if not %errorlevel% == 0 ( 
		echo disassembled script different to reference version
		set /A "errd=errd+1" 
		goto error15 
		)
	)
echo   uniq-words1.awk - using FS test passed
:error15
echo.

echo uniq-words2.awk - using RS on a large file
set /A "filecnt=filecnt+1"
rem RS is changed by BINMODE so check with 2 values of BINMODE, default(1) and 0
echo  with BINMODE=0
%1  -v BINMODE=0 -f uniq-words2.awk print_test.out >temp.out
if not %errorlevel% == 0 ( 
	echo errors in awk script
	set /A "errc=errc+1" 
	goto error16 
	)
comp temp.out uniq-words.out /m >NUL
if not %errorlevel% == 0 ( 
	echo incorrect output produced - different to reference version
	set /A "erre=erre+1" 
	goto error16 
	)
if %nodump% == 0 (
	%1  -Wd -v BINMODE=0 -f uniq-words2.awk print_test.out >temp.out
	comp temp.out uniq-words2.dis /m >NUL
	if not %errorlevel% == 0 ( 
		echo disassembled script different to reference version
		set /A "errd=errd+1" 
		goto error16 
		)
	)
echo  with BINMODE=1
%1  -v BINMODE=1 -f uniq-words2.awk print_test.out >temp.out
if not %errorlevel% == 0 ( 
	echo errors in awk script
	set /A "errc=errc+1" 
	goto error16 
	)
comp temp.out uniq-words.out /m >NUL
if not %errorlevel% == 0 ( 
	echo incorrect output produced - different to reference version
	set /A "erre=erre+1" 
	goto error16 
	)
echo   uniq-words2.awk - using RS test passed
:error16
echo.

echo asort_test.awk - testing asort() and asorti() builtin functions
set /A "filecnt=filecnt+1"
%1  -f ..\..\..\AWK-library\qsort.awk -f  ..\..\..\AWK-library\prand.awk -f asort_test.awk >temp.out
if not %errorlevel% == 0 ( 
	echo errors in awk script
	set /A "errc=errc+1" 
	goto error17 
	)
comp temp.out asort_test.out  /m >NUL
if not %errorlevel% == 0 ( 
	echo incorrect output produced - different to reference version
	set /A "erre=erre+1" 
	goto error17 
	)
if %nodump% == 0 (
	%1  -Wd -f ..\..\..\AWK-library\qsort.awk -f  ..\..\..\AWK-library\prand.awk -f asort_test.awk >temp.out
	comp temp.out asort_test.dis  /m >NUL
	if not %errorlevel% == 0 ( 
		echo disassembled script different to reference version
		set /A "errd=errd+1" 
		goto error17 
		)
	)
echo   asort_test.awk - asort() and asorti() builtin functions test passed
:error17
echo.

echo cmp.awk - testing comparison operators with all combinations of number (including +/-inf and nan) and string 
set /A "filecnt=filecnt+1"
%1   -f cmp.awk >temp.out
if not %errorlevel% == 0 ( 
	echo errors in awk script
	set /A "errc=errc+1" 
	goto error18 
	)
comp temp.out cmp.out  /m >NUL
if not %errorlevel% == 0 ( 
	echo incorrect output produced - different to reference version
	set /A "erre=erre+1" 
	goto error18 
	)
if %nodump% == 0 (
	%1  -Wd -f cmp.awk >temp.out
	comp temp.out cmp.dis  /m >NUL
	if not %errorlevel% == 0 ( 
		echo disassembled script different to reference version
		set /A "errd=errd+1" 
		goto error18 
		)
	)
echo  cmp.awk - comparison operators with all combinations of number (including inf and nan) and string - Test passed
:error18
echo.

rem now check all *.bawk files - these are expected to fail to compile. *.bout files contain expected output
echo Now testing *.bawk files which should all fail with compilation errors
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

echo.
%1 "{print \"Total test time was\",systime(1)-$1,\"secs\"}" start_time.out
echo Results:
echo  %filecnt% .awk files tested
echo   %errc% cases found where compiler (incorrectly) detected errors
echo   %erre% cases found differences in output from execution vs baseline
echo  %bfilecnt% .bawk files tested
echo   %berre% cases found where compiler did not detect errors that were present
echo   %berrc% cases found differences in error messages vs baseline
set /A "toterrs=erre+errc+berre+berrc"
if NOT %toterrs% == 0 goto errors
echo.
echo All tests passed
del temp.out
del start_time.out
exit /b

:noparam
echo Error - missing paramater (wmawk to run) optional 1st param is -d to stop testing -Wd (Wmawk2 assembler dump of script)
exit /b
:errors
echo A total of %toterrs% errors found
exit /b
