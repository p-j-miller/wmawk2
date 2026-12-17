# same as wc but use printf instead of print
{sum += NF}
END{ printf("%d,%d\n", NR, sum)}
