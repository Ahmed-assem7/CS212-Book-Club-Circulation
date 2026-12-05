#pragma once
#include <iostream>
#include "clsInputValidate.h"
#include "MemberList.h"

using namespace std;

class clsRegisterNewMemberScreen
{
public:
	static void ShowRegisterNewMemberScreen(MemberList& members)
	{
		char answer = 'y';

		do {
			system("cls");
			cout << "==========================================================\n";
			cout << "\t\tRegister New Member Screen\n";
			cout << "==========================================================\n";

			Member m;

			cout << "\nEnter Member ID: ";
			m.id = clsInputValidate::ReadIntNumber();

			while (members.searchMember(m.id) != nullptr)
			{
				cout << "This ID already exists. Please enter another ID: ";
				m.id = clsInputValidate::ReadIntNumber();
			}

			cout << "Enter Member Name: ";
			m.name = clsInputValidate::ReadString();

			cout << "Enter Member Phone: ";
			m.phone = clsInputValidate::ReadString();

			if (members.addMember(m))
			{
				members.saveToFile();
				cout << "\nMember registered successfully.\n";
			}
			else
			{
				cout << "\nFailed to register member.\n";
			}

			cout << "\nDo you want to add another member? (y/n): ";
			cin >> answer;

		} while (answer == 'y' || answer == 'Y');
	}
};