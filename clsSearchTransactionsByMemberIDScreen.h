#pragma once

#include <iostream>
#include "clsInputValidate.h"
#include "Global.h"

using namespace std;

class clsSearchTransactionsByMemberIDScreen
{
private:
	static void _ShowScreenHeader(const string& title)
	{
		cout << "==========================================================\n";
		cout << "\t\t" << title << "\n";
		cout << "==========================================================\n";
	}
	static int _ReadMemberID()
	{
		cout << "\nEnter Member ID: ";
		int memberId = clsInputValidate::ReadIntNumber();
		return memberId;
	}
public:
	static void ShowSearchTransactionsByMemberIDScreen()
	{
		_ShowScreenHeader("Search Transactions by Member ID Screen.");
		
		int memberId = _ReadMemberID();
		cout << "\n";
		history.displayByMember(memberId);
	}
};

