#pragma once
#include <iostream>
#include "clsInputValidate.h"
#include "MemberList.h"
#include "BorrowQueue.h"
#include "TransactionHistory.h"

using namespace std;

class clsDeleteMemberScreen
{
public:
	static void ShowDeleteMemberScreen(MemberList& members, BorrowQueue& borrowQueue, TransactionHistory& history)
	{
		cout << "==========================================================\n";
		cout << "\t\tDelete Member Screen\n";
		cout << "==========================================================\n";

		cout << "\nEnter Member ID to delete: ";
		int id = clsInputValidate::ReadIntNumber();

		Member* found = members.searchMember(id);
		if (found == nullptr)
		{
			cout << "\nMember not found.\n";
			return;
		}

		if (history.hasActiveBorrow(id))
		{
			cout << "\nCannot delete member: This member still has a borrowed book.\n";
			return;
		}

		if (borrowQueue.hasPendingRequestForMember(id))
		{
			cout << "\nCannot delete member: This member has a pending borrow request.\n";
			return;
		}

		cout << "\nMember: " << found->name << " | Phone: " << found->phone << "\n";
		cout << "Are you sure you want to delete this member? (y/n): ";

		if (clsInputValidate::ReadYesNo())
		{
			members.deleteMember(id);
			members.saveToFile();
			cout << "\nMember deleted successfully.\n";
		}
		else
		{
			cout << "\nDeletion cancelled.\n";
		}
	}
};