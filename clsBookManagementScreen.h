#pragma once
#include <iostream>
#include <string>
#include "clsInputValidate.h"
#include "BookList.h"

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
		eDisplayAvailableBooks = 7,
		eMainMenu = 8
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
		int id = clsInputValidate::ReadIntNumber();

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
			cout << "\nFailed: A book with this ID already exists.\n";
		}
	}

	static void _ShowUpdateBookScreen(BookList& bookList)
	{
		_ShowScreenHeader("Update Book Screen");

		cout << "\nEnter Book ID to update: ";
		int id = clsInputValidate::ReadIntNumber();

		cout << "Enter New Title: ";
		string newTitle = clsInputValidate::ReadString();

		cout << "Enter New Author: ";
		string newAuthor = clsInputValidate::ReadString();

		if (bookList.updateBook(id, newTitle, newAuthor))
		{
			cout << "\nBook updated successfully.\n";
		}
		else
		{
			cout << "\nBook not found.\n";
		}
	}

	static void _ShowRemoveBookScreen(BookList& bookList)
	{
		_ShowScreenHeader("Remove Book Screen");

		cout << "\nEnter Book ID to remove: ";
		int id = clsInputValidate::ReadIntNumber();

		if (bookList.removeBook(id))
		{
			cout << "\nBook removed successfully.\n";
		}
		else
		{
			cout << "\nBook not found.\n";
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
		_ShowScreenHeader("Search Book by Title Screen");

		cout << "\nEnter Book Title: ";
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
		_ShowScreenHeader("Display All Books Screen");
		cout << "\n";
		bookList.displayAllBooks();
	}

	static void _ShowDisplayAvailableBooksScreen(BookList& bookList)
	{
		_ShowScreenHeader("Display Available Books Screen");
		cout << "\n";
		bookList.displayAvailableBooks();
	}

	static short _ReadBookManagementMenuOption()
	{
		cout << "Choose what do you want to do? [1 to 8]? ";
		return clsInputValidate::ReadShortNumberBetween(1, 8);
	}

public:
	static void ShowBookManegementMenue(BookList& bookList)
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
			cout << "\t[6] Display All Books.\n";
			cout << "\t[7] Display Available Books.\n";
			cout << "\t[8] Main Menu.\n";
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
				_ShowRemoveBookScreen(bookList);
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

			case eDisplayAvailableBooks:
				system("cls");
				_ShowDisplayAvailableBooksScreen(bookList);
				_GoBackToBookManagementMenu();
				break;

			case eMainMenu:
				break;
			}
		} while (choice != eMainMenu);
	}
};