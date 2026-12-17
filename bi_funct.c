
/********************************************
bi_funct.c
copyright 1991,2014-2016 Michael D. Brennan

This is a source file for mawk, an implementation of
the AWK programming language.

Mawk is distributed without warranty under the terms of
the GNU General Public License, version 3, 2007.

If you import elements of this code into another product,
you agree to not name that product mawk.
********************************************/

#include "config.h"	/* needed to resolve intersystem conflicts on C and C++ declarations of random() and srandom() */
#if ! STDC_MATHERR /* set in config.h */
 #pragma GCC optimize ("no-math-errno") /* if not using MATHERR tell compiler as it can speed up some functions by not setting errno */
#endif

#include "mawk.h"
#include "bi_funct.h"
#include "bi_vars.h"
#include "memory.h"
#include "init.h"
#include "int.h"
#include "files.h"
#include "fin.h"
#include "field.h"
#include "regexp.h"
#include "repl.h"
#include <math.h>
#include <time.h>
#include <stdbool.h>
#include <sys/time.h>
#if !(defined(_WIN32) || defined(_WIN64) )
#include <sys/wait.h>
#endif

#if defined(MAWK_SYSTIME ) && (defined(_WIN32) || defined(_WIN64) )
#include  "Windows.h" 
#endif

#ifdef USE_CR_MATHS_FUNS /* Added Peter Miller 4/9/2026 */
 #define YA_CRMATH_LIB_REPLACE  /* specify we want to replace standard C functions */
 #include "../ya_crmath_lib/ya_crmath.h" /* for cc_xxx maths functions */
#endif 

#if defined(__cplusplus)
#define THROW__ throw()
#else
#define THROW__
#endif

#if !HAVE_DECL_RANDOM
extern long int random (void) THROW__;
#endif

#if !HAVE_DECL_SRANDOM
extern void srandom (unsigned int __seed) THROW__;
#endif

/* global for the disassembler */
/* now have 2 tables, one for "traditional" and one for "new" - this means I can be less worried about breaking existing programs when adding new things */
BI_REC bi_funct_trad[] =  {  /* info to load builtins - traditional (original mawk2) */
   { "index", bi_index, 2, 2 },
   { "substr", bi_substr, 2, 3 },
   { "sin", bi_sin, 1, 1 },
   { "cos", bi_cos, 1, 1 },
   { "atan2", bi_atan2, 2, 2 },
   { "exp", bi_exp, 1, 1 },
   { "log", bi_log, 1, 1 },
   { "int", bi_int, 1, 1 },
   { "sqrt", bi_sqrt, 1, 1 },
   { "rand", bi_rand, 0, 0 },
   { "srand", bi_srand, 0, 1 },
   { "close", bi_close, 1, 1 },
   { "system", bi_system, 1, 1 },
   { "toupper", bi_toupper, 1, 1 },
   { "tolower", bi_tolower, 1, 1 },
   { "fflush", bi_fflush, 0, 1 },
   {0,0,0,0}
} ;

BI_REC bi_funct_new[] =  {  /* info to load builtins - latest version with various additions */
   { "index", bi_index, 2, 2 },
   { "substr", bi_substr, 2, 3 },
   { "sin", bi_sin, 1, 1 },
   { "cos", bi_cos, 1, 1 },
   { "atan2", bi_atan2, 2, 2 },
   { "exp", bi_exp, 1, 1 },
   { "log", bi_log, 1, 1 },
   { "int", bi_int, 1, 1 },
   { "sqrt", bi_sqrt, 1, 1 },
   { "rand", bi_rand, 0, 0 },
   { "srand", bi_srand, 0, 1 },
   { "close", bi_close, 1, 1 },
   { "system", bi_system, 1, 1 },
   { "toupper", bi_toupper, 1, 1 },
   { "tolower", bi_tolower, 1, 1 },
   { "fflush", bi_fflush, 0, 1 },
#ifdef MAWK_SYSTIME 
   { "systime", bi_systime, 0, 1 }, /* same as in mawk 1.3.4 returns seconds since epoch - this version for 1v2 allows an optional argument */
   { "mktime",   bi_mktime,   1, 2 },  /* similar tp gawk 3.1 - turns a datespec into a timestamp in the same form as returned by systime(), optional 2nd arg is wmawk2 extension */
   { "strftime", bi_strftime, 0, 3 },  /* same as gawk3.1 - turns a timestamp into a string based on a format string */
#endif 
#ifdef MAWK_BIT_FUNS
	/* Bit-Manipulation functions */   
   { "and", bi_and, 2, 2 },
   { "or", bi_or, 2, 2 },
   { "xor", bi_xor, 2, 2 },
   { "compl", bi_compl, 1, 1 },
   { "lshift", bi_lshift, 2, 2 },
   { "rshift", bi_rshift, 2, 2 },
   { "strtonum", bi_strtonum, 1, 1},/* converts string to number */
#endif   
#if defined(MAWK_ASORT)
	{ "asort",bi_asort,-1,-1}, /* only used by dissassembler */
	{ "asorti",bi_isort,-1,-1}, /* only used by dissassembler */
#endif
   /* end of table */
   {0,0,0,0}
} ;

double
infty_(void)
{
    volatile double x;
    x = 0.0;
    return ( 1.0 / x );
}

double
nan_(const char *payload)
{
    volatile double x, y;
    x = y = 0.0;
    return ( y / x );
}

/* load built-in functions in symbol table */
void
bi_funct_init(void)
{
   register BI_REC *p ;
   register SYMTAB *stp ;
   for (p = (traditional_flag? bi_funct_trad:bi_funct_new) ; p->name; p++)
   {
      stp = insert(p->name) ;
      stp->type = ST_BUILTIN ;
      stp->stval.bip = p ;
   }

/*#if 0*/ /*   zombie lock-step */
#if 1   /* NO zombie lock-step */
   /* seed rand() off the clock */
   {
      CELL c ;
      c.type = 0 ;
      bi_srand(&c) ;
   }
#endif

}

/**************************************************
 string builtins (except split (in split.c) and [g]sub (at end))
 **************************************************/

CELL *
bi_length(CELL* sp)
{
   size_t len ;

   if (sp->type < C_STRING)  cast1_to_s(sp) ;
   len = string(sp)->len ;

   free_STRING(string(sp)) ;
   sp->type = C_DOUBLE ;
   sp->dval = (double) len ;

   return sp ;
}

/* length (size) of an array */
CELL*
bi_alength(CELL* sp)
{
    ARRAY ap = (ARRAY) sp->ptr ;
    sp->type = C_DOUBLE ;
    sp->dval = (double) ap->size ;
    return sp ;
}

/* asort(array1[,array2])
   Added 4/11/2026 Peter Miller - same functionality as gawk 3.1
   returns number of elements in array1
   Top of stack is # params
   then array 2 (if present)
   finally array1 
   
    Does NOT work - sorts indices ....
*/
#if defined(MAWK_ASORT)
CELL*
bi_asort(CELL* sp)
{
	int n_args= sp->type;
    sp -= n_args;
    ARRAY a1 = (ARRAY) (sp+(n_args-1))->ptr,a2=NULL ;
    sp->type = C_DOUBLE ;// setup return value = number of elements in array 1
    sp->dval = (double) a1->size ;
    // *sp+1=1st arg, sp = 2nd arg if 2 args, sp = 1st arg if only 1 arg
    if(n_args==2) a2=(ARRAY) sp->ptr; // if a2 present its at *sp
    else a2=a1; // a2 is the destination of the sorted result, so equal to a1 if only 1 arg
#if 0
	printf("bi_asort(n_args=%d) returns %g\n",n_args,sp->dval);
	char *type_string[]={"AY_NULL","AY_SPLIT","AY_STR","AY_INT"};
	printf("  array: size=%zu, type=%s\n",a1->size,type_string[a1->type]);
#endif
	// actual sorting code is in array.c 
	// void make_asort(ARRAY Ain, ARRAY Asorted) /* sort array values, put result in Asorted, Asorted is allowed to equal Ain */
	make_asort(a1,a2); // actually do the sort
    return sp ;
}


/* sort cell indices - works ! */
CELL*
bi_isort(CELL* sp)
{
	int n_args= sp->type;
    sp -= n_args;
    ARRAY a1 = (ARRAY) (sp+(n_args-1))->ptr,a2=NULL ;
    sp->type = C_DOUBLE ;// setup return value = number of elements in array 1
    sp->dval = (double) a1->size ;
    size_t cnt=a1->size ;
    // *sp+1=1st arg, sp = 2nd arg if 2 args, sp = 1st arg if only 1 arg
    if(n_args==2) a2=(ARRAY) sp->ptr; // if a2 present its at *sp
    else a2=a1; // a2 is the destination of the sorted result, so equal to a1 if only 1 arg
	// actual sorting code is in array.c - reuses code from for(i in arr) when that is sorted
	ALoop *Loop1;
	Loop1=make_isort(a1); // actually do the sort
#if 0
	printf("bi_isort(n_args=%d) returns %g\n",n_args,sp->dval);
	char *type_string[]={"AY_NULL","AY_SPLIT","AY_STR","AY_INT"};
	printf("  Loop1: size=%zu, type=%s\n",Loop1->size,type_string[Loop1->type]);
#endif
	// now need to store sorted result...
	// 1st delete array a2, then rebuild it from data in loop1
	array_clear(a2);
	if (cnt > 0) 
		{
		 CELL* cells = (CELL*)zmalloc(sizeof(CELL) * cnt) ;
		 memset(cells, 0, sizeof(CELL) * cnt) ;
		 a2->size = cnt ;
		 a2->type = AY_SPLIT ;// indices are integers 1..size
		 a2->ptr = cells ;
		 size_t i=0;// start with the 1st cell
		 Loop1->cp=cells;
		 while(aloop_next(Loop1)) Loop1->cp=cells+ (++i);// copy values over
		}
	aloop_free(Loop1); // reclaim the space used by loop structure
    return sp ;
}


#endif

/* Sedwick calls this "brute-force algorithm"
   Might be worthwhile trying Boyer-Moore or Knuth...

   In 1991 strstr returned 0 for null key.
   Logically, it should return target.

   So if use for something else modify first return.

   However, leaving as is for mawk
*/

char *
str_str(const char* target, size_t target_len,
        const char* key, size_t key_len)
{
    int k ;

    if (key_len == 0) return 0 ;

    k = key[0] ;

    if (key_len == 1) {
	return target_len > 0 ? (char *)memchr(target,k,target_len) : 0 ;
    }
    else {
        const char* const end = target + target_len - key_len + 1 ;

	while(target < end) {
	    target = (const char *)memchr(target,k,end-target) ;
	    if (target == 0) return 0 ;
	    if (memcmp(target+1 , key+1, key_len - 1) == 0) {
	        return (char*) target ;
	    }
	    target++ ;
	}
	return 0 ;
    }
}


CELL *
bi_index(CELL* sp)
{
   register int idx ;
   size_t len ;
   char *p ;

   sp-- ;
   if (TEST2(sp) != TWO_STRINGS)  cast2_to_s(sp) ;

   if ((len = string(sp + 1)->len)) {
      idx = (p = str_str(string(sp)->str, string(sp)->len,
                    string(sp + 1)->str, len))
	 ? p - string(sp)->str + 1 : 0 ;
   }
   else				/* index of the empty string */
      idx = 1 ;

   free_STRING(string(sp)) ;
   free_STRING(string(sp + 1)) ;
   sp->type = C_DOUBLE ;
   sp->dval = (double) idx ;
   return sp ;
}

/*  substr(s, i, n)
    if l = length(s)  then get the characters
    from  max(1,i) to min(l,n-i-1) inclusive */

CELL *
bi_substr(CELL* sp)
{
   int n_args, len ;
   register int i, n ;
   STRING *sval ;		 /* substr(sval->str, i, n) */

   n_args = sp->type ;
   sp -= n_args ;
   if (sp->type != C_STRING)  cast1_to_s(sp) ;
   /* don't use < C_STRING shortcut */
   sval = string(sp) ;

   if ((len = sval->len) == 0)	/* substr on null string */
   {
      if (n_args == 3)	cell_destroy(sp + 2) ;
      cell_destroy(sp + 1) ;
      return sp ;
   }

   if (n_args == 2)
   {
      n = MAX__INT ;
      if (sp[1].type != C_DOUBLE)  cast1_to_d(sp + 1) ;
   }
   else
   {
      if (TEST2(sp + 1) != TWO_DOUBLES)	 cast2_to_d(sp + 1) ;
      n = d_to_int(sp[2].dval) ;
   }
   i = d_to_int(sp[1].dval) - 1 ;	 /* i now indexes into string */

   if ( i < 0 ) { n += i ; i = 0 ; }
   if (n > len - i)  n = len - i ;

   if (n <= 0)			/* the null string */
   {
      sp->ptr = (PTR) & null_str ;
      null_str.ref_cnt++ ;
   }
   else	 /* got something */
   {
      sp->ptr = (PTR) new_STRING0(n) ;
      memcpy(string(sp)->str, sval->str + i, n) ;
   }

   free_STRING(sval) ;
   return sp ;
}

/*
  match(s,r)
  sp[0] holds r, sp[-1] holds s
*/

CELL *
bi_match(CELL* sp)
{
   char *p ;
   size_t length ;

   if (sp->type != C_RE)  cast_to_RE(sp) ;
   if ((--sp)->type < C_STRING)	 cast1_to_s(sp) ;

   cell_destroy(RSTART) ;
   cell_destroy(RLENGTH) ;
   RSTART->type = C_DOUBLE ;
   RLENGTH->type = C_DOUBLE ;

   p = REmatch(string(sp)->str, string(sp)->len, (sp + 1)->ptr, &length, 0) ;

   if (p)
   {
      sp->dval = (double) (p - string(sp)->str + 1) ;
      RLENGTH->dval = (double) length ;
   }
   else
   {
      sp->dval = 0.0 ;
      RLENGTH->dval = -1.0 ;	 /* posix */
   }

   free_STRING(string(sp)) ;
   sp->type = C_DOUBLE ;

   RSTART->dval = sp->dval ;

   return sp ;
}

#if 1 /* new code - 14/10/2026 Peter Miller - allows 0 characters in strings for to_upper() & to_lower() functions */
CELL *
bi_toupper(CELL* sp)
{
   STRING *old ;
   register char *p, *q ;
   size_t len;

   if (sp->type != C_STRING)  cast1_to_s(sp) ;
   old = string(sp) ;
   len=old->len;
   sp->ptr = (PTR) new_STRING0(len) ;

   q = string(sp)->str ; p = old->str ;
   while (len--)
   {
      *q = *p++ ;
      if (*q >= 'a' && *q <= 'z')  *q += 'A' - 'a' ;
      q++ ;
   }
   free_STRING(old) ;
   return sp ;
}

CELL *
bi_tolower(CELL* sp)
{
   STRING *old ;
   register char *p, *q ;
   size_t len;

   if (sp->type != C_STRING)  cast1_to_s(sp) ;
   old = string(sp) ;
   len=old->len;
   sp->ptr = (PTR) new_STRING0(len) ;

   q = string(sp)->str ; p = old->str ;
   while(len--)
   {
      *q = *p++ ;
      if (*q >= 'A' && *q <= 'Z')  *q += 'a' - 'A' ;
      q++ ;
   }
   free_STRING(old) ;
   return sp ;
}

#else /* original code - assumes C style zero terminated strings */
CELL *
bi_toupper(CELL* sp)
{
   STRING *old ;
   register char *p, *q ;

   if (sp->type != C_STRING)  cast1_to_s(sp) ;
   old = string(sp) ;
   sp->ptr = (PTR) new_STRING0(old->len) ;

   q = string(sp)->str ; p = old->str ;
   while (*p)
   {
      *q = *p++ ;
      if (*q >= 'a' && *q <= 'z')  *q += 'A' - 'a' ;
      q++ ;
   }
   free_STRING(old) ;
   return sp ;
}

CELL *
bi_tolower(CELL* sp)
{
   STRING *old ;
   register char *p, *q ;

   if (sp->type != C_STRING)  cast1_to_s(sp) ;
   old = string(sp) ;
   sp->ptr = (PTR) new_STRING0(old->len) ;

   q = string(sp)->str ; p = old->str ;
   while (*p)
   {
      *q = *p++ ;
      if (*q >= 'A' && *q <= 'Z')  *q += 'a' - 'A' ;
      q++ ;
   }
   free_STRING(old) ;
   return sp ;
}
#endif

/************************************************
  arithemetic builtins
 ************************************************/

#if STDC_MATHERR
static void
fplib_err(fname, val, error)
   char *fname ;
   double val;
   char *error ;
{
   rt_error("%s(%g) : %s", fname, val, error) ;
}
#endif


CELL *
bi_sin(CELL* sp)
{
#if ! STDC_MATHERR
   if (sp->type != C_DOUBLE)  cast1_to_d(sp) ;
   sp->dval = sin(sp->dval) ;
   return sp ;
#else
   double x;

   errno = 0 ;
   if (sp->type != C_DOUBLE)  cast1_to_d(sp) ;
   x = sp->dval ;
   sp->dval = sin(sp->dval) ;
   if (errno)  fplib_err("sin", x, "loss of precision") ;
   return sp ;
#endif
}

CELL *
bi_cos(CELL* sp)
{
#if ! STDC_MATHERR
   if (sp->type != C_DOUBLE)  cast1_to_d(sp) ;
   sp->dval = cos(sp->dval) ;
   return sp ;
#else
   double x;

   errno = 0 ;
   if (sp->type != C_DOUBLE)  cast1_to_d(sp) ;
   x = sp->dval ;
   sp->dval = cos(sp->dval) ;
   if (errno)  fplib_err("cos", x, "loss of precision") ;
   return sp ;
#endif
}

CELL *
bi_atan2(CELL* sp)
{
#if  !	STDC_MATHERR
   sp-- ;
   if (TEST2(sp) != TWO_DOUBLES)  cast2_to_d(sp) ;
   sp->dval = atan2(sp->dval, (sp + 1)->dval) ;
   return sp ;
#else

   errno = 0 ;
   sp-- ;
   if (TEST2(sp) != TWO_DOUBLES)  cast2_to_d(sp) ;
   sp->dval = atan2(sp->dval, (sp + 1)->dval) ;
   if (errno)  rt_error("atan2(0,0) : domain error") ;
   return sp ;
#endif
}

CELL *
bi_log(CELL* sp)
{
#if ! STDC_MATHERR
   if (sp->type != C_DOUBLE)  cast1_to_d(sp) ;

   /* Test on many platforms show inconsistent handling of at least
      negative arguments, so we do our own argument filtering here */
   if (sp->dval < 0.0)
      sp->dval = nan_("");
   else if (sp->dval == 0.0)
      sp->dval = -infty_();
   else
      sp->dval = log(sp->dval) ;

   return sp ;
#else
   double x;

   errno = 0 ;
   if (sp->type != C_DOUBLE)  cast1_to_d(sp) ;
   x = sp->dval ;
   sp->dval = log(sp->dval) ;
   if (errno)  fplib_err("log", x, "domain error") ;
   return sp ;
#endif
}

CELL *
bi_exp(CELL* sp)
{
#if  ! STDC_MATHERR
   if (sp->type != C_DOUBLE)  cast1_to_d(sp) ;
   sp->dval = exp(sp->dval) ;
   return sp ;
#else
   double x;

   errno = 0 ;
   if (sp->type != C_DOUBLE)  cast1_to_d(sp) ;
   x = sp->dval ;
   sp->dval = exp(sp->dval) ;
   if (errno && sp->dval)  fplib_err("exp", x, "overflow") ;
   /* on underflow sp->dval==0, ignore */
   return sp ;
#endif
}

CELL *
bi_int(CELL* sp)
{
   if (sp->type != C_DOUBLE)  cast1_to_d(sp) ;
   sp->dval = sp->dval >= 0.0 ? floor(sp->dval) : ceil(sp->dval) ;
   return sp ;
}

CELL *
bi_sqrt(CELL* sp)
{
#if  ! STDC_MATHERR
   if (sp->type != C_DOUBLE)  cast1_to_d(sp) ;
   sp->dval = sqrt(sp->dval) ;
   return sp ;
#else
   double x;

   errno = 0 ;
   if (sp->type != C_DOUBLE)  cast1_to_d(sp) ;
   x = sp->dval ;
   sp->dval = sqrt(sp->dval) ;
   if (errno)  fplib_err("sqrt", x, "domain error") ;
   return sp ;
#endif
}

#ifdef  USE_INTERNAL_RNG
 #include "rand.h" /* warning : this changes RAND_MAX , you also need to compile/link rand.c */
#endif /* else use rand() and srand() from stdlib */

static double
mawk_random(void)
{
    return (double) rand() / (double) RAND_MAX;
}

static void
mawk_srand(unsigned int u)
{
    srand(u);
}


static
CELL prev_seed = /* for return value of srand() */
    {C_DOUBLE, 0, 1.0};

CELL *
bi_srand(CELL *sp)
{
    int nargs = sp->type;
    CELL c;

    if (nargs == 0) {
	/* srand() */
	/* construct a random seed using gettimeofday,
	 * fractional bits should be quite random */
	struct timeval tv;
	char buffer[128];
	gettimeofday(&tv, NULL);
	sprintf(buffer, "#srand%ld.%ld#", (long) tv.tv_sec, (long) tv.tv_usec);
	sp->type = C_STRING;
	sp->ptr = new_STRING(buffer);
    }
    else {
	sp--;
    }

    /* new seed is in *sp, swap it with prev_seed
     * no ref_cnt adjust needed since a swap ,
     * this puts the return value in *sp */
    c = *sp;
    *sp = prev_seed;
    prev_seed = c;

    cellcpy(&c, &prev_seed);
    /* now use c to compute an unsigned for call to mawk_srand() */
    {
	unsigned uval;
	int done = 0;
	if (c.type == C_DOUBLE) {
	    /* if exact integer, make small minds happy */
	    double d = c.dval;
	    int ival = d_to_int(d);
	    if ((double) ival == d) {
		uval = ival;
		done = 1;
	    }
	}

	if (!done) {
	    cast1_to_s(&c);
	    uval = hash2(string(&c)->str, string(&c)->len);
	    cell_destroy(&c);
	}
	mawk_srand(uval);
    }
    return sp ;
}

CELL *
bi_rand(CELL *sp)
{
    sp++;
    sp->type = C_DOUBLE;
    sp->dval = mawk_random();
    return sp ;
}

#ifdef MAWK_SYSTIME 
#include <time.h>
#include "../date-time/time_local.h"
#if 1 /* this version for 1v2 supports an optional argument - if no arguments supplied return integer secs since epoc as previoulsy */
CELL *
bi_systime(CELL *sp)
{
	int nargs = sp->type;
	if (nargs == 0) 
		{/* no arguments supplied, return time as an integer as we did previoulsy */
    	 sp->type = C_DOUBLE;
    	 sp->dval = (double)time(NULL);/* Note time returns a 64 bit number so casting to a double may loose resolution. 
								     In April 2020 [50 years after epoch of 1970-01-0100:00:00 UTC ] it was only 1586616274, so this will not happen for a LONG time  */
		 return sp ;
		}
	else 
		{--sp; /* adjust stack for argument */
		}
	/* user has provided an argument - get it as an integer */
	if (sp->type != C_DOUBLE)  cast1_to_d(sp) ; /* make argument a number , its value is in sp->dval */
	int time_type = d_to_int(sp->dval);

	if(time_type==0)
		{ /* want UTC time - to high resolution (1us here) */
		 struct timeval tv;
		 gettimeofday(&tv, NULL);
		 sp->type = C_DOUBLE; /* should not be needed , as should already be a double */
		 sp->dval=(double)tv.tv_sec+(double)(tv.tv_usec)/1e6; /* 1us resolution */
		 return sp;
		}
	else /*if(time_type==1) */
	   { /* want local time - to high resolution (1us for Windows) */
#if 0 && (defined(_WIN32) || defined(_WIN64))  /* for windows - this was the simplest solution I found that works, but it only gives 1ms resolution*/
		SYSTEMTIME st;
		struct tm tmv;	
		GetLocalTime(&st);
		tmv.tm_sec = st.wSecond;
		tmv.tm_min = st.wMinute;
		tmv.tm_hour = st.wHour;
		tmv.tm_mday = st.wDay;
		tmv.tm_mon = st.wMonth - 1;
		tmv.tm_year = st.wYear - 1900;
		tmv.tm_isdst = 0;	
		sp->type = C_DOUBLE; /* should not be needed ! */
	    sp->dval=(double)mktime(&tmv) + (double)(st.wMilliseconds)/1000.0; /* gives 1ms resolution */   
	    return sp ;		 
#else /* this might work on linux as well and gives 1us resolution */	
		time_t ti;// time_t is correct as we don't call any ya_xxx functions
		struct tm* tm_p;	 
		struct timeval tv;
		gettimeofday(&tv, NULL);
		ti=tv.tv_sec; /* this has type time_t */
		tm_p=localtime(&ti);/* there is no "race" here as we always use the time returned by a single call to gettimeofday() */
		sp->type = C_DOUBLE; /* should not be needed , as should already be a double */
#if 1
		tm_p->tm_isdst = 0; /* want local time */
		sp->dval=(double)mktime(tm_p)+(double)(tv.tv_usec)/1e6; /* 1us resolution */
#else
		sp->dval=(double)tv.tv_sec+(double)(tv.tv_usec)/1e6+(double)tm_p1->tm_gmtoff; /* 1us resolution, tm_gmtoff only exists on linux */
#endif		
		return sp;
#endif		 
		}
}    
#else
/* systime() returns number of seconds since epoch as per mawk 1.3.4 and gawk */
CELL *
bi_systime(CELL *sp)
{
    sp++;
    sp->type = C_DOUBLE; 
    sp->dval = (double)time(NULL);/* Note time returns a 64 bit number so casting to a double may loose resolution. 
								     In April 2020 [50 years after epoch of 1970-01-0100:00:00 UTC ] it was only 1586616274, so this will not happen for a LONG time  */								     
    return sp ;
}
#endif

/* mktime(datespec[,format])
If only 1 argument is given:
	   datespec is a string of the form YYYY MM DD HH MM SS [DST]
	   Note that in wmawk2 SS is read as a floating point number so 1.23 is valid for SS (as well as integers) - all the others are signed integers
	   DST if present, if positive daylight savings time (summer time) is active, if 0 its not active and negative values means its unknown (in which case mktime will try and work out if summer time is active or not)
If 2 args are given then format is a ya_strptime format string which is applied to "datespec"

Returns time since epoch in secs, or -1 if an error is found (both args must be strings, datespec must match format)
 
 Note 0 characters are not allowed in datespec or format (more accurately they will be considered as a string terminator and characters after the 0 will be ignored)  
*/
#if 1 /* new code - optional 2nd argument - a strptime() format string to specify how to convert 1st argument */
CELL * bi_mktime(CELL *sp)
{
	int n_args= sp->type;
    sp -= n_args;
    __time64_t result;// we will be using ya_xxx time functions
    struct tm my_tm;
    bool error=false;
    STRING *sval = string(sp);
	double secs=0;// we want to be able to read fractions of a second, not just integers
	memset(&my_tm, 0, sizeof(my_tm));
	init_strp_tz(&strp_tz); // initialise global "ya_time" structure in case ya_strptime() is used with a %z or %Z format
    if (!sval) error=true;// needs a string argument
	else
		{ // we have a string argument, decode it
		 if(n_args==1)	
		 	{// only 1 arg - format is fixed as YYYY MM DD HH MM SS [DST]
		     switch (sscanf(sval->str, "%d %d %d %d %d %lf %d",
				   &my_tm.tm_year,
				   &my_tm.tm_mon,
				   &my_tm.tm_mday,
				   &my_tm.tm_hour,
				   &my_tm.tm_min,
				   &secs,
				   &my_tm.tm_isdst)) 
				{
		    	 case 7:
					break;
		    	 case 6:
					my_tm.tm_isdst = -1;	/* ask mktime to get timezone */
					break;
		    	 default:
		    		error=true;
		    	}
		     my_tm.tm_year -= 1900;// awk expects full 4 digit years C struct wants years from 1900
		 	 my_tm.tm_mon -= 1;// awk expects months 1-12, C struct wants 0-11
		 	 my_tm.tm_sec = 0; // secs (as a double) will be added after conversion of the rest of the date/time
		    }
		 else
		 	{// we have a 2nd arg which specifies the format
		 	 STRING *sval2 = string(sp+1);
		 	 if(!sval2) error=true; // 2nd arg not valid (not a string)
		 	 else
		 	 	{char *end=ya_strptime(sval->str,sval2->str,&my_tm);// need to check return value (1st char not matched)
		 	 	 secs=strp_tz.f_secs; // fractions of secs which we need to add to result later
		 	 	 if(*end) error=true; // requires exact match 
		 	 	}
		 	}
		}
    if (error) 
		{
		 result = -1;
		 secs=0; // just in case changed by scanf
    	} 
	else 
		{ // if a 2nd arg was supplied, it may have found a time zone string (%Z) or an offset to UTC (%z) 
		  // we initialiased strp_tz at the start of this function, so we can just check values in this struct without worring about the number of params
		 if(strnicmp(strp_tz.tz_name,"UTC",32)==0) // 32 is max size of a tz name in Windows, both strings should be null terminated so should never hit this limit
		 	{// %Z found UTC - input is in UTC (case does not matter) can convert my_tm directly without worrying about timezone, dst etc
			 result=ya_mktime(&my_tm); // convert as UTC
			 strp_tz.tz_off_mins=strp_tz_default; // ignore any %z value (so will be ignored by strftime() as well as time entered wil be time output )
			}
		 else if(strp_tz.tz_off_mins!=strp_tz_default) 
		 	{ // %z found a number for the time zone offset - use that. If %Z was also provided it will be saved and can be used by next strftime() [ via a %Z format]
		 	 result=ya_mktime(&my_tm)-60*strp_tz.tz_off_mins; // convert as UTC,then correct for time zone offset (which is in mins) 
		 	}
		 
		 else result = mktime(&my_tm); // do actual conversion - note this assumes the time stamp is in local time as set on this computer - it will work out dst if not given
    	}
    while (n_args > 1) 
		{
		 n_args--;
		 cell_destroy(sp + n_args);
    	}
    sp->type = C_DOUBLE;
    sp->dval = secs+(double) result;
    return sp;
}

#else
CELL * bi_mktime(CELL *sp)
{
    time_t result;
    struct tm my_tm;
    bool error=false;
    STRING *sval = string(sp);
	double secs=0;// we want to be able to read fractions of a second, not just integers
    if (!sval) error=true;// needs a string argument
	else
		{ // we have a string argument, decode it	
	     memset(&my_tm, 0, sizeof(my_tm));
	     switch (sscanf(sval->str, "%d %d %d %d %d %lf %d",
			   &my_tm.tm_year,
			   &my_tm.tm_mon,
			   &my_tm.tm_mday,
			   &my_tm.tm_hour,
			   &my_tm.tm_min,
			   &secs,
			   &my_tm.tm_isdst)) 
			{
	    	 case 7:
				break;
	    	 case 6:
				my_tm.tm_isdst = -1;	/* ask mktime to get timezone */
				break;
	    	 default:
	    		error=true;
	    	}
		}
    if (error) 
		{
		 result = -1;
		 secs=0; // just in case changed by scanf
    	} 
	else 
		{
		 my_tm.tm_year -= 1900;// awk expects full 4 digit years C struct wants years from 1900
		 my_tm.tm_mon -= 1;// awk expects months 1-12, C struct wants 0-11
		 my_tm.tm_sec = 0; // secs (as a double) will be added after conversion of the rest of the date/time
		 result = mktime(&my_tm); // do actual conversion
    	}
    cell_destroy(sp);
    sp->type = C_DOUBLE;
    sp->dval = secs+(double) result;
    return sp;
}
#endif
/*  strftime([format [, timestamp [, utc-flag] ] ])
    should be equal to gawk strftime. all parameters are optional:
        format: ansi c strftime format descriptor. default is "%a %b %e %H:%M:%S %Z %Y" (from gawk 5.2 manual at https://www.gnu.org/software/gawk/manual/html_node/Time-Functions.html )
        timestamp: seconds since unix epoch. default is now
        utc: when set and != 0 date is utc otherwise local. default is 0 (local)
    Can use "" to get defaults for format and timestamp
*/
CELL *bi_strftime(CELL *sp)
{
    const char *format = "%a %b %e %H:%M:%S %Z %Y";// gawk 5.2 manual states this is the default - note this does not include fractions f a second, and does include time-zone
    __time64_t rawtime;// needed as we will be using ya_xxx time functions
    struct tm stm;
    int n_args;
    int utc;
    STRING *sval = NULL;	/* strftime(sval->str, timestamp, utc) */
    size_t result;
#define STRF_O_BUF_SIZE 1024 /* should easily be large enough for any reasonable format, ya_strftime() ensures we will not overflow this buffer  */
	char o_buff[STRF_O_BUF_SIZE];// for output string 
	// init_strp_tz(&strp_tz); - we cannot initialise it here as might have been set from previous mktime() in which case we need %Z/%z data
	strp_tz.f_secs_p10=6; // 1us resolution to match systime() above - only works with ya_strftime
	strp_tz.f_secs=0; // fraction of seconds for time stamp - only works with ya_strftime
    n_args = sp->type;
    sp -= n_args;

    if (n_args > 0) 
		{
		 if (sp->type != C_STRING)
		    cast1_to_s(sp);
		 /* don't use < C_STRING shortcut */
		 sval = string(sp);
	
		 if ((int) sval->len != 0)	/* strftime on valid format */
		    format = sval->str;
    	} 
	else 
		{
		 sp->type = C_STRING;
    	}

	 bool arg2default=false;// true is 2nd arg is ""
    if (n_args > 1) 
		{
		 if (sp[1].type != C_DOUBLE)
		 	{// see if user has used "" for default param [needed if utc flag is required]
		 	 if (sp[1].type == C_STRING)
		 	 	{STRING *sval2 = NULL;
		 	 	 sval2 = string(sp+1);
		 	 	 if ((int) sval2->len == 0) arg2default=true;
		 	 	 //if (sval2) free_STRING(sval2); - don't free it here - will recover space on cell_destroy() later
		 	 	}
		 	  if(!arg2default) cast1_to_d(sp + 1); // if not "" convert to a number
		 	}
		 if(!arg2default)
		 	{	
		 	 rawtime = d_to_i64(sp[1].dval);
		 	 strp_tz.f_secs=sp[1].dval-(double)rawtime;// fractions of a second - only works with ya_strftime
		 	}
		 
    	}
	else arg2default=true;
	
	if(arg2default)
		{// default for arg 2 is "now" as a UTC time 
#if 1 	 /* get time to 1us resolution - like systime(0) */
		 /* want UTC time - to high resolution (1us here) */
		 struct timeval tv;
		 gettimeofday(&tv, NULL);
		 rawtime=(double)tv.tv_sec; /* 1sec resolution */
		 strp_tz.f_secs=(double)(tv.tv_usec)/1e6; /* 1us resolution */
#else		
		 time(&rawtime);
#endif		 
    	}

    if (n_args > 2) 
		{
		 if (sp[2].type != C_DOUBLE)
		    cast1_to_d(sp + 2);
		 utc = d_to_int(sp[2].dval);
    	}
	else 
		{
		 utc = 0;
    	}
    	
    if (utc != 0)
		{sec_to_tm(rawtime,&stm); // UTC time does not require any special handling here
		 ya_tzset(ya_tz_UTC); // tell ya_strftime time is UTC 
		 stm.tm_isdst=0; // there is no daylight savings time with UTC
		}
    else
    	{// for local time, things are harder as there may be a time offset (which may depend on day light savings time)   	
		 // here we use gmtime() and localtime() functions to convert the UTC time (in secs) and use the difference in the results as an offset (in hrs/mins) on rawtime 
		 // we must do this as we want to know DST in particular at the time of the timestamp, not the time now (which is what _tzset() would give us )
		 
		 // first deal with the case where the time came from a mktime call with 2 params that had a %Z or %z format to set the timezone
		 if(strnicmp(strp_tz.tz_name,"UTC",32)==0)  // 32 is max size of a tz name in Windows, both strings should be null terminated so should never hit this limit
		 	{// %Z found UTC - input is in UTC (case does not matter) can convert directly without worrying about timezone, dst etc
		 	 sec_to_tm(rawtime,&stm); // convert as UTC (above)
		 	 ya_tzset(ya_tz_UTC); // tell ya_strftime time is UTC 
		 	 stm.tm_isdst=0; // there is no daylight savings time with UTC
			}
		 else if(strp_tz.tz_off_mins!=strp_tz_default) 
		 	{ // %z found a number for the time zone offset - use that. If %Z was also provided it will used here [ via a %Z format]
		 	 sec_to_tm(rawtime,&stm); // convert as UTC (above) 
		 	 rawtime+=60*strp_tz.tz_off_mins; //  correct for time zone offset (which is in mins) [ when we read this in mktime() we subtracted this to get UTC, here we want local time so need to add it back]
		 	 ya_tzset(ya_tz_auto); // use timezone name from %Z if given, otherwise assume its the same as this PC's local time
		 	 stm.tm_isdst=0; // there is no daylight savings time in this case (its assumed this is taken account of in %z value and %Z name)
		 	}
		 else if(strp_tz.tz_name[0]!=0)
		 	{ // user has %Z but no %z and timezone specified in 1st arg is not UTC - we pass on time as found without conversion
		 	 sec_to_tm(rawtime,&stm); // convert as UTC (above) 
		 	 ya_tzset(ya_tz_strptime); // use timezone name from %Z 
		 	 stm.tm_isdst=0; // there is no daylight savings time in this case 		 	
		 	}
		 else
		 	{// deal with local time in timezone set on this computer
			 struct tm* tm_p;
			 time_t ti=rawtime;// time_t is correct here as we don't use ya_xxx time functions, rather we use the "main" C library as we need code that processes timezone and DST
			 int hr_local,hr_utc,min_local,min_utc;
			 tm_p=gmtime(&ti);/* UTC time : there is no "race" here as we always use the same time  */
			 hr_utc=tm_p->tm_hour;
			 min_utc=tm_p->tm_min;	
			 tm_p=localtime(&ti);/* there is no "race" here as we always use the same time - do local 2nd as we want daylight savings time indicator */
			 hr_local=tm_p->tm_hour;
			 min_local=tm_p->tm_min;		 	
			 rawtime+=(min_local-min_utc)*60+(hr_local-hr_utc)*3600 ; // rawtime is in secs, so this corrects for local time
			 sec_to_tm(rawtime,&stm); // convert corrected time	
			 ya_tzset(ya_tz_timezone); // tell ya_strftime time is "localtime" 	 
			 strp_tz.tz_off_mins=0; // zero as we have already corrected for this above
			 stm.tm_isdst=tm_p->tm_isdst; // we want timezone to reflect localtime	 
		 	}		 	 	 
		}

    result = ya_strftime(o_buff, /* result= nos of chars put into o_buff */
		      sizeof(o_buff),
		      format,
		      &stm);
#if 0
	printf(" strp_tz.tz_name=\"%s\" strp_tz.tz_off_mins=%d\n",strp_tz.tz_name,strp_tz.tz_off_mins);
	printf(" _daylight=%d _timezone=%d _tzname[0]=\"%s\" _tzname[1]=\"%s\" sizeof(strp_tz.tz_name)=%zu [expect 5]\n",_daylight,_timezone,_tzname[0],_tzname[1],sizeof(strp_tz.tz_name));
    printf("bi_strftime(%s, \"%d/%d/%d %d:%d:%d tm_isdst=%d\", utc=%d) ->%s\n",
	   format,
	   stm.tm_year+1900,
	   stm.tm_mon+1,
	   stm.tm_mday,
	   stm.tm_hour,
	   stm.tm_min,
	   stm.tm_sec,
	   stm.tm_isdst,
	   utc,
	   o_buff
	   );
#endif
	init_strp_tz(&strp_tz); // we can clear this now ready for next mktime call
    if (sval) free_STRING(sval);// need to free string before we overwrite pointer with new_STRING2() below

    sp->ptr = (PTR) new_STRING2(o_buff, result);

    while (n_args > 1) 
		{
		 n_args--;
		 cell_destroy(sp + n_args);
    	}
    return sp;
}
#endif

#ifdef MAWK_BIT_FUNS
/*********************************************************************
	Bit-Manipulation functions  - added by Peter Miller 13-10-2026
	
	Note these work on 32 bit unsigned variables 
	This is because we store numbers in doubles and that limits us to a 53 bit mantissa (+sign-bit+10 bit exponent, and a "hidden bit")
	Potentially we could use 53bits, but thats a "strange" number - 32 bits seems more sensible
	gawk 3.1 uses "unsigned long" which on Windows (w32 & w64) is 32 bits, while Unix/Linux unsigned long is 32 bits for -m32 and 64 bits for -m64 - see https://stackoverflow.com/questions/384502/what-is-the-bit-size-of-long-on-64-bit-windows#384672
	These are all gawk 3.1 extensions.
 *********************************************************************/	 

// convert double to uint32_t - max value is UINT32_MAX (4,294,967,295 = 0xFFFF,FFFF) - leverages d_to_u64() in int.c to ensure its compatible with other places in wmawk (e.g. printf %x etc) 
// conversion of uint32_t to double is exact and portable, so does not need a special function
static inline uint32_t d_to_uint32(double x)
  {uint32_t r32;
   uint64_t r64;
   r64=d_to_u64(x); // convert to a 64 bit integer - this matches what is done for printf %x etc 
   r32=(uint32_t)(r64 & 0xFFFFFFFF);// then convert to 32 bits - doing so in a portable way
   return r32;
  }
  
CELL * bi_and(CELL *sp) 
  {
   sp-- ;
   if (TEST2(sp) != TWO_DOUBLES)  cast2_to_d(sp) ;
   uint32_t v1,v2;
   v1=d_to_uint32(sp->dval);
   v2=d_to_uint32((sp + 1)->dval);
   sp->dval = (double)(v1&v2) ;
   return sp ;
  }

CELL * bi_or(CELL *sp) 
  {
   sp-- ;
   if (TEST2(sp) != TWO_DOUBLES)  cast2_to_d(sp) ;
   uint32_t v1,v2;
   v1=d_to_uint32(sp->dval);
   v2=d_to_uint32((sp + 1)->dval);
   sp->dval = (double)(v1|v2) ;
   return sp ;
  }

CELL * bi_xor(CELL *sp) 
  {
   sp-- ;
   if (TEST2(sp) != TWO_DOUBLES)  cast2_to_d(sp) ;
   uint32_t v1,v2;
   v1=d_to_uint32(sp->dval);
   v2=d_to_uint32((sp + 1)->dval);
   sp->dval = (double)(v1^v2) ;
   return sp ;
  }  

CELL * bi_compl(CELL *sp) 
  {
   if (sp->type != C_DOUBLE)  cast1_to_d(sp) ;
   uint32_t v1;
   v1=d_to_uint32(sp->dval);   
   sp->dval = (double)(~v1) ;
   return sp ;  
  }
  
 CELL * bi_lshift(CELL *sp) 
  {
   sp-- ;
   if (TEST2(sp) != TWO_DOUBLES)  cast2_to_d(sp) ;
   uint32_t v1,v2;
   v1=d_to_uint32(sp->dval);
   v2=d_to_uint32((sp + 1)->dval);
   if(v2>=32) sp->dval=0;// shift in 0's, so too many shifts gives 0
   else if(v2==0) sp->dval=(double)v1; // <<0 does nothing
   else sp->dval = (double)(v1<<v2) ;// actual shift
   return sp ;
  }

CELL * bi_rshift(CELL *sp) 
  {
   sp-- ;
   if (TEST2(sp) != TWO_DOUBLES)  cast2_to_d(sp) ;
   uint32_t v1,v2;
   v1=d_to_uint32(sp->dval);
   v2=d_to_uint32((sp + 1)->dval);
   if(v2>=32) sp->dval=0;// shift in 0's, so too many shifts gives 0
   else if(v2==0) sp->dval=(double)v1; // >>0 does nothing
   else sp->dval = (double)(v1>>v2) ;// actual shift   
   return sp ;
  }     

/* strtonum(num) converts str to its numeric value allowing leading 0x for hex numbers and 0 for octal numbers 
  If string starts with a 0 and only contains chars 0..7 then its assumed to be an unsigned octal integer
  If string starts with 0x its assumed to be an unsigned hex integer
  otherwise its assumed to be a signed double precision number with optional decimal point and exponent
*/
CELL * bi_strtonum(CELL *sp) 
{  STRING *old;
   size_t len ;
   char *p;
   char *e;
   double d;
   bool done=false;
   if (sp->type < C_STRING)  cast1_to_s(sp) ;
   old=string(sp);
   len = old->len ;
   p=old->str;
   if(*p=='0')
   	{// starts with a zero digit, need to check for Octal or hex
   	 if(p[1]=='x' || p[1]=='X')
   	 	{// 0x => hex
   	 	 d=(double)strtoull(p, &e,0) ;// convert hex number
   	 	 done=true;// flag we have already done conversion
   	 	}
   	 else
   	 	{// just leading 0 (without an x) might be octal
   	 	 bool is_octal=true;// assume is octal
   	 	 for(size_t i=0;is_octal && i<len;++i)
   	 	 	if(p[i]<'0' || p[i]>'7') is_octal=false;
   	 	 // all digits 0..7 - is Octal - convert
   	 	 if(is_octal)
	   	 	{// octal
	   	 	 d=(double)strtoull(p, &e,0) ;// convert octal number
	   	 	 done=true;// flag we have already done conversion
	   	 	} 
		}
	}  	 	 
   if(!done)
   	{// conversion as a hex/Octal integer failed, try to convert as a double
#ifdef USE_FAST_STRTOD 
   	 d = fast_strtod(p, &e) ;
#else   
   	 d = strtod(p, &e) ;
#endif
	}   
   free_STRING(string(sp)) ;
   sp->type = C_DOUBLE ;
   if(e-p==len)
   		sp->dval = d ;
   else sp->dval=NAN;// if chars left after number then return nan - this matches the awk code in mystrtonum - convert string to number - from "GAWK: Effective awk programming", Arnold Robbins, Edition 5.3 , pp 263
   return sp ;
}
#endif // #ifdef MAWK_BIT_FUNS


/*************************************************
 miscellaneous builtins
 close, system and getline
 fflush
 *************************************************/

static double exit_status_d(int) ;

CELL *
bi_close(CELL* sp)
{
   int x ;

   if (sp->type < C_STRING)  cast1_to_s(sp) ;
   x = file_close((STRING *) sp->ptr) ;
   free_STRING(string(sp)) ;
   sp->type = C_DOUBLE ;
   sp->dval = exit_status_d(x) ;
   return sp ;
}


CELL *
bi_fflush(CELL* sp)
{
   int ret = 0 ;

   if ( sp->type == 0 )  {
       if (fflush(stdout) < 0) {
           write_error(stdout) ;
	   mawk_exit(2) ;
       }
   }
   else
   {
      sp-- ;
      if ( sp->type < C_STRING ) cast1_to_s(sp) ;
      ret = file_flush(string(sp)) ;
      free_STRING(string(sp)) ;
   }

   sp->type = C_DOUBLE ;
   sp->dval = (double) ret ;
   return sp ;
}

/* return from system(), wait(), pclose() is converted
           to a normal exit status or 256 + # of killing signal */
static double exit_status_d(int status)
{
#if defined(_WIN32) || defined(_WIN64) /* under windows just return exit status */
	return (double) status ;
#else	
    int ret ;
    if (status == -1) return -1.0 ;   
    if (WIFEXITED(status)) {
        ret = WEXITSTATUS(status) ;
    }
    else {
        ret = WTERMSIG(status) + 256 ; /* ok Arnold? */
    }

    return (double) ret ;
#endif        
}
        


CELL *
bi_system(CELL* sp)
{
    int status ;

    if (sp->type < C_STRING)  cast1_to_s(sp) ;
    flush_all_output() ;
    status = system(string(sp)->str) ;

    cell_destroy(sp) ;
    sp->type = C_DOUBLE ;
    sp->dval = exit_status_d(status) ;
    return sp ;
}



#if   MSDOS


CELL *
bi_system(sp)
   register CELL *sp ;
{
   int retval ;

   if (sp->type < C_STRING)  cast1_to_s(sp) ;
   retval = DOSexec(string(sp)->str) ;
   free_STRING(string(sp)) ;
   sp->type = C_DOUBLE ;
   sp->dval = (double) retval ;
   return sp ;
}

#endif


/*  getline()  */

/*  if type == 0 :  stack is 0 , target address

    if type == F_IN : stack is F_IN, expr(filename), target address
    if type == PIPE_IN : stack is PIPE_IN, target address, expr(pipename)
*/

CELL *
bi_getline(CELL* sp)
{
   CELL tc ;
   CELL* cp = 0 ;
   char *p = 0 ;
   size_t len ;
   FIN *fin_p ;


   switch (sp->type)
   {
      case 0:
	 sp-- ;
	 if (!main_fin)	 open_main() ;

	 if (!(p = FINgets(main_fin, &len)))  goto eof ;

	 cp = (CELL *) sp->ptr ;
	 if (TEST2(NR) != TWO_DOUBLES)	cast2_to_d(NR) ;
	 NR->dval += 1.0 ;  rt_nr++ ;
	 FNR->dval += 1.0 ; rt_fnr++ ;
	 break ;

      case F_IN:
	 sp-- ;
	 if (sp->type < C_STRING)  cast1_to_s(sp) ;
	 fin_p = (FIN *) file_find((STRING *)sp->ptr, F_IN) ;
	 free_STRING(string(sp)) ;
	 sp-- ;

	 if (!fin_p)  goto open_failure ;
	 if (!(p = FINgets(fin_p, &len)))
	 {
	    FINsemi_close(fin_p) ;
	    goto eof ;
	 }
	 cp = (CELL *) sp->ptr ;
	 break ;

      case PIPE_IN:
	 sp -= 2 ;
	 if (sp->type < C_STRING)  cast1_to_s(sp) ;
	 fin_p = (FIN *) file_find((STRING *)sp->ptr, PIPE_IN) ;
	 free_STRING(string(sp)) ;

	 if (!fin_p)  goto open_failure ;
	 if (!(p = FINgets(fin_p, &len)))
	 {
	    FINsemi_close(fin_p) ;
	    goto eof ;
	 }
	 cp = (CELL *) (sp + 1)->ptr ;
	 break ;

      default:
	 bozo("type in bi_getline") ;

   }

   /* we've read a line , store it */

   if (len == 0)
   {
      tc.type = C_STRING ;
      tc.ptr = STRING_dup(the_empty_str) ;
   }
   else
   {
      tc.type = C_MBSTRN ;
      tc.ptr = (PTR) new_STRING2(p,len) ;
   }

   slow_cell_assign(cp, &tc) ;

   cell_destroy(&tc) ;

   sp->dval = 1.0  ;  goto done ;
 open_failure:
   sp->dval = -1.0  ; goto done ;
 eof:
   sp->dval = 0.0 ;		 /* fall thru to done  */

 done:sp->type = C_DOUBLE;
   return sp ;
}

/**********************************************
 sub() and gsub()
 **********************************************/

/* helper function:
   inputs: replv is Replv_Data*
           match and m_len are a string and its length

	   The pieces of replv and & replaced by match
	   are copied to target

   return: the total size copied to target
*/

static size_t
replace_v_copy(char *target, const Replv_Data * replv, const char *match, size_t m_len)
{
    size_t ret = 0;
    unsigned cnt = replv->cnt;
    unsigned i;
    STRING **sv = replv->pieces;
    for (i = 0; i < cnt; i++) {
	STRING *str = sv[i];
	if (str) {
	    memcpy(target, str->str, str->len);
	    target += str->len;
	    ret += str->len;
	} else {
	    memcpy(target, match, m_len);
	    target += m_len;
	    ret += m_len;
	}
    }
    return ret;
}

/* entry:  sp[0] = address of CELL to sub on
	   sp[-1] = substitution CELL
	   sp[-2] = regular expression to match
*/

CELL *
bi_sub(CELL *sp)
{
    CELL *cp;			/* pointer to the replacement target */
    CELL tc;			/* build the new string here */
    CELL sc;			/* copy of the target CELL */
    char *front, *match, *back;	/* pieces */
    size_t front_len, match_len, back_len;
    size_t input_len;
    size_t result_len;

    sp -= 2;
    if (sp->type != C_RE)
	cast_to_RE(sp);
    if (sp[1].type != C_REPL && sp[1].type != C_REPLV)
	cast_to_REPL(sp + 1);
    cp = (CELL *) (sp + 2)->ptr;
    /* make a copy of the target, because we won't change anything
       including type unless the match works */
    cellcpy(&sc, cp);
    if (sc.type < C_STRING)
	cast1_to_s(&sc);
    front = string(&sc)->str;
    input_len = string(&sc)->len;

    if ((match = REmatch(front, string(&sc)->len, sp->ptr, &match_len, 0))) {
	front_len = (size_t) (match - front);
	back = match + match_len;
	back_len = input_len - front_len - match_len;

	if ((sp + 1)->type == C_REPLV) {
	    Replv_Data *rd = (Replv_Data *) (sp + 1)->ptr;
	    result_len = input_len + rd->piece_len
		+ (rd->amp_cnt - 1) * match_len;
	} else {
	    result_len = input_len + string(sp + 1)->len - match_len;
	}

	tc.type = C_STRING;
	tc.ptr = (PTR) new_STRING0(result_len);

	{
	    char *p = string(&tc)->str;

	    if (front_len) {
		memcpy(p, front, front_len);
		p += front_len;
	    }
	    if ((sp + 1)->type == C_REPL) {
		memcpy(p, string(sp + 1)->str, string(sp + 1)->len);
		p += string(sp + 1)->len;
	    } else {		/* C_REPLV  */
		size_t sz = replace_v_copy(p, (Replv_Data *) (sp + 1)->ptr,
					   match, match_len);
		p += sz;
	    }
	    if (back_len) {
		memcpy(p, back, back_len);
	    }
	}

	slow_cell_assign(cp, &tc);

	free_STRING(string(&tc));
    }

    free_STRING(string(&sc));
    repl_destroy(sp + 1);
    sp->type = C_DOUBLE;
    sp->dval = match != (char *) 0 ? 1.0 : 0.0;

    return sp ;
}

/* Gsub collects match information in a sequential container of
 * Match_Point
*/
typedef struct {
    const char *ptr;
    size_t len;
} Match_Point;

/* For 99.999% of uses, an  array would be big enough, but for the
 * other .001% we need something that can grow
*/

#ifdef   MEM_CHECK
#define GS_BUFFER_SZ   4	/* give list a workout */
#else
#define GS_BUFFER_SZ   512
#endif

typedef struct gsub_block {
    Match_Point buffer[GS_BUFFER_SZ];
    struct gsub_block *link;
} Gsub_Block;

static Gsub_Block *
grow_gs_list(Gsub_Block * tail)
{
    tail = tail->link = (Gsub_Block *) emalloc(sizeof(Gsub_Block));
    tail->link = 0;
    return tail;
}

static void
destroy_gs_list(Gsub_Block * p)
{
    while (p) {
	Gsub_Block *hold = p;
	p = p->link;
	free(hold);
    }
}

/*
   The caller owns the data pointed to by the input parms.
   The return is a new STRING allocated here but owned by the
   caller on return with
   replacement replacing each match of re in input_s.

   replacement is a simple replacement not one with &
*/

static STRING *
gsub(const PTR re,
     const STRING * replacement,
     const STRING * input_s,
     unsigned *cnt_p)
{
    Gsub_Block first_block;
    unsigned idx;
    Gsub_Block *const gs_list_base = &first_block;
    Gsub_Block *gs_block = gs_list_base;
    unsigned cnt;		/* number of matches */

    const char *input = input_s->str;
    const char *input_end = input + input_s->len;
    size_t output_len = input_s->len;

    gs_block->link = 0;

    /* get the matches */
    {
	int zero_match_ok = 1;
	/* get the first match */
	size_t m_len;
	const char *match_point =
	REmatch(input, input_s->len, re, &m_len, 0);

	if (match_point == 0) {
	    /* no matches, so no subs
	       add a ref cnt and return input_s */
	    STRING *ret = (STRING *) input_s;
	    *cnt_p = 0;
	    ret->ref_cnt++;
	    return ret;
	}

	/* have first match */
	gs_block->buffer[0].ptr = match_point;
	gs_block->buffer[0].len = m_len;
	output_len += (replacement->len - m_len);
	cnt = 1;
	idx = 1;
	if (m_len > 0) {
	    input = match_point + m_len;
	    /* after a non-null match, next match cannot be zero length
	       at front */
	    zero_match_ok = 0;
	} else {
	    input = match_point + 1;
	}

	/* get the rest */
	while (input <= input_end) {
	    match_point =
		REmatch(input, input_end - input, re, &m_len,
			1 /* turn off ^ */ );
	    if (match_point == 0) {
		break;
	    }

	    if (match_point == input && m_len == 0 && !zero_match_ok) {
		/* match of zero length to be skipped */
		input++;
		zero_match_ok = 1;
		continue;
	    }

	    gs_block->buffer[idx].ptr = match_point;
	    gs_block->buffer[idx].len = m_len;
	    output_len += (replacement->len - m_len);
	    cnt++;
	    if (m_len > 0) {
		input = match_point + m_len;
		zero_match_ok = 0;
	    } else {
		input = match_point + 1;
		zero_match_ok = 1;
	    }
	    idx++;
	    if (idx == GS_BUFFER_SZ) {
		gs_block = grow_gs_list(gs_block);
		idx = 0;
	    }
	}
    }

    *cnt_p = cnt;
    {				/* build the output and return it */
	STRING *output = new_STRING0(output_len);
	char *outp = output->str;
	const char *rep = replacement->str;
	size_t rep_len = replacement->len;

	size_t out_done = 0;	/* debug counter */

	idx = 0;
	gs_block = gs_list_base;
	input = input_s->str;

	while (1) {
	    size_t sz;
	    Match_Point mp = gs_block->buffer[idx];
	    sz = mp.ptr - input;
	    memcpy(outp, input, sz);
	    outp += sz;
	    out_done += sz;
	    /* append replacement */
	    memcpy(outp, rep, rep_len);
	    outp += rep_len;
	    out_done += rep_len;

	    if (mp.len == 0 && mp.ptr < input_end) {
		/* match is in front of mp.ptr */
		*outp++ = *mp.ptr;
		input = mp.ptr + 1;
		out_done += 1;
	    } else {
		input = mp.ptr + mp.len;
	    }

	    cnt--;
	    if (cnt == 0) {
		/* cpy what's left if any */
		if (input < input_end) {
		    memcpy(outp, input, input_end - input);
		    out_done += input_end - input;
		}
		break;
	    }
	    idx++;
	    if (idx == GS_BUFFER_SZ) {
		gs_block = gs_block->link;
		idx = 0;
	    }
	}
	/* done, cleanup and return */
	if (out_done != output->len) {
	    bozo("invalid output length in gsub");
	}
	destroy_gs_list(gs_list_base->link);
	return output;
    }
}

/*
   The caller owns the data pointed to by the input parms.
   The return is a new STRING allocated here but owned by the
   caller on return with
   replacev replacing each match of re in input_s.

   Mostly a copy of gsub() above, difference is
   replacev is a vector replacement, one with &
*/

static STRING *
gsubv(const PTR re,
      const Replv_Data * replacev,
      const STRING * input_s,
      unsigned *cnt_p)
{
    Gsub_Block first_block;
    unsigned idx;
    Gsub_Block *const gs_list_base = &first_block;
    Gsub_Block *gs_block = gs_list_base;
    unsigned cnt;		/* number of matches */

    const char *input = input_s->str;
    const char *input_end = input + input_s->len;
    size_t output_len = input_s->len;

    size_t replace_len = replacev->piece_len;
    unsigned amp_cnt = replacev->amp_cnt;

    gs_block->link = 0;

    /* get the matches */
    {
	int zero_match_ok = 1;
	/* get the first match */
	size_t m_len;
	const char *match_point =
	REmatch(input, input_s->len, re, &m_len, 0);

	if (match_point == 0) {
	    /* no matches, so no subs
	       add a ref cnt and return input_s */
	    STRING *ret = (STRING *) input_s;
	    *cnt_p = 0;
	    ret->ref_cnt++;
	    return ret;
	}

	/* have first match */
	gs_block->buffer[0].ptr = match_point;
	gs_block->buffer[0].len = m_len;
	output_len += (replace_len + (amp_cnt - 1) * m_len);
	cnt = 1;
	idx = 1;
	if (m_len > 0) {
	    input = match_point + m_len;
	    /* after a non-null match, next match cannot be zero length
	       at front */
	    zero_match_ok = 0;
	} else {
	    input = match_point + 1;
	}

	/* get the rest */
	while (input <= input_end) {
	    match_point =
		REmatch(input, input_end - input, re, &m_len,
			1 /* turn off ^ */ );
	    if (match_point == 0) {
		break;
	    }

	    if (match_point == input && m_len == 0 && !zero_match_ok) {
		/* match of zero length to be skipped */
		input++;
		zero_match_ok = 1;
		continue;
	    }

	    gs_block->buffer[idx].ptr = match_point;
	    gs_block->buffer[idx].len = m_len;
	    output_len += (replace_len + (amp_cnt - 1) * m_len);
	    cnt++;
	    if (m_len > 0) {
		input = match_point + m_len;
		zero_match_ok = 0;
	    } else {
		input = match_point + 1;
		zero_match_ok = 1;
	    }
	    idx++;
	    if (idx == GS_BUFFER_SZ) {
		gs_block = grow_gs_list(gs_block);
		idx = 0;
	    }
	}
    }

    *cnt_p = cnt;
    {				/* build the output and return it */
	STRING *output = new_STRING0(output_len);
	char *outp = output->str;

	size_t out_done = 0;	/* debug counter */

	idx = 0;
	gs_block = gs_list_base;
	input = input_s->str;

	while (1) {
	    size_t sz;
	    Match_Point mp = gs_block->buffer[idx];
	    sz = mp.ptr - input;
	    memcpy(outp, input, sz);
	    outp += sz;
	    out_done += sz;
	    /* append replacement */
	    sz = replace_v_copy(outp, replacev, mp.ptr, mp.len);
	    outp += sz;
	    out_done += sz;

	    if (mp.len == 0 && mp.ptr < input_end) {
		/* match is in front of mp.ptr */
		*outp++ = *mp.ptr;
		input = mp.ptr + 1;
		out_done += 1;
	    } else {
		input = mp.ptr + mp.len;
	    }

	    cnt--;
	    if (cnt == 0) {
		/* cpy what's left if any */
		if (input < input_end) {
		    memcpy(outp, input, input_end - input);
		    out_done += input_end - input;
		}
		break;
	    }
	    idx++;
	    if (idx == GS_BUFFER_SZ) {
		gs_block = gs_block->link;
		idx = 0;
	    }
	}
	/* done, cleanup and return */
	if (out_done != output->len) {
	    bozo("invalid output length in gsub");
	}
	destroy_gs_list(gs_list_base->link);
	return output;
    }
}

/* set up for call to gsub() */
CELL *
bi_gsub(CELL *sp)
{
    CELL *cp;			/* pts at the replacement target */
    CELL sc;			/* copy of replacement target */
    CELL tc;			/* build the result here */
    unsigned repl_cnt;

    sp -= 2;
    if (sp->type != C_RE)
	cast_to_RE(sp);
    if ((sp + 1)->type != C_REPL && (sp + 1)->type != C_REPLV)
	cast_to_REPL(sp + 1);

    cp = (CELL *) (sp + 2)->ptr;
    cellcpy(&sc, cp);
    if (sc.type < C_STRING) {
	cast1_to_s(&sc);
    }

    repl_cnt = 0;
    if ((sp + 1)->type == C_REPL) {
	tc.ptr = gsub(sp->ptr, string(sp + 1), string(&sc), &repl_cnt);
    } else {
	tc.ptr = (PTR) gsubv(sp->ptr, (Replv_Data *) (sp + 1)->ptr,
			     string(&sc), &repl_cnt);
    }

    if (repl_cnt) {
	tc.type = C_STRING;
	slow_cell_assign(cp, &tc);
    }

    /* cleanup */
    free_STRING(string(&sc));
    free_STRING(string(&tc));
    repl_destroy(sp + 1);

    sp->type = C_DOUBLE;
    sp->dval = (double) repl_cnt;

    return sp ;
}
