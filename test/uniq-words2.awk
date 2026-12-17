# example using RS  in wmawk2 manual, with timing added
BEGIN { RS = "[^A-Za-z]+"  
		start_t=systime(0)
		}

{  word[ $0 ] = "" }

END { delete word[""]
 for ( i in word ) cnt++
 print cnt
  print "uniq-words2.awk execution time was",systime(0)-start_t,"secs" >"/dev/stderr"
}
