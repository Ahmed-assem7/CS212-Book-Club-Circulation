#pragma once
#include <iostream>
#include "clsInputValidate.h"
#include "Global.h"


using namespace std;

class clsSearchMemberScreen
{

private :

	static int _ReadMemberID()
	{
		cout << "\nEnter Member ID to search: ";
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

	static bool _SearchMoreOrNot()
	{
		bool searchMore = true;
		cout << "\n\nDo you want to search about another Member ? (y/n): ";
		searchMore = clsInputValidate::ReadYesNo();
		return searchMore;
	}

public:
	static void ShowSearchMemberScreen()
	{
		bool searchMore = true;

		do {
			system("cls");

			cout << "==========================================================\n";
			cout << "\t\tSearch Member Screen\n";
			cout << "==========================================================\n";

			int id = _ReadMemberID();

			Member* found = _FindMember(id);

			searchMore = _SearchMoreOrNot();

		} while (searchMore);
	}
};