#pragma once
#include <iostream>
#include <string>
#include "clsInputValidate.h"
#include "Global.h"

using namespace std;

class clsRemoveBookScreen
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
		cout << "\nEnter Book ID to remove: ";
		int id = clsInputValidate::ReadPositiveIntNumber();
		return id;
	}

	static bool _DeleteMoreOrNot()
	{
		bool deleteMore = true;
		cout << "\n\nDo you want to delete another Book ? (y/n): ";
		deleteMore = clsInputValidate::ReadYesNo();
		return deleteMore;
	}

public:
	static void ShowRemoveBookScreen()
	{

		bool deleteMore = true;


		do {
			system("cls");
			_ShowScreenHeader("Remove Book Screen");


			int id = _ReadBookID();

			Book* found = bookList.searchById(id);
			if (found == nullptr)
			{
				cout << "\nBook not found.\n";
				return;
			}

			if (!found->isAvailable())
			{
				cout << "\nCannot remove book: This book is currently borrowed.\n";
				return;
			}

			if (borrowQueue.hasPendingRequestForBook(id))
			{
				cout << "\nCannot remove book: There is a pending borrow request for this book.\n";
				return;
			}

			cout << "\n";
			found->displayBook();
			cout << "\nAre you sure you want to remove this book? (y/n): ";

			if (clsInputValidate::ReadYesNo())
			{
				bookList.removeBook(id);
				cout << "\nBook removed successfully.\n";
			}
			else
			{
				cout << "\nRemoval cancelled.\n";
			}

			deleteMore = _DeleteMoreOrNot();

		} while (deleteMore);
	}


};

