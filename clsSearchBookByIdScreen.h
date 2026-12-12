#pragma once
#include <iostream>
#include <string>
#include "clsInputValidate.h"
#include "Global.h"

using namespace std; 

class clsSearchBookByIdScreen
{

private:
	static void _ShowScreenHeader(const string& title)
	{
		cout << "==========================================================\n";
		cout << "\t\t" << title << "\n";
		cout << "==========================================================\n";
	}
	static int _ReadBookID()
	{
		cout << "\nEnter Book ID: ";
		int id = clsInputValidate::ReadPositiveIntNumber();
		return id;
	}

	static bool _SearchMoreOrNot()
	{
		bool searchMore = true;
		cout << "\n\nDo you want to search about another Book ? (y/n): ";
		searchMore = clsInputValidate::ReadYesNo();
		return searchMore;
	}

public:

	static void ShowSearchByIdScreen()
	{

		bool searchMore = true;

		do {
			system("cls");
			_ShowScreenHeader("Search Book by ID Screen");


			int id = _ReadBookID();

			Book* found = bookList.searchById(id);
			if (found != nullptr)
			{
				cout << "\n";
				found->displayBook();
			}
			else
			{
				cout << "\nBook not found.\n";
			}

			
			searchMore = _SearchMoreOrNot();

		} while (searchMore);
	}

};

