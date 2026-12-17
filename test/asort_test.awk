# asort_test.awk - test asort function
# Written by Peter Miller 13/11/2026
# run with wmawk2 -f ..\..\..\AWK-library\qsort.awk -f  ..\..\..\AWK-library\prand.awk -f asort_test.awk
#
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

BEGIN{errs=0
		# 1st do example from awk book - checks we have the basic functionality correct
		a["last"] = "de"
		a["first"] = "sac"
		a["middle"] = "cul"		
		asort(a)
		if(a[1]!="cul") {++errs; printf("Error: a[1]=\"%s\" expected \"cul\"\n",a[1])}	
		if(a[2]!="de") {++errs; printf("Error: a[2]=\"%s\" expected \"del\"\n",a[2])}	
		if(a[3]!="sac") {++errs; printf("Error: a[3]=\"%s\" expected \"sac\"\n",a[3])}	
		delete a # start again, check asorti
		a["last"] = "de"
		a["first"] = "sac"
		a["middle"] = "cul"		
		asorti(a)
		if(a[1]!="first") {++errs; printf("Error: a[1]=\"%s\" expected \"first\"\n",a[1])}	
		if(a[2]!="last") {++errs; printf("Error: a[2]=\"%s\" expected \"last\"\n",a[2])}	
		if(a[3]!="middle") {++errs; printf("Error: a[3]=\"%s\" expected \"middle\"\n",a[3])}			
		delete a # start again	- my tests now	
		a[1]=5;a[2]=3;a[3]=9;a[4]=7
		r=asort(a); # b should not be created
		print r,"a:",a[1],a[2],a[3],a[4]
		print r,"b:",b[1],b[2],b[3],b[4] # this will create b
		# check sorted
		for(i=2;i<=r;++i) if(a[i]<a[i-1]) {++errs; printf("Error: a[%u]=%s < a[%u]=%s\n",i,a[i],i-1,a[i-1])}	
		delete a  # start again with an empty array a
		a[1]=5;a[2]=3;a[3]=9;a[4]=7
	    r=asort(a,b);
		print r,"a:",a[1],a[2],a[3],a[4]
		print r,"b:",b[1],b[2],b[3],b[4]	
		# check sorted
		for(i=2;i<=r;++i) if(b[i]<b[i-1]) {++errs; printf("Error: b[%u]=%s < b[%u]=%s\n",i,b[i],i-1,b[i-1])}	
		
		# now test strings
		a[1]="ee";a[2]="cc";a[3]="ii";a[4]="gg"
		r=asort(a); # b should not be changed,  a now has type "AY_SPLIT" - use the same indices to keep this as that uses a different branch in the asort code
		print r,"a:",a[1],a[2],a[3],a[4]
		print r,"b:",b[1],b[2],b[3],b[4]
		for(i=2;i<=r;++i) if(a[i]<a[i-1]) {++errs; printf("Error: a[%u]=%s < a[%u]=%s\n",i,a[i],i-1,a[i-1])}	
		a[1]="ee";a[2]="cc";a[3]="ii";a[4]="gg";# a now has type "AY_SPLIT" - use the same indices (and no "delete a") to keep this as that uses a different branch in the asort code
	    r=asort(a,b);
		print r,"a:",a[1],a[2],a[3],a[4]
		print r,"b:",b[1],b[2],b[3],b[4]	
	    for(i=2;i<=r;++i) if(b[i]<b[i-1]) {++errs; printf("Error: b[%u]=%s < b[%u]=%s\n",i,b[i],i-1,b[i-1])}	
		
		# now test mix of numbers and strings 
		a[1]="ee";a[2]=3;a[3]="ii";a[4]=7
		r=asort(a)  # b should not be changed,  a now has type "AY_SPLIT" - use the same indices to keep this as that uses a different branch in the asort code
		print r,"a:",a[1],a[2],a[3],a[4]
		print r,"b:",b[1],b[2],b[3],b[4]
		for(i=2;i<=r;++i) if(a[i]<a[i-1]) {++errs; printf("Error: a[%u]=%s < a[%u]=%s\n",i,a[i],i-1,a[i-1])}	
		# repeat after "delete a"
		delete a
		a[1]="ee";a[2]=3;a[3]="ii";a[4]=7
		r=asort(a) # b should not be changed,  a now has type "AY_SPLIT"
		print r,"a:",a[1],a[2],a[3],a[4]
		print r,"b:",b[1],b[2],b[3],b[4]		
		for(i=2;i<=r;++i) if(a[i]<a[i-1]) {++errs; printf("Error: a[%u]=%s < a[%u]=%s\n",i,a[i],i-1,a[i-1])}			
		a[1]="ee";a[2]=3;a[3]="ii";a[4]=7 # a now has type "AY_SPLIT" - use the same indices (and no "delete a") to keep this as that uses a different branch in the asort code
	    r=asort(a,b) # b is also now type  "AY_SPLIT"
		print r,"a:",a[1],a[2],a[3],a[4]
		print r,"b:",b[1],b[2],b[3],b[4]	
		for(i in b) printf("b[%d]=%s\n",i,b[i])
		for(i=1;i<=r;++i) printf("a[%d]=%-4s b[%d]=%s\n",i,a[i],i,b[i])
		for(i=2;i<=r;++i) if(b[i]<b[i-1]) {++errs; printf("Error: b[%u]=%s < b[%u]=%s\n",i,b[i],i-1,b[i-1])}	
		print ""
		# finally check with strings as indices
		delete a
		a["aaaa"]="bbb"
		a["yyyy"]="zzz"
		a["eeee"]="fff"
		a["jjjj"]="aaa"
		print "Before sort:"
		for(i in a) printf("a[%s]=%s\n",i,a[i])
		r=asort(a)
		print "asort(a) returns",r
		for(i in a) printf("a[%s]=%s\n",i,a[i])
		for(i=2;i<=r;++i) if(a[i]<a[i-1]) {++errs; printf("Error: a[%u]=%s < a[%u]=%s\n",i,a[i],i-1,a[i-1])}			
		
		# now check asorti
		delete a
		a["aaaa"]="bbb"
		a["yyyy"]="zzz"
		a["eeee"]="fff"
		a["jjjj"]="aaa"
		print "Before sort:"
		for(i in a) printf("a[%s]=%s\n",i,a[i])
		r=asorti(a)
		print "asorti(a) returns",r
		for(i in a) printf("a[%s]=%s\n",i,a[i])
		for(i=2;i<=r;++i) if(a[i]<a[i-1]) {++errs; printf("Error: a[%u]=%s < a[%u]=%s\n",i,a[i],i-1,a[i-1])}			
		delete a
		delete b
		a["aaaa"]="bbb"
		a["yyyy"]="zzz"
		a["eeee"]="fff"
		a["jjjj"]="aaa"
		print "Before sort:"
		for(i in a) printf("a[%s]=%s\n",i,a[i])
		r=asorti(a,b)
		print "asorti(a,b) returns",r
		for(i in a) printf("a[%s]=%s\n",i,a[i])
		for(i in b) printf("b[%s]=%s\n",i,b[i])
		for(i=1;i<=r;++i) printf("a[%d]=%-6s b[%d]=%s\n",i,a[i],i,b[i])	
		for(i=2;i<=r;++i) if(b[i]<b[i-1]) {++errs; printf("Error: b[%u]=%s < b[%u]=%s\n",i,b[i],i-1,b[i-1])}			
		
		# now test a big array
		 start_time=systime(1) # systime(1) gives UTC time to 1us resolution
		maxi=10000001 # number of array elements to sort, should be odd.
		pos_median=int((maxi+1)/2)
		for(i=1;i<=maxi;++i)
			arr[i]=arrq[i]=prand() # fill arrays with random positive numbers 0..1
		start_time=systime(1) # systime(1) gives UTC time to 1us resolution
		asort(arr)
		end_time=systime(1)
		asort_time=end_time-start_time		
		r=arr[ pos_median] # median
		printf("  asort of %d numbers took %.3f secs, median is %g\n",maxi,asort_time,r) > "/dev/stderr"
		# now check result
		if(r<0.4999 || r>0.5001) {errs++; printf("  Error - expected median to be 0.4999..0.5001\n")}	
		if(length(arr)!=maxi) {errs++;printf("Number of elements in arr changed - should be %d found %d\n",length(arr),maxi)}
		# now check result is sorted
		for(i=2;i<=maxi;++i) if(arr[i-1]>arr[i]) {errs++;printf("Array not properly sorted arr[%d]=%g arr[%d]=%g\n",i-1,arr[i-1],i,arr[i])}
		# now repeat using a qsort written in awk
		start_time=systime(1) # systime(1) gives UTC time to 1us resolution		
		qsort(arrq,maxi) 
		end_time=systime(1)
		qsort_time=end_time-start_time	
		rq=arrq[ pos_median] # median
		printf("  qsort (written in awk) of same %d numbers took %.3f secs, median is %g\n",maxi,qsort_time,rq) > "/dev/stderr"
		# check results are identical
		for(i=1;i<=maxi;++i)  if(arr[i]!=arrq[i]) {errs++;printf("Error: 2 sorts differ: arr[%d]=%g arrq[%d]=%g\n",i,arr[i],i,arrq[i])}
		printf("  asort_test: %u error(s) found\n",errs) > "/dev/stderr"
}