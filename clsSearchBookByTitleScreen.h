#pragma once
#include <iostream>
#include <string>
#include "clsInputValidate.h"
#include "Global.h"

using namespace std; 

class clsSearchBookByTitleScreen
{

private:
	static void _ShowScreenHeader(const string& title)
	{
		cout << "==========================================================\n";
		cout << "\t\t" << title << "\n";
		cout << "==========================================================\n";
	}
	
	static string _ReadBookTitle()
	{
		cout << "\nEnter Exact Book Title: ";
		string title = clsInputValidate::ReadString();
		return title;
	}

	static bool _SearchMoreOrNot()
	{
		bool searchMore = true;
		cout << "\n\nDo you want to search about another Book ? (y/n): ";
		searchMore = clsInputValidate::ReadYesNo();
		return searchMore;
	}

public:

	static void ShowSearchByTitleScreen()
	{

		bool searchMore = true;

		do {
			system("cls");

			_ShowScreenHeader("Search Book by Title");


			string title = _ReadBookTitle();

			Book* found = bookList.searchByTitle(title);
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

