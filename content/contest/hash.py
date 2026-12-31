import re, hashlib
s = ''
for l in open(0):
	s += re.sub(r'\s|/{2}.*', '', l)
	h = hashlib.md5(s.encode()).hexdigest()
	print(h[:2], l.rstrip())
print(h[:6])
