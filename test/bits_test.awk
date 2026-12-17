# bits.awk - some tests for the bit manipulation functions in wmawk2 3v0
# also checks toupper() and tolower() work correctly with strings including zero characters
# Written by Peter Miller 15/10/2026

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

# bits2str -- convert to binary  from "Effective awk programming", Arnold Robbins, 3rd Edition, pp 165
function bits2str(bits,			data,mask)
	{if(bits==0) return "0"
	mask=1
	for(;bits!=0;bits=rshift(bits,1))
		data=(and(bits,mask)?"1":"0") data
		
	while((length(data)%8)!=0)
		data="0" data
	 return data
	}

# mystrtonum -- convert string to number - from 	"GAWK: Effective awk programming", Arnold Robbins, Edition 5.3 , pp 263, modified by Peter Miller to return "nan" and to correct regular expression for a floating point number
function mystrtonum(str, 		ret, n, i, k, c)
{
 if (str ~ /^0[0-7]*$/) {
	# octal
	n = length(str)
	ret = 0
	for (i = 1; i <= n; i++) {
	c = substr(str, i, 1)
	# index() returns 0 if c not in string,
	# includes c == "0"
	k = index("1234567", c)
	ret = ret * 8 + k
	}
 } else if (str ~ /^0[xX][[:xdigit:]]+$/) {
	# hexadecimal
	str = substr(str, 3) # lop off leading 0x
	n = length(str)
	ret = 0
	for (i = 1; i <= n; i++) {
	c = substr(str, i, 1)
	c = tolower(c)
	# index() returns 0 if c not in string,
	# includes c == "0"
	k = index("123456789abcdef", c)
	ret = ret * 16 + k
	}
 } else if (str ~ /^[-+]?([0-9]+([.][0-9]*([Ee][-+]?[0-9]+)?)?|([.]?[0-9]+([Ee][-+]?[0-9]+)?))$/) {  # was  /^[-+]?([0-9]+([.][0-9]*([Ee][0-9]+)?)?|([.][0-9]+([Ee][-+]?[0-9]+)?))$/ but that did not recognise 132e+2 for example 
	# decimal number, possibly floating point
	ret = str + 0
 } else
	ret = "nan" # Not A Number
 return ret
}

# convert 1st char of  str to a number 0-255 (or -1 on null string) - from AWK_library https://github.com/p-j-miller/AWK_library
function ord(str,    i)
{   if( !(" " in _ord_) )
		{# need to initialise lookup array (just once), this avoids the need for a BEGIN block and a separate function to do this
		 # print "ord(): initialising _ord_[]"
		 for (i = 0; i <= 255; i++) 
			_ord_[sprintf("%c", i)] = i
		 _ord_[""] = -1 # avoid having to make this a special case in the return below
		}
    return _ord_[substr(str, 1, 1)] # we don't need to check if there are any characters in str as that's already handled by _ord_[""]= -1
}

# display a string with chars in hex
function disp_str(str, 		   i)
{for(i=1;i<=length(str);++i)
	if(ord(substr(str,i,1))<20)
		printf("  <\\0x%02x>=0x%02x\n",ord(substr(str,i,1)),ord(substr(str,i,1)))
	else
		 printf("  <%s>=0x%02x\n",substr(str,i,1),ord(substr(str,i,1)))
}

BEGIN{errs=0
		   v1=0x93 # 1001 0011
	       v2=0x35 # 0011 0101
		   v3=0123 # should be octal 
		   v4=0128 # is decimal even though it starts with a 0
		   e="10010011"
		   printf("v1=0x%08x in binary is %s : should give %s\n",v1,bits2str(v1),e)
		   if(bits2str(v1)!=e) {print "  Error" ;errs++}
		   
		   e="00110101"
		   printf("v2=0x%08x in binary is %s : should give%s\n",v2,bits2str(v2),e)
		   if(bits2str(v2)!=e) {print "  Error" ;errs++}
		   
		   e="01010011"
		   printf("v3=0x%08x in binary is %s : should give %s\n",v3,bits2str(v3),e)
		   if(bits2str(v3)!=e) {print "  Error" ;errs++}
		   
		   e="10000000"
		   printf("v4=0x%08x in binary is %s : should give %s\n",v4,bits2str(v4),e)		
		   if(bits2str(v4)!=e)	 {print "  Error" ;errs++}
		   
		   v3=and(v1,v2)
		   e=0x00000011
		   printf("v1=0x%08x v2=0x%08x v1 and v2=0x%08x : should give 0x%08x\n",v1,v2,v3,e)
		   if(v3!=e) {print "  Error" ;errs++}
		   
		   v3=or(v1,v2)
		   e=0x000000b7
		   printf("v1=0x%08x v2=0x%08x v1  or v2=0x%08x : should give 0x%08x\n",v1,v2,v3,e)
		   if(v3!=e) {print "  Error" ;errs++}
		   
		    v3=xor(v1,v2)
			e=0x000000a6
		   printf("v1=0x%08x v2=0x%08x v1 xor v2=0x%08x : should give 0x%08x\n",v1,v2,v3,e)
		   if(v3!=e) {print "  Error" ;errs++}
				
		   v3=compl(v1)
		   e=0xffffff6c
		   printf("v1=0x%08x v2=0x%08x compl(v1)=0x%08x : should give 0x%08x\n",v1,v2,v3,e)
		   if(v3!=e) {print "  Error" ;errs++}
		   
		   v1=0
		   v3=compl(v1)
		   e=0xffffffff
		   printf("v1=0x%08x v2=0x%08x compl(v1)=0x%08x : should give 0x%08x\n",v1,v2,v3,e)
		   if(v3!=e) {print "  Error" ;errs++}
		   
		   # try unusual values (uses or 0 to view)
		   v2=0
		   v1=-1
		   v3=or(v1,v2)
		   e=0xffffffff
		   printf("v1=%g (0x%08x) v2=0x%08x v1  or v2=0x%08x : should give 0x%08x\n",v1,v1,v2,v3,e)
		   if(v3!=e) {print "  Error" ;errs++}
		   
		   v2=0
		   v1=0.5 # should truncate to give 0 (matches printf %x etc)
		   v3=or(v1,v2)
		   e=0x00000000
		   printf("v1=%g (0x%08x) v2=0x%08x v1  or v2=0x%08x : should give 0x%08x\n",v1,v1,v2,v3,e)
		   if(v3!=e) {print "  Error" ;errs++} 
		   
		   v2=0
		   v1=2^32 
		   v3=or(v1,v2)
		   e=0x00000000
		   printf("v1=%.0f (0x%08x) v2=0x%08x v1  or v2=0x%08x : should give 0x%08x\n",v1,v1,v2,v3,e)
		   if(v3!=e) {print "  Error" ;errs++}
		   
		   v2=0
		   v1=(2^32)+1 
		   v3=or(v1,v2)
		   e=0x00000001
		   printf("v1=%.0f (0x%08x) v2=0x%08x v1  or v2=0x%08x : should give 0x%08x\n",v1,v1,v2,v3,e)		
		   if(v3!=e) {print "  Error" ;errs++}
		   
		   # check shifts
		   v1=1
		   v2=0xaa55aa55
		   printf("v1=0x%08x v2=0x%08x : testing shifts:\n",v1,v2);
			for(i=-1;i<33;++i)
				{printf("i=%2d: v1<<i=0x%08x v2<<i=0x%08x v1>>i=0x%08x v2>>i=0x%08x\n",i,lshift(v1,i),lshift(v2,i),rshift(v1,i),rshift(v2,i) )
				 # left shift is *, right shift is divide
				 e=i<0?0:or(0,v1*(2^i))
				 if(e!=lshift(v1,i)) {printf("Error: left shift %d: lshift v1 gives 0x%08x *2^i gives 0x%08x\n",i, lshift(v1,i), e); errs++}
				 e=i<0?0:or(0,v2*(2^i))
				 if(e!=lshift(v2,i)) {printf("Error: left shift %d: lshift v2 gives 0x%08x *2^i gives 0x%08x\n",i, lshift(v2,i), e); errs++}
				 
				 e=i<0?0:or(0,v1/(2^i))
				 if(e!=rshift(v1,i)) {printf("Error: right shift %d: rshift v1 gives 0x%08x *2^i gives 0x%08x\n",i, rshift(v1,i), e); errs++}
				 e=i<0?0:or(0,v2/(2^i))
				 if(e!=rshift(v2,i)) {printf("Error: right shift %d: rshift v2 gives 0x%08x *2^i gives 0x%08x\n",i, rshift(v2,i), e); errs++}				 
				}
				
		 # check strtonum vs mystrtonum()
		 a[1] = "25"
		 a[2] = ".31"
		 a[3] = "0123" # octal
		 a[4] = "0128" # last digit is > 7 so this is decimal 128
		 a[5] = "0123z"
		 a[6] = "0xdeadBEEF"
		 a[7] = "0x1ffz"
		 a[8] = "123.45"
		 a[9] = "1.e3"
		 a[10] = "1.32"
		 a[11] = "1.32E2"
		 a[12] = "132E+2"
		 a[13] = "132E+22"
		 a[14] = "132E-2"
		 a[15] = "132E-22"
		 a[16] = "-12"
		 a[17] = "-12.1"
		 a[18] = "-12.1E2"
		 a[19] = "+12"
		 a[20] = "+12.1"
		 a[21] = "+12.1E2"		 
		 a[22] = "123.45z"
		 print "Checking strtonum():"
		 printf("  %-10s  %-10s  %-10s\n" ,"Input String", "strtonum()", "mystrtonum()")
		 for (i = 1; i in a; i++)
			{printf("    %-10s  %-10s  %-10s\n",a[i], "" strtonum(a[i]), "" mystrtonum(a[i]) )
			 if(strtonum(a[i])!=mystrtonum(a[i])) {print "  Error" ; errs++}
			}
		
		 print "checking toupper() and tolower():"
		 s="MiXeD cAsE 123"
		 printf("\"%s\": tolower()=\"%s\" toupper()=\"%s\"\n",s,tolower(s),toupper(s))
		 s0=sprintf("%s %c %s","MiXeD",0,"cAsE 123")
		 s0_l=tolower(s0)
		 s0_u=toupper(s0)
		 printf("\"%s\": tolower()=\"%s\" toupper()=\"%s\"\n",s0,s0_l,s0_u)
		 print "s0:"
		disp_str(s0)
		print "after tolower:"
		disp_str(s0_l)
		print "after toupper"
		disp_str(s0_u)
		# check results 
		o_a=ord("a")
		o_z=ord("z")
		o_A=ord("A")
		o_Z=ord("Z")
		# Check all lower case
		nos0=0
		for(i=1;i<=length(s0_l);++i)
			{o=ord(substr(s0_l,i,1))
			 if(o>=o_A && o<=o_Z)
				{printf("Error is uppercase:  <\\0x%02x>=0x%02x\n",ord(substr(s0_l,i,1)),ord(substr(s0_l,i,1)))
				 errs++
				}
			 if(o==0) nos0++
			}
		if(nos0!=1) {errs++; print "Error: wrong number of zero characters in lowercase string, expected 1 found",nos0 }
		# Check all upper case
		nos0=0
		for(i=1;i<=length(s0_u);++i)
			{o=ord(substr(s0_u,i,1))
			 if(o>=o_a && o<=o_z)
				{printf("Error is lowercase:  <\\0x%02x>=0x%02x\n",ord(substr(s0_u,i,1)),ord(substr(s0_u,i,1)))
				 errs++
				}
			 if(o==0) nos0++
			}
		if(nos0!=1) {errs++; print "Error: wrong number of zero characters in uppercase string, expected 1 found",nos0 }
		
		printf("\n \"bits\" test completed %d errors found\n",errs)
		printf("\n \"bits\" test completed %d errors found\n",errs) >"/dev/stderr"
		}