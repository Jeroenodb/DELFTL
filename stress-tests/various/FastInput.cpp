#include "../utilities/template.h"
#include <unistd.h>

#include "../../content/various/FastInput.h"

const int BUF_SIZE = 1 << 16; // as in gc()

string tempdirname;
string tempfilename;

void test(const string& s, vi ints = {}) {
	// gc() has to be at EOF here, then it refills its buffer from the new file
	ofstream fout(tempfilename);
	fout << s;
	fout.close();
	FILE* ret = freopen(tempfilename.c_str(), "r", stdin);
	assert(ret == stdin);
	if (ints.empty()) {
		for (char c : s) {
			int c2 = gc();
			assert(c == c2);
		}
		assert(gc() == 0);
		assert(gc() == 0);
	} else {
		for (int x : ints) {
			int y = readInt();
			if (x != y) {
				cerr << "On input " << s << ", read " << y << " but expected " << x << endl;
			}
			assert(x == y);
		}
		rep(i,0,100) gc(); // skip to EOF for the next test
	}
}

int main() {
	// Unit test, not stress test, but oh well.
	char pattern[] = "/tmp/fastinputXXXXXX";
	tempdirname = mkdtemp(pattern);
	tempfilename = tempdirname + "/stdin.txt";

	// First test that the getchar implementation is correct:
	test("");
	test("a");
	test("ab");
	string s;
	for (int i = 0; i < BUF_SIZE; i++) s += (char)(i % 13);
	test(s);
	for (int i = 0; i < BUF_SIZE * 10 + 1; i++) s += (char)(i % 13);
	test(s);
	for (int i = 0; i < BUF_SIZE - 2; i++) s += (char)(i % 13);
	test(s);
	for (int i = 0; i < BUF_SIZE + 2; i++) {
		assert(gc() == 0);
	}

	// Then test that readInt() is:
	test("1", {1});
	test("12", {12});
	test("9\n", {9});
	test("12 ", {12});
	test("-23\n", {-23});
	test(" -4", {-4});
	test(" 5\n", {5});
	test("1 -2 ", {1, -2});
	test("  -34   56   ", {-34, 56});
	test(" \t\r\n5 -2 ", {5});
	test("0 -0 2147483647 -2147483647", {0, 0, INT_MAX, -INT_MAX});
	s = "";
	vi ints; // numbers crossing the buffer boundary
	rep(i,0,30000) ints.push_back(rand() * (i % 2 ? 1 : -1)), s += to_string(ints.back()) + (i % 3 ? " " : "\n");
	test(s, ints);

	unlink(tempfilename.c_str());
	rmdir(tempdirname.c_str());
	cout << "Tests passed!" << endl;
}
