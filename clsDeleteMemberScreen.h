#pragma once
#include <iostream>
#include "clsInputValidate.h"
#include "MemberList.h"

using namespace std;

class clsDeleteMemberScreen
{
public:
	static void ShowDeleteMemberScreen(MemberList& members)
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

		cout << "\nMember: " << found->name << " | Phone: " << found->phone << "\n";
		cout << "Are you sure you want to delete this member? (y/n): ";
		char confirm;
		cin >> confirm;

		if (confirm == 'y' || confirm == 'Y')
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