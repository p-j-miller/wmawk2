# cmp.awk
# tests comparison operators
# Written by Peter Miller 20/11/2026
BEGIN{
	# special values
	pinf=1/0
	minf=-1/0
	nan=0/0
	# set up an array of values to test
	
	a[1]=minf
	a[2]=-1.7976931348623157e308 # - double max
	a[3]=-9223372036854775809# -(2^63+1)
	a[4]=-9223372036854775808# -2^63
	a[5]=-9223372036854775807 # -(2^63-1)
	a[6]=100
	a[7]=-2.2250738585072009e-308 # - min double - normalised
	a[8]=4.9406564584124654e-324 # - min double denorm
	a[9]=0
	a[10]=4.9406564584124654e-324 # - min double denorm
	a[11]=2.2250738585072009e-308 # - min double - normalised
	a[12]=100
	a[13]=9223372036854775807 # (2^63-1)
	a[14]=9223372036854775808# 2^63
	a[15]=9223372036854775809# (2^63+1)
	a[16]=18446744073709551615 # 2^64-1
	a[17]=18446744073709551616 # 2^64
	a[18]=1.7976931348623157e308 # - double max
	a[19]=pinf
	a[20]=nan
	a[21]="a"
	a[22]="aa"
	a[23]="b"
	a[24]="bb"
	#now do tests - note both args must be numeric for the comparison to be numeric, otherwise comparison as done as strings (unless they come from a field, getline, split, etc which is not true here)
	print " x,y,x<y,x<=y,x==y,x!=y,x>=y,x>y"
	printf("%15s %15s  %4s %4s %4s %4s %4s %4s\n","x","y","x<y","x<=y","x==y","x!=y","x>=y","x>y")
	for(i=1;i<=length(a);++i)
		for(j=1;j<=length(a);++j)
			{x=a[i]
			 y=a[j]
			 printf("%15s %15s %4d %4d %4d %4d %4d %4d\n", x,y,x<y,x<=y,x==y,x!=y,x>=y,x>y)
			}
	}