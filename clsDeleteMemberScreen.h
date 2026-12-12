#pragma once
#include <iostream>
#include "clsInputValidate.h"
#include "Global.h"


using namespace std;

class clsDeleteMemberScreen
{
private :

	static int _ReadMemberID()
	{
		cout << "\nEnter Member ID to delete: ";
		int id = clsInputValidate::ReadIntNumber();
		return id;
	}

	static Member* _FindMember(int id)
	{
		Member* found = members.searchMember(id);
		if (found == nullptr)
		{
			cout << "\nMember not found.\n";
		}
		return found;
	}

	static bool _HasaBorrowedBook(int id)
	{
		if (history.hasActiveBorrow(id))
		{
			cout << "\nCannot delete member: This member still has a borrowed book.\n";
			return true;
		}
		return false;
	}

	static bool _HasaPendingBorrowRequest(int id)
	{
		if (borrowQueue.hasPendingRequestForMember(id))
		{
			cout << "\nCannot delete member: This member has a pending borrow request.\n";
			return true;
		}
		return false;
	}

	static void _PrintMemberCard(Member* m)
	{
		cout << "\nMember Card:";
		cout << "\n___________________";
		cout << "\nID       : " << m->id;
		cout << "\nName     : " << m->name;
		cout << "\nPhone    : " << m->phone;
		cout << "\n___________________\n";
	}

	static bool _DeleteMoreOrNot()
	{
		bool deleteMore = true;
		cout << "\n\nDo you want to delete another Member ? (y/n): ";
		deleteMore = clsInputValidate::ReadYesNo();
		return deleteMore;
	}

public:
	static void ShowDeleteMemberScreen()
	{
		bool deleteMore = true;

		do {
			system("cls");

			cout << "==========================================================\n";
			cout << "\t\tDelete Member Screen\n";
			cout << "==========================================================\n";


			int id = _ReadMemberID();

			Member* found = _FindMember(id);

			if (found == nullptr)
				return;

			if (_HasaBorrowedBook(id))
				return;

			if (_HasaPendingBorrowRequest(id))
				return;


			_PrintMemberCard(found);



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

			deleteMore = _DeleteMoreOrNot();

		} while (deleteMore);
	}
};