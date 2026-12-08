#pragma once
#include <iostream>
#include <string>
#include "clsInputValidate.h"
#include "BookList.h"
#include "BorrowQueue.h"

using namespace std;

class clsBookManagementScreen
{
private:
	enum enBookManagementMenuOptions {
		eAddBook = 1,
		eUpdateBook = 2,
		eRemoveBook = 3,
		eSearchById = 4,
		eSearchByTitle = 5,
		eDisplayAllBooks = 6,
		eDisplaySortedByTitle = 7,
		eDisplayAvailableBooks = 8,
		eDisplayPreOrder = 9,
		eMainMenu = 10
	};

	static void _ShowScreenHeader(const string& title)
	{
		cout << "==========================================================\n";
		cout << "\t\t" << title << "\n";
		cout << "==========================================================\n";
	}

	static void _GoBackToBookManagementMenu()
	{
		cout << "\n\nPress any key to go back to Book Management Menu...";
		system("pause>0");
	}

	static void _ShowAddBookScreen(BookList& bookList)
	{
		_ShowScreenHeader("Add Book Screen");

		cout << "\nEnter Book ID: ";
		int id = clsInputValidate::ReadPositiveIntNumber();

		while (bookList.searchById(id) != nullptr)
		{
			cout << "This Book ID already exists. Enter another ID: ";
			id = clsInputValidate::ReadPositiveIntNumber();
		}

		cout << "Enter Book Title: ";
		string title = clsInputValidate::ReadString();

		cout << "Enter Book Author: ";
		string author = clsInputValidate::ReadString();

		if (bookList.addBook(id, title, author))
		{
			cout << "\nBook added successfully.\n";
		}
		else
		{
			cout << "\nFailed to add book.\n";
		}
	}

	static void _ShowUpdateBookScreen(BookList& bookList)
	{
		_ShowScreenHeader("Update Book Screen");

		cout << "\nEnter Book ID to update: ";
		int id = clsInputValidate::ReadIntNumber();

		Book* found = bookList.searchById(id);
		if (found == nullptr)
		{
			cout << "\nBook not found.\n";
			return;
		}

		cout << "\nCurrent: ";
		found->displayBook();

		cout << "\nEnter New Title: ";
		string newTitle = clsInputValidate::ReadString();

		cout << "Enter New Author: ";
		string newAuthor = clsInputValidate::ReadString();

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
	}

	static void _ShowRemoveBookScreen(BookList& bookList, BorrowQueue& borrowQueue)
	{
		_ShowScreenHeader("Remove Book Screen");

		cout << "\nEnter Book ID to remove: ";
		int id = clsInputValidate::ReadIntNumber();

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
	}

	static void _ShowSearchByIdScreen(BookList& bookList)
	{
		_ShowScreenHeader("Search Book by ID Screen");

		cout << "\nEnter Book ID: ";
		int id = clsInputValidate::ReadIntNumber();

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
	}

	static void _ShowSearchByTitleScreen(BookList& bookList)
	{
		_ShowScreenHeader("Search Book by Title");

		cout << "\nEnter Exact Book Title: ";
		string title = clsInputValidate::ReadString();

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
	}

	static void _ShowDisplayAllBooksScreen(BookList& bookList)
	{
		_ShowScreenHeader("All Books (Sorted by ID)");
		cout << "\n";
		bookList.displayAllBooks();
	}

	static void _ShowDisplaySortedByTitleScreen(BookList& bookList)
	{
		_ShowScreenHeader("All Books (Sorted by Title)");
		cout << "\n";
		bookList.displayBooksSortedByTitle();
	}

	static void _ShowDisplayAvailableBooksScreen(BookList& bookList)
	{
		_ShowScreenHeader("Available Books");
		cout << "\n";
		bookList.displayAvailableBooks();
	}

	static void _ShowDisplayPreOrderScreen(BookList& bookList)
	{
		_ShowScreenHeader("Books (Pre-Order Traversal)");
		cout << "\n";
		bookList.displayPreOrder();
	}

	static short _ReadBookManagementMenuOption()
	{
		cout << "Choose what do you want to do? [1 to 10]? ";
		return clsInputValidate::ReadShortNumberBetween(1, 10);
	}

public:
	static void ShowBookManegementMenue(BookList& bookList, BorrowQueue& borrowQueue)
	{
		short choice = 0;

		do
		{
			system("cls");
			cout << "==========================================================\n";
			cout << "\t\tBook Management Menu\n";
			cout << "==========================================================\n";
			cout << "\t[1] Add Book.\n";
			cout << "\t[2] Update Book.\n";
			cout << "\t[3] Remove Book.\n";
			cout << "\t[4] Search Book by ID.\n";
			cout << "\t[5] Search Book by Title.\n";
			cout << "\t[6] Display All Books (By ID).\n";
			cout << "\t[7] Display All Books (By Title).\n";
			cout << "\t[8] Display Available Books.\n";
			cout << "\t[9] Display Books (Pre-Order).\n";
			cout << "\t[10] Main Menu.\n";
			cout << "==========================================================\n";

			choice = _ReadBookManagementMenuOption();

			switch ((enBookManagementMenuOptions)choice)
			{
			case eAddBook:
				system("cls");
				_ShowAddBookScreen(bookList);
				_GoBackToBookManagementMenu();
				break;

			case eUpdateBook:
				system("cls");
				_ShowUpdateBookScreen(bookList);
				_GoBackToBookManagementMenu();
				break;

			case eRemoveBook:
				system("cls");
				_ShowRemoveBookScreen(bookList, borrowQueue);
				_GoBackToBookManagementMenu();
				break;

			case eSearchById:
				system("cls");
				_ShowSearchByIdScreen(bookList);
				_GoBackToBookManagementMenu();
				break;

			case eSearchByTitle:
				system("cls");
				_ShowSearchByTitleScreen(bookList);
				_GoBackToBookManagementMenu();
				break;

			case eDisplayAllBooks:
				system("cls");
				_ShowDisplayAllBooksScreen(bookList);
				_GoBackToBookManagementMenu();
				break;

			case eDisplaySortedByTitle:
				system("cls");
				_ShowDisplaySortedByTitleScreen(bookList);
				_GoBackToBookManagementMenu();
				break;

			case eDisplayAvailableBooks:
				system("cls");
				_ShowDisplayAvailableBooksScreen(bookList);
				_GoBackToBookManagementMenu();
				break;

			case eDisplayPreOrder:
				system("cls");
				_ShowDisplayPreOrderScreen(bookList);
				_GoBackToBookManagementMenu();
				break;

			case eMainMenu:
				break;
			}
		} while (choice != eMainMenu);
	}
};