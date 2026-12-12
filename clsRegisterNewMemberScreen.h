#pragma once
#include <iostream>
#include "clsInputValidate.h"
#include "Global.h"


using namespace std;

class clsRegisterNewMemberScreen
{

private :

	static int _ReadMemberID()
	{
		Member m;

		cout << "\nEnter Member ID: ";
		m.id = clsInputValidate::ReadPositiveIntNumber();

		while (members.searchMember(m.id) != nullptr)
		{
			cout << "This ID is already exists. Please enter another ID: ";
			m.id = clsInputValidate::ReadPositiveIntNumber();
		}

		return m.id;
	}

	static string _ReadMemberName()
	{
		Member m;
		cout << "Enter Member Name: ";
		m.name = clsInputValidate::ReadString();
		return m.name;
	}

	static string _ReadMemberPhone()
	{
		Member m;
		cout << "Enter Member Phone: ";
		m.phone = clsInputValidate::ReadString();
		return m.phone;
	}


	static bool _AddMoreOrNot()
	{
		bool addMore = true;
		cout << "\nDo you want to add another member? (y/n): ";
		addMore = clsInputValidate::ReadYesNo();
		return addMore;
	}

public:
	static void ShowRegisterNewMemberScreen()
	{
		bool addMore = true;

		do {
			system("cls");
			cout << "==========================================================\n";
			cout << "\t\tRegister New Member Screen\n";
			cout << "==========================================================\n";

			Member m;

			m.id = _ReadMemberID();
			m.name = _ReadMemberName();
			m.phone = _ReadMemberPhone();

			

			if (members.addMember(m))
			{
				members.saveToFile();
				cout << "\nMember registered successfully.\n";
			}
			else
			{
				cout << "\nFailed to register member.\n";
			}

			addMore = _AddMoreOrNot();

		} while (addMore);
	}
};