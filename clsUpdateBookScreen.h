#pragma once
#include <iostream>
#include <string>
#include "clsInputValidate.h"
#include "Global.h"

using namespace std; 


class clsUpdateBookScreen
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
		cout << "\nEnter Book ID to update: ";
		int id = clsInputValidate::ReadPositiveIntNumber();
		return id;
	}
	static string _ReadBookTitle()
	{
		cout << "\nEnter New Title: ";
		string title = clsInputValidate::ReadString();
		return title;
	}

	static string _ReadBookAuthor()
	{
		cout << "Enter New Author: ";
		string author = clsInputValidate::ReadString();
		return author;
	}

	static bool _UpdateMoreOrNot()
	{
		bool updateMore = true;
		cout << "\n\nDo you want to update another Book ? (y/n): ";
		updateMore = clsInputValidate::ReadYesNo();
		return updateMore;
	}

public:

	static void ShowUpdateBookScreen()
	{

		bool updateMore = true;

		do {
			system("cls");
			_ShowScreenHeader("Update Book Screen");

			int id = _ReadBookID();

			Book* found = bookList.searchById(id);
			if (found == nullptr)
			{
				cout << "\nBook not found.\n";
				return;
			}

			cout << "\nCurrent: ";
			found->displayBook();


			string newTitle = _ReadBookTitle();

			string newAuthor = _ReadBookAuthor();

			cout << "\nAre you sure you want to update this book? (y/n): ";
			if (clsInputValidate::ReadYesNo())
			{
				bookList.updateBook(id, newTitle, newAuthor);
				cout << "\nBook updated successfully.\n";
			}
			else
			{
				cout << "\nUpdate cancelled.\n";
			}

			
			updateMore = _UpdateMoreOrNot();

		} while (updateMore);

	}
};

