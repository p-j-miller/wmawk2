# example 3 in wmawk2 manual, with timing added
BEGIN { FS = "[^A-Za-z]+" 
		start_t=systime(0)
		}

{ for(i = 1 ; i <= NF ; i++) word[$i] = "" }

END { delete word[""]
 for ( i in word ) cnt++
 print cnt
  print "uniq-words1.awk execution time was",systime(0)-start_t,"secs" >"/dev/stderr"
}
