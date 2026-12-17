# time and check accuracy of sqrt(), time sin()
# results:
# 									  wmawk2 2v3 sqrt: 19.875 secs, 67.868 secs, 2.22e-16, sin():  7.807 secs  => using UCRT and gcc 15.2.0
#									  wmawk2 2v4 sqrt: 25.551 secs, 76.136 secs, 2.22e-16, sin():19.514 secs  => using cr_math_lib and gcc 16.2.0
# 2v4 compiled with gcc 15.3.0 gives sqrt: 26.570 secs, 75.464 secs, 2.22e-16, sin():19.557 secs (using cr_math_lib)
#									  wmawk2 3v0 sqrt: 20.460 secs, 70.385 secs, 2.22e-16, sin(): 9.285 secs => using cr_math_lib 1v2 and gcc 16.2.0
#
# conclusion - with wmawk 3v0 there is quite a small overhead to using cr_math_lib and anyway, its extremely unlikely that these functions will significantly impact the run-time of a real awk script
#
BEGIN{
	print "Checking sqrt"
	startt=systime(0)
	for(i=0;i<1e9;++i)
		{t=sqrt(i)
		}
	endt=systime(0)
	printf("Total time for sqrt(x)=%.3f secs\n",endt-startt)
	print "now checking accuracy:"
	maxe=0
	maxe_r=0
	maxe_i=0
	startt=systime(0)
	for(i=0;i<1e9;++i)
		{t=sqrt(i)
		 e=i-t*t
		 if(e<0) e=-e
		 if(i>0 && e/i>maxe_r) {maxe=e; maxe_i=i;maxe_r=e/i}
		}
	endt=systime(0)
	printf("Total time for check sqrt(x)=%.3f secs\n",endt-startt)
	printf("Max rel error of sqrt(x)=%.20g at x=%.20g abserror=%.20g\n",maxe/maxe_i,maxe_i,maxe)
	
	print "Checking sin(x)"
	startt=systime(0)
	for(i=0;i<=3.1415926;i+=1e-8)
		{t=sin(i)
		}
	endt=systime(0)
	printf("Total time for sin(x)=%.3f secs\n",endt-startt)	
	}