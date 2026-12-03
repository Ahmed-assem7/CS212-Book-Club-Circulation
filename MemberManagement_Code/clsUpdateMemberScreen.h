#pragma once
#include <iostream>
#include "clsInputValidate.h"
#include "MemberList.h"

using namespace std;

class clsUpdateMemberScreen
{
public:
	static void ShowUpdateMemberScreen(MemberList& members)
	{
		cout << "==========================================================\n";
		cout << "\t\tUpdate Member Screen\n";
		cout << "==========================================================\n";

		cout << "\nEnter Member ID to update: ";
		int id = clsInputValidate::ReadIntNumber();

		Member* found = members.searchMember(id);
		if (found == nullptr)
		{
			cout << "\nMember not found.\n";
			return;
		}

		cout << "\nCurrent: " << found->name << " | Phone: " << found->phone << "\n";
		cout << "Enter New Name: ";
		string newName = clsInputValidate::ReadString();

		cout << "Enter New Phone: ";
		string newPhone = clsInputValidate::ReadString();

		cout << "\nAre you sure you want to update this member? (y/n): ";
		char confirm;
		cin >> confirm;

		if (confirm == 'y' || confirm == 'Y')
		{
			members.updateMember(id, newName, newPhone);
			members.saveToFile();
			cout << "\nMember updated successfully.\n";
		}
		else
		{
			cout << "\nUpdate cancelled.\n";
		}
	}
};