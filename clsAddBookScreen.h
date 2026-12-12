#pragma once
#include <iostream>
#include <string>
#include "clsInputValidate.h"
#include "Global.h"

using namespace std;

class clsAddBookScreen
{

private :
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

		while (bookList.searchById(id) != nullptr)
		{
			cout << "This Book ID already exists. Enter another ID: ";
			id = clsInputValidate::ReadPositiveIntNumber();
		}

		return id;
	}

	static string _ReadBookTitle()
	{
		cout << "Enter Book Title: ";
		string title = clsInputValidate::ReadString();
		return title;
	}

	static string _ReadBookAuthor()
	{
		cout << "Enter Book Author: ";
		string author = clsInputValidate::ReadString();
		return author;
	}

	static bool _AddMoreOrNot()
	{
		bool addMore = true;
		cout << "\n\nDo you want to add another Book ? (y/n): ";
		addMore = clsInputValidate::ReadYesNo();
		return addMore;

	}
	

public:

	static void ShowAddBookScreen()
	{

		bool addMore = true;

		do {
			system("cls");
			_ShowScreenHeader("Add Book Screen");


			int id = _ReadBookID();

			string title = _ReadBookTitle();


			string author = _ReadBookAuthor();

			if (bookList.addBook(id, title, author))
			{
				cout << "\nBook added successfully.\n";
			}
			else
			{
				cout << "\nFailed to add book.\n";
			}

			addMore = _AddMoreOrNot();


		} while (addMore);
	}

};

