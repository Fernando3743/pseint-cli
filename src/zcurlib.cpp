#include "global.h"
#include <iostream>
using namespace std;

void lnx_setBackColor(int color);	
void lnx_setForeColor(int color);
void lnx_clrscr();
void lnx_gotoXY(int x, int y);
int lnx_getKey(void);
void lnx_hideCursor();
void lnx_showCursor();
void lnx_setTitle(const char* title);
void win_setBackColor(int color);	
void win_setForeColor(int color);
void win_clrscr();
void win_gotoXY(int x, int y);
int win_getKey(void);
void win_hideCursor();
void win_showCursor();
void win_setTitle(const char* title);


void setBackColor(int color) {
#if defined(__WIN32__) || defined(_WIN32)
	if (!for_pseint_terminal)
		win_setBackColor(color);
	else
#endif
		lnx_setBackColor(color);
}

void setForeColor(int color) {
#if defined(__WIN32__) || defined(_WIN32)
	if (!for_pseint_terminal)
		win_setForeColor(color);
	else
#endif
		lnx_setForeColor(color);
}

void clrscr() {
#if defined(__WIN32__) || defined(_WIN32)
	if (!for_pseint_terminal)
		win_clrscr();
	else
#endif
		lnx_clrscr();
}

void gotoXY(int x, int y) {
#if defined(__WIN32__) || defined(_WIN32)
	if (!for_pseint_terminal)
		win_gotoXY(x,y);
	else
#endif
		lnx_gotoXY(x,y);	
}

int getKey(void) {
	if (for_pseint_terminal) {
		cout<<"\033[zk";
		return cin.get();
	} else {
#if defined(__WIN32__) || defined(_WIN32)
		return win_getKey();
#else
		return lnx_getKey();
#endif
	}
}

void hideCursor() {
#if defined(__WIN32__) || defined(_WIN32)
	if (!for_pseint_terminal)
		win_hideCursor();
	else
#endif
		lnx_showCursor();	
}
void showCursor() {
#if defined(__WIN32__) || defined(_WIN32)
	if (!for_pseint_terminal)
		win_showCursor();
	else
#endif
		lnx_showCursor();
}

void setTitle(const char* title) {
#if defined(__WIN32__) || defined(_WIN32)
	if (!for_pseint_terminal)
		win_setTitle(title);
	else
#endif
		lnx_setTitle(title);	
}

string getLine() {
	if (for_pseint_terminal) cout<<"\033[zl";
	string s; getline(cin,s); return s;
}
