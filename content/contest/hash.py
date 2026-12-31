'''
* Author: Claude, Jeroen Op de Beek
* Date: 2026-12-31
* License: CC0
* Source: idea from KACTL's hash.sh
* Description: Prints your code with the hash of everything up to and including that line in front of
* it, like in this document. A typo is on the first line that differs. The last line is the hash in
* the caption. Spaces and // comments are ignored; leave out includes that are not in the listing.
* Usage: python3 hash.py < a.cpp
* Only lines 12 to 53: sed -n '12,53p' a.cpp | python3 hash.py
* Check hash.py itself: python3 hash.py < hash.py
* Status: tested
'''
import re, hashlib
s = ''
for l in open(0):
	s += re.sub(r'\s|/{2}.*', '', l)
	h = hashlib.md5(s.encode()).hexdigest()
	print(h[:2], l.rstrip())
print(h[:6])
