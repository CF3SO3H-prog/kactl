# Hash ignoring whitespace/comments, to check typing. With 2nd arg s:
# hash of each {} over 2+ lines; 1st mismatch vs gray tags = the typo.
# usage: chmod +x hash.sh; ./hash.sh <file> [s]
cpp -dD -P -fpreprocessed $1 2>/dev/null | tr -d '[:blank:]' > /tmp/h
[ "$2" ] || { tr -d '[:space:]' < /tmp/h | md5sum | cut -c-6; exit; }
awk '{ a[NR] = $0; m = NR
  for (i = 1; i <= length($0); i++) { c = substr($0, i, 1)
    if (c == "{") s[++d] = NR
    if (c == "}" && d && s[d--] < m) m = s[d+1] }
  if (m < NR) { t = ""; for (j = m; j <= NR; j++) t = t a[j]
    printf "%s ", $0; fflush(); h = "md5sum | cut -c-3"
    print t | h; close(h) } }' /tmp/h
