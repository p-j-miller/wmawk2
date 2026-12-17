/* config.h
  Manually edited by Peter Miller 
  version 1.0 - for TDM-Gcc 9.2.0 x64 on windows 10
  version 1.1 - for GCC 14.1.0 x64 (using ucrt runtime) on Windows, only other changes were to use an internal random number generator (USE_INTERNAL_RNG) and some buffer sizes.
						
			- and it adds #define FILEBUFSIZE_INTERACTIVE  (set to 32768) which sets the maximum interactive (editable during entry - typically stdin) line length.
			  note <control>-Z on a line by itself (followed by ENTER) gives EOF on an interactive input (<control>-Z at some other point in a line does not create an EOF).
				- while all other buffers grow as required this one is fixed (its implemented by the compilers stdio library) 32768 is the largest value for other windows programs I found.
				uft8 support means 32768 becomes 8192 utf8 characters maximum.
				
  version 2.0 - added unicode (utf8) support for command line, environment variables, filenames and system/pipe commands (unicode.c)	
		You cannot use utf8 characters as awk variable, array or function names.		
		Changing this more detailed behaviour would break awk programs that expect a string of bytes
		
	- improved memory allocator (better reuse of existing memory, larger allocations from main memory) - the net result is faster and may use less system memory.
	-  added hex constants (0x.... or 0X...) in scripts
	- use of ya_printf() to get faster output that does not rely on compiler printf
	- systime(0) and systime(1) added to get 1us resolution and UTC or localtime. systime() behaves as it always did for backwards compatibility.
	
 version 2.1 
	- updated to use latest ya_sprint (2v3 using fpfmt algorithm).
	- compiled with gcc 15.2.0 using -msse4.2 as this is now the minimum for Windows 11.
	
 version 2.2
	- use latest version of ya_sprintf (2v4)
	- added %f to optimised printf formats

 version 2.3
	- use latest version of ya_sprintf (2v5)	
	
version 2v4
	- optionally uses cr_xxx maths functions ("correct rounding" - which are very accurate and don't depend on compiler/OS/processor type (Intel/AMD) ).
	 These are used for power(^),sqrt,log,exp,sin,cos,atan2 functions.
	- Also uses latest atof and sprintf/ya_dconvert functions.
	
version 2v5 
	- added STDC_MATHERR to this file (was previously missing)
	- improved cr_math_lib handling of sqrt - use internal function where its accurate (as this is  faster - 20secs vs 25 secs for first step of test-sqrt.awk) 

version 3v0
	- added Bit-Manipulation functions to match gawk 3.1
	All operate on 32 bit variables stored (exactly) as wmawk2 doubles - this may be different to gwak 3.1 which uses a C unsigned long which can vary with compiler/target
	and(v1,v2)
	or(v1,v2)
	xor(v1,v2)
	compl(v1)
	lshift(v1,count)
	rshift(v1,count)
	strtonum(str)  - allows Octal (0...) Hex (0x...) or floating point numbers to be converted to an MAWK2 number
	
	Octal constants now allowed in scripts (all digits must be 0-7 starting with a 0)
	tolower() and toupper() used to assume 0 terminated strings, changed to allow 0 characters in strings
	added BINMODE to allow files to be opened in binary mode rather than text mode (can be set via environment variable WMAWK2BINMODE, internal variable BINMODE, or via command line -W binmode=x x=1 for in, 2 for out or 3 for both in binary mode
		=> also increased FILEBUFSIZE  	to 32768 as that is new optimum for whole test suite
	open for read (unicode.c) now sets _O_SEQUENTIAL flag when opening file for reading (_O_RDONLY) 
	ASORT define added, if defined then add WMAWK2 asort and asorti functions - uses parallel qsort from https://github.com/p-j-miller/yasort-and-yamedian 
	More invalid printf fmt's are detected at compile time rather than runtime (eg printf "%s" ) - now if format is a constant string it will be be checked at compile time (and the format string will also be compiled)
	NAN should be unordered (except when sorting!) - fixed.
	
 */
#define MAWK_EXTRA_VERSION_INFO "Windows Github Version 3.0 x64 by Peter Miller" /* define for additional text in --version. Date/time built, compiler used etc will be added when compiled */

#define USE_CR_MATHS_FUNS /* if defined use cr_xxx maths functions - should give bitwise exact results whatever compier/OS/processor type is used, but might be a little slower than default functions. Used for power(**),sqrt,log,exp,sin,cos,atan2 */

#define USE_FAST_STRTOD /* if defined use fast strtod rather than very slow version built into TDM-GCC */

#define MAWK_SYSTIME /* if defined add systime() function that returns seconds since epoch as per mawk 1.3.4 and gawk - but this is an extension not defined in POSIX awk ) */

#define MAWK_HEX_CONSTANTS /* if defined allow hex constants is 0x9abcd123, note if this is NOT defined this would be the string concatitation of 0 and the variable x9abcd123 (by default "") giving "0" which is probably not what was intended! */

#define MAWK_BIT_FUNS /* if defined add  Bit-Manipulation functions to match gawk 3.1 */

#define MAWK_ASORT /* if defined add asort function as per gawk 3.1 */

// #define QSORT /* if defined sort for (in in array) loops - default is "random" order */

#ifdef _WIN32
 #define USE_BINMODE /* if defined allow files to be opened in binary mode rather than text mode */
 #define DEFAULT_BINMODE 1 /* specify default value for BINMODE, 1 means we use it for input setting RS="\r?\n" sothat reads for "DOS" and UNIX format files both still work as previoulsy */
#endif

#ifdef USE_FAST_STRTOD 
double fast_strtod(const char *s,char ** endptr); /* in atof.c */
#endif

/* Define to 1 if you have the declaration of `random', and to 0 if you don't.
   */
#define HAVE_DECL_RANDOM 1

/* Define to 1 if you have the declaration of `srandom', and to 0 if you
   don't. */
#define HAVE_DECL_SRANDOM 1

/* if USE_INTERNAL_RNG is defined then use an internal Random number generator - note this version uses a different random number generator to that in the original mawk2 code */
#define USE_INTERNAL_RNG

/* Define to 1 if the system has the type `int64_t'. */
#define HAVE_INT64_T 1

/* Define to 1 if you have the <inttypes.h> header file. */
#define HAVE_INTTYPES_H 1

/* Define to 1 if you have the <memory.h> header file. */
#define HAVE_MEMORY_H 1

/* Define to 1 if you have the <stdint.h> header file. */
#define HAVE_STDINT_H 1

/* Define to 1 if you have the <stdlib.h> header file. */
#define HAVE_STDLIB_H 1

/* Define to 1 if you have the <strings.h> header file. */
#define HAVE_STRINGS_H 0

/* Define to 1 if you have the <string.h> header file. */
#define HAVE_STRING_H 1

/* Define to 1 if you have the <sys/stat.h> header file. */
#define HAVE_SYS_STAT_H 1

/* Define to 1 if you have the <sys/types.h> header file. */
#define HAVE_SYS_TYPES_H 1

/* Define to 1 if the system has the type `uint64_t'. */
#define HAVE_UINT64_T 1

/* Define to 1 if you have the <unistd.h> header file. */
#define HAVE_UNISTD_H 1

/* Define to 1 if the system has the type `__int64_t'. */
#define HAVE___INT64_T 0

/* Define to 1 if the system has the type `__uint64_t'. */
#define HAVE___UINT64_T 0

/* Define to the address where bug reports for this package should be sent. */
#define PACKAGE_BUGREPORT "Peter_Miller"

/* Define to the full name of this package. */
#define PACKAGE_NAME "WMAWK2"

/* Define to the full name and version of this package. */
#define PACKAGE_STRING "WMawk2 Peter Miller x64"

/* Define to the one symbol short name of this package. */
#define PACKAGE_TARNAME "WMawk2"

/* Define to the version of this package. */
#define PACKAGE_VERSION "1.0" 

/* Define to 1 if you have the ANSI C header files. */
#define STDC_HEADERS 1

/* define to 1 to use errno [ not recommended! ]  - only used in bi_funct.c */
#define STDC_MATHERR 0
