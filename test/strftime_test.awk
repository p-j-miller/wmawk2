# strftime_test.awk: test script for strftime.awk
# code written by Peter Miller 11/9/2024
# execute as wmawk2 -f  \AWK-library\strftime.awk -f strftime_test.awk
# Assumes wmawk2 version 2.0 or later as uses systime(0) and systime(1)
#
# This version 22-5-2026 Peter Miller - edited for use in wmawk2test.bat
# Version 23-10-2026 Peter Miller adds tests for new strftime() and mktime() built in functions
#
# Copyright (c) 2024 Peter Miller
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

BEGIN{# basic checks for strftime_awk() function
	errs=0

	printf "\nEPOCH (1 sec resolution):\n"
	t=0 # 1970-01-01 00:00:00.000000
	st=strftime_awk(t)
	print " date/time now is:",st
	t1=mktime_awk(st)
	printf(" t=%.6f\n strftime_awk() returned %s\n mktime_awk() returned %.6f\n",t,st,t1)
	if(t!=t1) {errs++;print " Error: value from systime() and from mktime_awk() should be equal"}
	if(st!="1970-01-01 00:00:00.000000") {errs++;print " Error: date-time should be 1970-01-01 00:00:00.000000"}
	
	printf "\n2024-09-11 20:07:31.021 (1ms resolution):\n"
	t=1726085251.021 # 2024-09-11 20:07:31.021
	st=strftime_awk(t)
	print " date/time now is:",st
	t1=mktime_awk(st)
	printf(" t=%.6f\n strftime_awk() returned %s\n mktime_awk() returned %.6f\n",t,st,t1)
	if(t!=t1) {errs++;print " Error: value from systime() and from mktime_awk() should be equal"}
	if(st!="2024-09-11 20:07:31.021000") {errs++;print " Error: date-time should be 2024-09-11 20:07:31.021000"}
	
	printf "\n2024-09-11 20:07:31.021234 (1us resolution):\n"
	t=1726085251.021234 # 2024-09-11 20:07:31.021234
	st=strftime_awk(t)
	print " date/time now is:",st
	t1=mktime_awk(st)
	printf(" t=%.6f\n strftime_awk() returned %s\n mktime_awk() returned %.6f\n",t,st,t1)
	if(t!=t1) {errs++;print " Error: value from systime() and from mktime_awk() should be equal"}
	if(st!="2024-09-11 20:07:31.021234") {errs++;print " Error: date-time should be 2024-09-11 20:07:31.021234"}
	printf("\n")
	
	# add tests for strftime() wmawk2 3v0 built in function
	# strftime([format [, timestamp [, utc-flag] ] ])
    # all parameters are optional:
    # format: ansi c strftime format descriptor. default is "%a %b %e %H:%M:%S %Z %Y" (from gawk 5.2 manual at https://www.gnu.org/software/gawk/manual/html_node/Time-Functions.html )
    #   timestamp: seconds since unix epoch. default is now
    #   utc: when set and != 0 date is utc otherwise local. default is 0 (local)
	# use same t as above
	# Note some of these will fail if local-time is not UK time - so this is trapped below (but less testing is done in this case)
	print "Testing strftime() built in function"
	local_tz=strftime("%Z") # just time zone
	local_tz=substr(strftime("%Z"),1,3) # eg GMT
	if(local_tz=="GMT")
		{print " Local time zone =GMT" >"/dev/stderr" # must go to stderr as we compare stdout to a fixed reference 
		st=strftime("%c %Z %S.%f",1726085251.021234,0) # utc flag=0 => local time
		st_ok="Wed Sep 11 21:07:31 2024 GMT Summer Time 31.021234"
		if(st!=st_ok) {errs++;print "Error 1 value from strftime()=",st,"not what was expected=",st_ok }
		# use same time with utc flag not present
		st=strftime("%c %Z %S.%f",1726085251.021234) # utc flag=default (0) => local time
		if(st!=st_ok) {errs++;print "Error 2 value from strftime()=",st,"not what was expected=",st_ok }
		st=strftime("",1726085251.021234,0) #  default format utc flag=0 => local time
		st_ok="Wed Sep 11 21:07:31 GMT Summer Time 2024"
		if(st!=st_ok) {errs++;print "Error 3 value from strftime()=",st,"not what was expected=",st_ok }
		# same time, utc flag not present
		st=strftime("",1726085251.021234) #  default format default utc flag(=0) => local time
		if(st!=st_ok) {errs++;print "Error 4 value from strftime()=",st,"not what was expected=",st_ok }
		# same time utc flag=1
		st=strftime("",1726085251.021234,1) #  default format  utc flag=1 => UTC time
		st_ok="Wed Sep 11 20:07:31 UTC 2024"
		if(st!=st_ok) {errs++;print "Error 5 value from strftime()=",st,"not what was expected=",st_ok }
		# same time with format specified, utc=1
		st=strftime("%c %Z %S.%f",1726085251.021234,1) # utc flag=1 (UTC)
		st_ok="Wed Sep 11 20:07:31 2024 UTC 31.021234"	
		if(st!=st_ok) {errs++;print "Error 6 value from strftime()=",st,"not what was expected=",st_ok }
		# 6 months earlier so not British summer time
		st=strftime("%c %Z %S.%f",1726085251.021234-365*24*3600/2) # utc flag=default (0) => local time
		st_ok="Wed Mar 13 08:07:31 2024 GMT Standard Time 31.021234"
		if(st!=st_ok) {errs++;print "Error 7 value from strftime()=",st,"not what was expected=",st_ok }
		}
	else
		{ print "Local time zone is",local_tz,"which is not GMT so only able to test UTC time"
		# same time utc flag=1
		st=strftime("",1726085251.021234,1) #  default format  utc flag=1 => UTC time
		st_ok="Wed Sep 11 20:07:31 UTC 2024"
		if(st!=st_ok) {errs++;print "Error 5 value from strftime()=",st,"not what was expected=",st_ok }
		# same time with format specified, utc=1
		st=strftime("%c %Z %S.%f",1726085251.021234,1) # utc flag=1 (UTC)
		st_ok="Wed Sep 11 20:07:31 2024 UTC 31.021234"	
		if(st!=st_ok) {errs++;print "Error 6 value from strftime()=",st,"not what was expected=",st_ok }
		}
	# cross check with awk functions
	t=1726085251.021234-365*24*3600/2
	st=strftime("%F %T.%f",t,1) # time stamp, t, is in UTC - format matches strftime_awk : yyyy-mm-dd HH:MM:SS.S
	sta=strftime_awk(t)
	if(st!=sta) {errs++;print "Error 10 value from strftime()=",st,"not what was expected from strftime_awk=",sta }
	t1=mktime_awk(st) # convert back to time-stamp
	if(t!=t1) {errs++;print " Error 11: value d from mktime_awk() =",t1,"should be equal to",t}
	# now check mawk2 built in function mktime(YYYY MM DD HH MM SS [DST])
	print "Testing mktime() built in function"
	st=strftime("%Y %m %d %H %M %S",t,1) # time stamp, t, is in UTC - format matches built in mktime YYYY MM DD HH MM SS
	# print "Testing mktime((YYYY MM DD HH MM SS [DST]) built in function on:",st >"/dev/stderr" # gives  2024 03 13 08 07 31 
	t1=mktime(st)
	if(int(t)!=t1) {errs++;print " Error 12: value d from built in mktime() =",t1,"should be equal to",t}
	# now check mktime() with fractions of a second
	st=strftime("%Y %m %d %H %M %S.%f",t,1) # time stamp, t, is in UTC - format matches built in mktime YYYY MM DD HH MM SS
	t1=mktime(st)
	if(t!=t1) {errs++;print " Error 13: value d from built in mktime() =",t1,"should be equal to",t}	
	# check DST flag
	t1=mktime(st " -1")  # auto
	if(t!=t1) {errs++;print " Error 14: value d from built in mktime() =",t1,"should be equal to",t}		
	t1=mktime(st " 0")  # not DST (which is correct for this date 
	if(t!=t1) {errs++;print " Error 15: value d from built in mktime() =",t1,"should be equal to",t}		
	t1=mktime(st " 1")  # force DST (so we get a value 1 hour out = 3600 secs)
	if(t!=t1+3600) {errs++;print " Error 16: value d from built in mktime() =",t1,"should be equal to",t}		
	# now try mktime with 2nd argument
	t1=mktime(st,"%Y %m %d %H %M %S.%f")
	if(t!=t1) {errs++;print " Error 17: value d from built in mktime() =",t1,"should be equal to",t}	
	t1=mktime(st,"%Y %m %d %H %M %S") # should fail (.%f missing so no fractions of a sec allowed so should return -1 = error
	if(-1!=t1) {errs++;print " Error 18: value d from built in mktime() =",t1,"should be equal to",-1}		
	# combine mktime with 2nd arg and strftime()
	st_ok="Thu Jan 11 21:07:31 2024 GMT 31.021234"
	t1=mktime(st_ok,"%c %Z %S.%f")
	st=strftime("%c %Z %S.%f",t1,0)
	if(st!=st_ok) {errs++;print " Error 19: strftime returned",tt,"should be equal to",st_ok}	
	# in summer time
	st_ok="Wed Sep 11 21:07:31 2024 BST 31.021234"
	t1=mktime(st_ok,"%c %Z %S.%f")
	st=strftime("%c %Z %S.%f",t1,0)
	if(st!=st_ok) {errs++;print " Error 20: strftime returned",tt,"should be equal to",st_ok}			
	
	st_ok="Thu Jan 11 21:07:31 2024 PST 31.021234"
	t1=mktime(st_ok,"%c %Z %S.%f")
	st=strftime("%c %Z %S.%f",t1,0)
	if(st!=st_ok) {errs++;print " Error 20: strftime returned",tt,"should be equal to",st_ok}		
	
	st_ok="Wed Sep 11 21:07:31 2024 PST 31.021234"
	t1=mktime(st_ok,"%c %Z %S.%f")
	st=strftime("%c %Z %S.%f",t1,0)
	if(st!=st_ok) {errs++;print " Error 20: strftime returned",tt,"should be equal to",st_ok}

	st_ok="Thu Jan 11 21:07:31 2024 UTC 31.021234"
	t1=mktime(st_ok,"%c %Z %S.%f")
	st=strftime("%c %Z %S.%f",t1,0)
	if(st!=st_ok) {errs++;print " Error 20: strftime returned",tt,"should be equal to",st_ok}

	st_ok="Wed Sep 11 21:07:31 2024 UTC 31.021234"
	t1=mktime(st_ok,"%c %Z %S.%f")
	st=strftime("%c %Z %S.%f",t1,0)
	if(st!=st_ok) {errs++;print " Error 20: strftime returned",tt,"should be equal to",st_ok}
	
	if(errs==0) 
		{print "All tests passed"
		 exit(0)
		}
	else 
		{print errs,"errors found"
		 exit(1)
		}
	}
	