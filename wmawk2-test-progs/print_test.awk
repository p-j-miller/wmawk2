BEGIN{ # tests changes in wmawk2 2v1 using fpfmt etc
	# Written by Peter Miller 7/5/2026
	# Either redirect output to a file, or for or accurate timing redirect it to NUL ( >NUL or >NUL:)
	# On an Intel i10100 wmawk2.0 takes 56.453 secs and 2.1 takes 9.976 secs (5.6* faster)
	
	# Copyright (c) 2026 Peter Miller
	# Permission is hereby granted, free of charge, to any person obtaining a copy of
	# this software and associated documentation files (the "Software"), to deal in
	# the Software without restriction, including without limitation the rights to
	# use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies
	# of the Software, and to permit persons to whom the Software is furnished to do
	# so, subject to the following conditions:
	# The above copyright notice and this permission notice shall be included in all
	# copies or substantial portions of the Software.
	# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
	# IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
	# FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
	# AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
	# LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
	# OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
	# SOFTWARE.	
	 init()
	 start_t=systime(1)
     for(i=0;i<=max_test_nos+1e5;++i)	
		{if(i%10000 ==0) printf("*") >"/dev/stderr" # give user something to watch print * every 1e4 so should print 11 *'s
		 t=i<=max_test_nos?test_nos[i]:(prand()*2e10-1e10) # either value from "table" or random number +/-1e10
		 # cast to string
		 c=t+""
		 # sprintf
		 sd=sprintf("%d",t )
		 su=sprintf("%u",t)
		 se=sprintf("%e",t)
		 se0=sprintf("%.0e",t)
		 se1=sprintf("%.1e",t)
		 se2=sprintf("%.2e",t)
		 se3=sprintf("%.3e",t)
		 se4=sprintf("%.4e",t)
		 se5=sprintf("%.5e",t)
		 se6=sprintf("%.6e",t)
		 se7=sprintf("%.7e",t)
		 se8=sprintf("%.8e",t)
		 se9=sprintf("%.9e",t)

		 se10=sprintf("%.10e",t)
		 se11=sprintf("%.11e",t)
		 se12=sprintf("%.12e",t)
		 se13=sprintf("%.13e",t)
		 se14=sprintf("%.14e",t)
		 se15=sprintf("%.15e",t)
		 se16=sprintf("%.16e",t)
		 se17=sprintf("%.17e",t)
		 se18=sprintf("%.18e",t)
		 se19=sprintf("%.19e",t)

		 se20=sprintf("%.20e",t)
		 se21=sprintf("%.21e",t)
		 se22=sprintf("%.22e",t)
		 se23=sprintf("%.23e",t)
		 se24=sprintf("%.24e",t)
		 se25=sprintf("%.25e",t)
		 se26=sprintf("%.26e",t)
		 se27=sprintf("%.27e",t)
		 se28=sprintf("%.28e",t)
		 se29=sprintf("%.29e",t)
		 
		 sg=sprintf("%g",t)
		 sg0=sprintf("%.0g",t)
		 sg1=sprintf("%.1g",t)
		 sg2=sprintf("%.2g",t)
		 sg3=sprintf("%.3g",t)
		 sg4=sprintf("%.4g",t)
		 sg5=sprintf("%.5g",t)
		 sg6=sprintf("%.6g",t)
		 sg7=sprintf("%.7g",t)
		 sg8=sprintf("%.8g",t)
		 sg9=sprintf("%.9g",t)

		 sg10=sprintf("%.10g",t)
		 sg11=sprintf("%.11g",t)
		 sg12=sprintf("%.12g",t)
		 sg13=sprintf("%.13g",t)
		 sg14=sprintf("%.14g",t)
		 sg15=sprintf("%.15g",t)
		 sg16=sprintf("%.16g",t)
		 sg17=sprintf("%.17g",t)
		 sg18=sprintf("%.18g",t)
		 sg19=sprintf("%.19g",t)

		 sg20=sprintf("%.20g",t)
		 sg21=sprintf("%.21g",t)
		 sg22=sprintf("%.22g",t)
		 sg23=sprintf("%.23g",t)
		 sg24=sprintf("%.24g",t)
		 sg25=sprintf("%.25g",t)
		 sg26=sprintf("%.26g",t)
		 sg27=sprintf("%.27g",t)
		 sg28=sprintf("%.28g",t)
		 sg29=sprintf("%.29g",t)		 
		 
		 s1e=sprintf("%1e",t) # not accelerated
		 s1g=sprintf("%1g",t) # not accelerated
		 sE=sprintf("%E",t) # not accelerated
		 sE1=sprintf("%.1E",t) # not accelerated
		 sE10=sprintf("%.10E",t) # not accelerated
		 sE30=sprintf("%.30E",t) # not accelerated
		 sG=sprintf("%G",t) # not accelerated		
		 sG1=sprintf("%.1G",t) # not accelerated
		 sG10=sprintf("%.10G",t) # not accelerated
		 sG30=sprintf("%.30G",t) # not accelerated
		 
		 # do some basic round the loop tests
		 # DBL_DECIMAL_DIG is 17 so %.16e or %.17g should be round the loop exact
		 if(se16+0!=t)
			{errs++
			 printf("Error: se16=%s != t(%.16e - %.17g)\n",se16,t,t)>>"/dev/stderr"
			}
		 if(sg17+0!=t)
			{errs++
			 printf("Error: sg17=%s != t(%.16e - %.17g)\n",se16,t,t)>>"/dev/stderr"
			}			
		 # test print statement
		 print "print",i,t,c,sd,su,"SE",se,se0,se1,se2,se3,se4,se5,se6,se7,se8,se9, se10,se11,se12,se13,se14,se15,se16,se17,se18,se19, se20,se21,se22,se23,se24,se25,se26,se27,se28,se29 ,"SG",sg,sg0,sg1,sg2,sg3,sg4,sg5,sg6,sg7,sg8,sg9, sg10,sg11,sg12,sg13,sg14,sg15,sg16,sg17,sg18,sg19, sg20,sg21,sg22,sg23,sg24,sg25,sg26,sg27,sg28,sg29,"not acc",s1e,s1g,sE,sE1,sE10,sE30,sG,sG1,sG10,sG30
		 
		 # test printf statement
		 printf("printf %d :\"%s\"",i,c )
		 printf("%d ",t )
		 printf("%u ",t)
		 printf("e: %e ",t)
		 printf("%.0e ",t)
		 printf("%.1e ",t)
		 printf("%.2e ",t)
		 printf("%.3e ",t)
		 printf("%.4e ",t)
		 printf("%.5e ",t)
		 printf("%.6e ",t)
		 printf("%.7e ",t)
		 printf("%.8e ",t)
		 printf("%.9e ",t)

		 printf("%.10e ",t)
		 printf("%.11e ",t)
		 printf("%.12e ",t)
		 printf("%.13e ",t)
		 printf("%.14e ",t)
		 printf("%.15e ",t)
		 printf("%.16e ",t)
		 printf("%.17e ",t)
		 printf("%.18e ",t)
		 printf("%.19e ",t)

		 printf("%.20e ",t)
		 printf("%.21e ",t)
		 printf("%.22e ",t)
		 printf("%.23e ",t)
		 printf("%.24e ",t)
		 printf("%.25e ",t)
		 printf("%.26e ",t)
		 printf("%.27e ",t)
		 printf("%.28e ",t)
		 printf("%.29e ",t)
		 
		 printf("g: %g ",t)
		 printf("%.0g ",t)
		 printf("%.1g ",t)
		 printf("%.2g ",t)
		 printf("%.3g ",t)
		 printf("%.4g ",t)
		 printf("%.5g ",t)
		 printf("%.6g ",t)
		 printf("%.7g ",t)
		 printf("%.8g ",t)
		 printf("%.9g ",t)

		 printf("%.10g ",t)
		 printf("%.11g ",t)
		 printf("%.12g ",t)
		 printf("%.13g ",t)
		 printf("%.14g ",t)
		 printf("%.15g ",t)
		 printf("%.16g ",t)
		 printf("%.17g ",t)
		 printf("%.18g ",t)
		 printf("%.19g ",t)

		 printf("%.20g ",t)
		 printf("%.21g ",t)
		 printf("%.22g ",t)
		 printf("%.23g ",t)
		 printf("%.24g ",t)
		 printf("%.25g ",t)
		 printf("%.26g ",t)
		 printf("%.27g ",t)
		 printf("%.28g ",t)
		 printf("%.29g ",t)		 
		 
		 printf("not acc: %1e ",t) # not accelerated
		 printf("%1g ",t) # not accelerated
		 printf("%E ",t) # not accelerated
		 printf("%.1E ",t) # not accelerated
		 printf("%.10E ",t) # not accelerated
		 printf("%.30E ",t) # not accelerated
		 printf("%G ",t) # not accelerated		
		 printf("%.1G ",t) # not accelerated
		 printf("%.10G ",t) # not accelerated	
		 printf("%.30G ",t) # not accelerated
		 printf("\n")	
		}
	 end_t=systime(1)		
	 print "test finished in",end_t-start_t,"seconds",errs+0,"errors found"
	 print "test finished in",end_t-start_t,"seconds",errs+0,"errors found" >"/dev/stderr"		
	}


function prand() # Based on the portable random number generator from Numerical recipes 1st edition.  
		# Its advantage is that it should give identical results with all awk interpreters
		# Constants from table 3 in "TABLES OF LINEAR CONGRUENTIAL GENERATORS OF DIFFERENT SIZES AND GOOD LATTICE STRUCTURE" by PIERRE L’ECUYER, Jan 1999
		# Do not use this for any cryptographic applications, but its period of 34,359,738,337 should be adequate for many applications.
		# It was developed to generate test cases for various algorithms (like sort, median).
		# it generates a uniformly distributed random number between 0 and 1. 0 and 1 will never be generated.
		# Note Cliff random number generator is sometimes suggested for this type of application - but the author found this did not generate uniformly distributed random number between 0 and 1 
		# (it does does generate numbers between 0 and 1 but they are not uniformly distributed so for example do not give an average of 0.5 when a large number of values are generated).
		# Taking the average of a large number of values returned by prand() will give a number very close to 0.5
{if(rand_value<=0) rand_value=2147483647 # 2^31-1 is used as a seed - it could be any value >0. rand_value is a global variable, that's automatically created when required.
 rand_value=int((rand_value*185852) %34359738337 ) # rand_value*(m-1)<2^53 so will fit exactly in an ieee double 
 return rand_value/34359738337  # returns a number >0..<1   
}	

function init() # initialise test_nos array
{
	test_nos[0]= -1.79769313486231570814527423731704357e+308 # most negative floating point number
	test_nos[1]= -9007199254740991.0 # largest negative number mawk2 considers as an integer
	test_nos[2]=-10000000 # -10,000,000 should not be printed by fast integer routines
	test_nos[3]= -9999999 #  -9,999,999 most negative number that should be printed by fast integer routines
	test_nos[4]= -1
	test_nos[5]=0 # for most of the printing routines zero is a special case
	test_nos[6]=1
	test_nos[7]=99999999 #  99,999,999 most positive number that should be printed by fast integer routines
	test_nos[8]=100000000 # 100,000,000  should not be printed by fast integer routines
	test_nos[9]= 9007199254740991.0 # largest positive number mawk2 considers as an integer
	test_nos[10]= 1.79769313486231570814527423731704357e+308 # most positive floating point number
	# double specific values
	test_nos[11]=4.94065645841246544176568792868221372e-324 # denorm min
	test_nos[12]=2.22507385850720138309023271733240406e-308 # double min
	test_nos[12]=1.0+2.22044604925031308084726333618164062e-16 # dbl_epsilon
	test_nos[13]=4.94065645841246544176568792868221372e-324 # denorm min
	test_nos[14]=2.22507385850720138309023271733240406e-308 # double min
	test_nos[15]=1.0+2.22044604925031308084726333618164062e-16 # dbl_epsilon
    max_test_nos=15	
}