
/********************************************
version.c
copyright 1991-95,2014-2016  Michael D. Brennan

This is a source file for mawk, an implementation of
the AWK programming language.

Mawk is distributed without warranty under the terms of
the GNU General Public License, version 3, 2007.

If you import elements of this code into another product,
you agree to not name that product mawk.
********************************************/


#include "mawk.h"
#include "config.h"
#include "int.h"

/* mawk 1.9 */
static const char* PATCH_STRING = ".9.6" ;
static const char* DATE_STRING  = "21 Aug 2016" ;

static
const char* const version_string =
  "mawk 1.9%s, %s, Copyright Michael D. Brennan\n\n" ;

/* print VERSION and exit */
void
print_version(void)
{

   printf(version_string, PATCH_STRING, DATE_STRING) ;
   printf("This program is free software; you can redistribute it and/or modify\n");
   printf("it under the terms of the GNU General Public License, version 3, 2007,\n");
   printf("see http://www.gnu.org/licenses/.\n");
   printf("\nThis program is distributed in the hope that it will be useful,\n");
   printf("but WITHOUT ANY WARRANTY; without even the implied warranty of\n");
   printf("MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the\n");
   printf("GNU General Public License for more details.\n\n");
   
#ifdef MAWK_EXTRA_VERSION_INFO
	printf("%s.\nCompiled on %s at %s\n",MAWK_EXTRA_VERSION_INFO,__DATE__,__TIME__); /* announce this version has some modifications by Peter Miller */
#endif	
#ifdef USE_FAST_STRTOD 
	printf(" Built using fast_strtod() from https://github.com/p-j-miller/atof\n");
#endif	
#ifdef YA_SP_SPRINTF_DEFAULT
	printf(" Built using ya_sprintf from https://github.com/p-j-miller/ya-sprintf\n");
#endif
#ifdef MAWK_SYSTIME 
	printf(" Built to include timestamp functions (systime, mktime, strftime) using functions from https://github.com/p-j-miller/date-time\n");
#endif	
#ifdef MAWK_BIT_FUNS
	printf(" Built to include  Bit-Manipulation functions and(), or(), xor(), strtonum(), etc.\n");
#endif
#ifdef MAWK_ASORT 
	printf(" Built to include asort & asorti functions using parallel qsort from https://github.com/p-j-miller/yasort-and-yamedian \n");
#endif	
#ifdef MAWK_HEX_CONSTANTS
	printf(" Built to allow hex constants like 0xabc123F or 0XaBc123 and Octal constants like 0123 (starting with a zero and only digits 0-7)\n");
#endif
#ifdef USE_INTERNAL_RNG /* if not defined uses rand() and srand() from stdlib - the internal one is in rand.c which has a period of 2^127 */
 #include "rand.h" /* needed as this changes RAND_MAX */
	printf(" Built to use internal random number generator (not stdlib one) with RAND_MAX=%u\n",RAND_MAX);
#else
	printf(" Built to use the stdlib random number generator which has RAND_MAX=%u\n",RAND_MAX);
#endif
#ifdef USE_BINMODE
	printf(" Built to include support for BINMODE. Default value for BINMODE=%d (%s %s)\n",DEFAULT_BINMODE,(DEFAULT_BINMODE&1?"input=binary":"input=text"),(DEFAULT_BINMODE&2?"output=binary":"output=text") );
#endif
#ifdef FILEBUFSIZE
	printf(" Built to use file buffers of size %u bytes\n",FILEBUFSIZE);
#endif
#ifdef __UNICODE_H
 	printf(" Built with Unicode (utf8) support enabled for command line, environment variables, filenames and system/pipe commands\n");
#endif 
#ifdef USE_CR_MATHS_FUNS
	printf(" Built to use (very accurate) cr_xxx maths functions from https://github.com/p-j-miller/ya_crmath_lib for power(^),sqrt,log,exp,sin,cos,atan2\n");
#endif
#if defined(__VERSION__) && defined( __GNUC__)
    printf(" Compiled with gnuc version %s ",__VERSION__);
#ifdef __MINGW64__
	printf(" for Windows 64\n");
#elif defined(__MINGW32__)
	printf(" for Windows 32\n");
#endif
  // _WIN32, _WIN64 and __MSVCRT__ are also defined by gcc */			
#endif  
#if defined(__SSE2__) && defined(__AVX2__) && defined(__FMA__)
	printf("  Compiled to require SSE2, AVX2 and FMA\n");
#elif defined(__SSE2__) && defined(__AVX2__) 
	printf("  Compiled to require SSE2, AVX2\n");
#elif defined(__SSE2__) 
	printf("  Compiled to require SSE2\n");
#endif
#if 0 
	#ifdef STDC_MATHERR
	  printf("STDC_MATHERR is defined and has value %d\n",STDC_MATHERR);
	#else
	  printf("STDC_MATHERR is not defined\n");
	#endif
	#if  !	STDC_MATHERR
	  printf("#if  !	STDC_MATHERR  is true\n");
	#endif
	#if  STDC_MATHERR
	  printf("#if STDC_MATHERR  is true\n");
	#endif
#endif
#if 1
// runtime tests
#if defined(__has_builtin) && __has_builtin(__builtin_cpu_supports)
 puts("Runtime processor capability detection:");
 if(__builtin_cpu_supports("sse")) puts(" sse");
 if(__builtin_cpu_supports("sse2")) puts(" sse2");
 if(__builtin_cpu_supports("sse3")) puts(" sse3");
 if(__builtin_cpu_supports("sse4.1")) puts(" sse4.1");
 if(__builtin_cpu_supports("sse4.2")) puts(" sse4.2");
 if(__builtin_cpu_supports("avx")) puts(" avx");
 if(__builtin_cpu_supports("avx2")) puts(" avx2");
 if(__builtin_cpu_supports("fma")) puts(" fma");
 puts("");// prints newline (puts always adds newline)
#else
 puts("Runtime processor capability detection not available");
#endif


#endif
#if 0
	// check LDFMT is set OK and see how doubles are printed 
	printf("Test of using LDFMT (%s) to print int64_t: 1=" LDFMT ", -1=" LDFMT ", 12345678901234567=" LDFMT "\n", LDFMT,(int64_t)1,(int64_t)-1,(int64_t)12345678901234567);
	printf("Test of double output format: 1.234=%g 1.234e-10=%g 1.234e10=%g\n",1.234,1.234e-10,1.234e10);
#endif
   exit(0) ;
}


