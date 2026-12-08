#include <iostream>
#include "MemberList.h"
#include "BookList.h"
#include "BorrowQueue.h"
#include "ReturnStack.h"
#include "TransactionHistory.h"
#include "clsMainScreen.h"
using namespace std;

int main()
{
	MemberList members;
	BookList bookList;
	BorrowQueue borrowQueue;
	ReturnStack returnStack;
	TransactionHistory history;

	clsMainScreen::ShowMainMenue(members, bookList, borrowQueue, returnStack, history);

	system("pause>0");
	return 0;
}