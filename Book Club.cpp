#include <iostream>
#include "MemberList.h"
#include "BookList.h"
#include "clsMainScreen.h"
using namespace std;

int main()
{
	MemberList members;
	BookList bookList;
	clsMainScreen::ShowMainMenue(members, bookList);

	system("pause>0");
	return 0;
}