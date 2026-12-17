# wmawk2

This is a port of mawk 1.9.9.6 to windows. A 64 bit windows executable is included with the release.

It was created because the version on github ( https://github.com/mikebrennan000/mawk-2 ) 
did not compile for windows when using tdm-gcc 9.2.2, and when these issues were resolved the system command did not work.

The systime function was also added as this useful and is now common in other awk implementations and this function cannot be implemented as an awk script.
3v0 adds bit manipulation functions, mktime(), strftime(), asort() and asorti() functions, BINMODE and Octal constants in Wawk2 scripts. The sort functions in particular are extremely fast (using the functions in https://github.com/p-j-miller/yasort-and-yamedian ).

As the main reason for using mawk is its speed and the tdm-gcc 9.2.2 implementation of strtod() is slow, this version also uses the much faster version from https://github.com/p-j-miller/ya-sprintf .

If you compile from source you can decide what additions are used with #defines see config.h 

wmawk2 has been heavily used and has been periodically checked against other versions of awk where it has been found to give identical answers much faster.

The wmawk2.dev file is a project file for the dev-c++ ide which is the simplest way to recompile wmawk2.

Please read the manual in the man directory which has been updated for this version and includes more information on installation and use.
## VERSIONS
Version 1.0 was the first public release. This was compiled with TDM-GCC 9.2.0, and uses MSVCRT as runtime library, which is available on all versions of Windows (but may need to be downloaded separately from Microsoft).

Version 1.1 was compiled using GCC 14.1.0 x64 (using the UCRT runtime) for Windows. The UCRT is effectively built into the operating system in Windows 10 and 11 and can be installed on earlier versions of Windows (see https://support.microsoft.com/en-gb/topic/update-for-universal-c-runtime-in-windows-c0514201-7fe6-95a3-b0a5-287930f3560c ). Some buffer sizes were also optimized for file i/o, and an internal random number generator is now used which is “more random” than the one used previously. There was no change in user functionality with 1v1, but the execution times for test programs may have changed (in some cases becoming faster).

Version 2.0 was compiled using GCC 14.2.0 x64 (using the UCRT runtime) for Windows. This version adds utf-8 functionality (” Unicode”) for the command line, environment variables, filenames and system/pipe commands and allows the console output to display uft8 characters, and utf8 characters to be input from the console via stdin. It does not change any of the string handling or matching functions [ including regular expressions] (which still assume 8-bit characters). For more details see the “Unicode support” section of the manual. Memory allocation was also changed to improve its speed and, in some conditions, it will use (potentially a lot) less memory, while in other situations it may use a little more memory than previously. Hexadecimal constants (staring 0X or 0X) are now allowed in awk scripts. Systime(0) and systime(1) functions added.

Version 2.1 was compiled using GCC 15.2.0 x64 (using the UCRT runtime) for Windows for 
a processor supporting at least SSE4.2 (this is a requirement for running under Windows 
11, and processors supporting this have been available since 2008). The –version option 
now also displays a summary of the processor’s instruction set (SSE, AVX), but not having 
SSE4.2 will give an error message when Wmawk2 is started. Note that at the time version 
2.1 was released gcc 16.1.0 had just become available, however while the wmawk2 code 
compiles cleanly with this version the execution speed was a little slower on all the tests 
tried by the author so the decision was taken to stick with 15.2.0.

No new functionality was added, but floating point output is now much faster (over 8
times faster in some cases) by using the latest release of ya_sprintf() ( 
https://github.com/p-j-miller/ya-sprintf ) which uses the fpfmt algorithm. This is believed 
to be the fastest algorithm at present for floating point conversion. In some common cases 
(cast of integers and floating-point numbers to strings, print() for integers and floating-point numbers and printf() & sprintf() with formats %e, %g, %n, %u) the conversion is 
now done inline in wmawk2 by directly calling the low-level functions within 
ya_sprintf so avoiding the overhead of parsing the format string at runtime, this means 
some integer output functions are over 2* faster. Only integers in the range -
10000000<i<+100000000 are printed quickly (up to 7 digits for negative numbers and 8 
digits for positive numbers), and only basic “printf” formats are quickly processed (“%n”, 
“%u”, “%e”, “%.Pe”, “%g”, “%.Pf” where P is an integer (the precision) ). These can be 
combined, for example in the format “%u: %i, %.5g, %10e\n” all the integer (assuming the 
values where in the range specified above) and floating-point conversions would be sped 
up by being directly implemented in Wmawk2. These speed ups are completely 
transparent to the user, as the output produced is identical. Note however that Wmawk 
2v1 can produce slightly different numerical values at 15 significant digits and above. For 
17 significant digits and above wmawk2 creates numbers that are “round-the-loop” exact 
meaning that if the number is read back in it will create exactly the same internal value.
Note there are a lot of different numbers that have this property for the same internal value 
– for example for one particular internal value to 22 significant digits v2.0 gives “-
5.357105737088430404663e+09” while 2v1 gives “-5.357105737088430400000e+09” [ 
the first 18 significant digits are identical here]. The use of trailing zero’s in 2v1 does have a 
side effect if the %g format is used, as %g removes trailing zero’s, in the above example this 
gives for 2v0 “-5357105737.088430404663”, while 2v1 gives “-5357105737.0884304” as 
its trailing zeroes are removed (all these numbers are “round-the-loop” exact as the first 18 
significant digits are identical).
For less than 15 significant digits there is only 1 correctly rounded value which wmawk2 
will create. For 15 and 16 significant digits there can be more than one correctly rounded 
value so its possible different wmawk2 versions will create (very) slightly different 
numbers for this range.

The random number generator (rand() function) was also updated and now generates 
different, but more random, numbers. Note that the AWK-library at https://github.com/p-j-miller/AWK_library provides a portable (written in awk) random number generator that 
should provide the same pseudo random sequence on any (wm)awk interpreter. This 
library also provides (wm)awk functions for very fast sorting, median calculation, and 
conversion between strings and times as seconds since the EPOCH (as returned by 
systime()). 

The test programs in the test subdirectory were also updated and now test every wmawk2 
keyword and function as well as providing enhanced “stress tests” for things like memory 
management. A batch file was also created to execute them all and monitor the results –
which is called wmawk2test.bat . This takes one argument – the name of the wmawk2 
executable (with full path if it’s not on the command search path). On a Windows 11 
system based on an i3-10100 processor the total execution time of all the test programs for 
2v0 was 224.049 seconds while 2v1 took 124.294 seconds giving an average speed up of 
1.8*. All of the 3 tests that are individually timed were also faster with 2v1. Apart from the 
execution time, the results are identical for 2v0 and 2v1. Note that about 1.5GB of free disk 
space is required to run these test programs as handling of large files is part of the testing 
conducted. 

Note that it was not possible to upload the file print_test.out which should be in the test subdirectory as its ~ 1.4GB and github's limit is 25MB. 
It can be created with the command below (which should only need to be done once):
~~~
 wmawk2 -f print_test.awk >print_test.out
~~~
Version 2.2 adds %f to the list of printf() formats that are optimized (which gives a small speed improvement with the test programs). It also swaps to the latest version of ya_sprintf (2v4) which resolves an issue that can result in incorrect rounding with %f formats (giving a result potentially in error by one in the least significant digit). This means the file print_test.out also needs to be updated (see instructions above).

Version 2.3 swaps to the latest version of ya_sprintf (2v5) which is faster for some numbers when converted via %f. The example below (crafted to give the maximum improvement) runs ~ 10% faster with wmawk2 version 2.3, but no significant speedup is shown on the test programs in the directory “test” when running wmawk2test.bat.
~~~
wmawk2 "BEGIN{s=systime(1);for(i=0;i<1e9;++i) z=sprintf(\"%.1f\",0.25);print systime(1)-s}"
~~~
For comparison wmawk2 2v2 is 25% faster than 2v1 on this test.

Version 2.4 uses ya_crmath_lib ( https://github.com/p-j-miller/ya_crmath_lib ) to give very 
accurate values for the cos, sin, atan2, exp and log functions and the “^” (power) operator. 
Previously wmawk2 used the functions provided by the compiler for these, however since 
version 1.1 that meant wmawk2 was using these functions in the UCRT, which is part of the 
Windows operating system. This was not expected to be an issue, but it has been found 
that the results can now change depending upon the operating system (and update) that is 
used - https://blog.r-project.org/2025/05/21/sensitivity-to-c-math-library-and-mingw-w64-v12-part-2/ gives a few examples where sin() and exp() do actually give different 
results (between different Versions of Windows and also when running the same version of 
Windows virtualized or not) and the wmawk2 test programs have also identified issues 
with sin(). Even the typically achieved errors by the UCRT functions as given at 
https://members.loria.fr/PZimmermann/papers/accuracy.pdf , table 3, MSVC 2026 
column are not “best in class” (which is 0.500ulp (unit-in-last-place) ). This document (accuracy.pdf) also notes 
that some machine code instructions give different results on Intel & AMD processors (e.g. 
the rsqrt instruction) which gives another potential source of variability.
Note that while the differences between the various implementations are very small, they 
can give surprisingly large errors after a series of calculations, especially if these are 
printed at a relatively low resolution. For example, using %.0f to print a value as an integer 
(with no digits after the decimal point) is very sensitive to numbers at the 0.5 rounding 
boundary. Thus, 1.49999999999999999 would print as 1 but 1.5 (only very slightly 
larger) would print as 2.
To resolve these issues, in wmawk2 version 2.4 these functions are now calculated 
internally and all have “best in class” errors (0.500ulp). This should mean that a program 
written in wmawk2 (using version 2.4 or above) will give exactly the same results
independent of the operating-system, use of virtualization, or processor manufacturer.

Version 2.4 also uses the latest versions of “atof” (1v2) and “ya-sprintf” (2v6) and was compiled with gcc 16.2.0 (which generates an wmawk2 executable that on average runs the same speed as gcc 15.3.0).

Version 2.5 changes the minimum processor requirements for the supplied executable to 
AVX2 and FMA running in 64-bit mode as these can provide a reasonable speed increase 
with some awk scripts. These functions were introduced with Intel Haswell processors in 
2013 (e.g. i3-4130) and AMD Excavator processors in 2015. The source code can still be 
compiled for 32-bit mode and for processors without these instructions. Wmakw2 will 
check when executed that the processor its running on supports the functionality specified 
at compile time and will abort if this functionality is not present. 

Version 2.5 also uses ya_crmath_lib 1v1 which is faster than 1v0, while providing identical 
results. The test program has also been updated to provide timing details for the 
exp(),log(),sin(),cos() and atan2() functions and the power operator(^), giving the 
estimated time per call in ns (with an i3-10100 processor sqrt is ~3ns and the power 
operator ~ 30ns). On an Intel i3-10100 the execution time for the complete test program 
with Wmawk2 2v5 is 225 seconds while with 2v4 its 268 seconds.

Version 3.0 adds bit manipulation instructions , Octal constants in awk scripts and BINMODE which allows files/pipes to be opened in binary as well as text mode – the use of binary mode (which is now the default) can significantly speed up reading files. The functions tolower() and toupper() now allow zero characters in their input strings. It also adds the time conversion functions mktime() and strftime() and the sorting functions asort() and asorti() which are again Wmawk2 specific extensions. The new capabilities are designed to closely match those in awka 0.7.5 and gawk 3.2 (note gawk is now at release 5.4.2 and is not completely backwards compatible to 3.2 – especially in the case of the bit-manipulation functions). asort() and asorti() are both very fast, using the sorting code from https://github.com/p-j-miller/yasort-and-yamedian . 

A full description of all the new features is given in the manual.

Wmawk2 now checks the arguments match the format at compile time for printf and sprintf in all cases where the format is a constant string (previous versions did not check all possible cases), this allows more optimisations to be applied and avoids some rum-time errors.

Version 3.0 also uses ya_crmath_lib 1v2 ( https://github.com/p-j-miller/ya_crmath_lib ) which is faster than 1v1 (in particular for sin and cos) while providing identical results. The test program has also been updated to check the new capabilities as well as adding tests for invalid awk scripts. In total over 100 files were changed or created for 3v0.

