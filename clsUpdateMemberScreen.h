#pragma once
#include <iostream>
#include "clsInputValidate.h"
#include "Global.h"


using namespace std;

class clsUpdateMemberScreen
{
private :

	static int _ReadMemberID()
	{
		cout << "\nEnter Member ID to update: ";
		int id = clsInputValidate::ReadIntNumber();
		return id;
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

	static Member* _FindMember(int id)
	{
		Member* found = members.searchMember(id);

		if (found == nullptr)
		{
			cout << "\nMember not found :-( \n";
		}
		else
		{
			cout << "\nMember found :-) \n\n";
			_PrintMemberCard(found);
		}
		return found;
	}

	static string _UpdateMemberName()
	{
		cout << "Enter New Name: ";
		string newName = clsInputValidate::ReadString();
		return newName;
	}

	static string _UpdateMemberPhone()
	{
		cout << "Enter New Phone: ";
		string newPhone = clsInputValidate::ReadString();
		return newPhone;
	}

	static bool _UpdateMoreOrNot()
	{
		bool updateMore = true;
		cout << "\n\nDo you want to update another Member ? (y/n): ";
		updateMore = clsInputValidate::ReadYesNo();
		return updateMore;
	}

public:
	static void ShowUpdateMemberScreen()
	{
		bool updateMore = true;

		do {
			system("cls");

			cout << "==========================================================\n";
			cout << "\t\tUpdate Member Screen\n";
			cout << "==========================================================\n";

			int id = _ReadMemberID();

			Member* found = _FindMember(id);

			if (found)
			{
				string newName = _UpdateMemberName();

				string newPhone = _UpdateMemberPhone();

				cout << "\nAre you sure you want to update this member? (y/n): ";

				if (clsInputValidate::ReadYesNo())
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
			updateMore = _UpdateMoreOrNot();

		} while (updateMore);
	}
};