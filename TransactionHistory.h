#pragma once
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
using namespace std;

struct Transaction
{
	int transactionId;
	int memberId;
	int bookId;
	string type; // "BORROW" or "RETURN"
	string date;
};

class TransactionHistory
{
private:
	struct Node
	{
		Transaction data;
		Node* next;

		Node(Transaction t) : data(t), next(nullptr) {}
	};

	Node* head;
	Node* tail;
	int count;
	int nextTransactionId;

	void appendNode(const Transaction& t)
	{
		Node* newNode = new Node(t);
		if (head == nullptr)
		{
			head = tail = newNode;
		}
		else
		{
			tail->next = newNode;
			tail = newNode;
		}
		count++;
	}

	void printTransaction(const Transaction& t) const
	{
		cout << "TX #" << t.transactionId
			 << " | [" << t.type << "]"
			 << " | Member ID: " << t.memberId
			 << " | Book ID: " << t.bookId
			 << " | Date: " << t.date << "\n";
	}

public:
	TransactionHistory() : head(nullptr), tail(nullptr), count(0), nextTransactionId(1)
	{
		loadFromFile();
	}

	~TransactionHistory()
	{
		clear();
	}

	void addTransaction(int memberId, int bookId, const string& type, const string& date)
	{
		Transaction t{ nextTransactionId++, memberId, bookId, type, date };
		appendNode(t);
		saveToFile();
	}

	void displayAll() const
	{
		if (head == nullptr)
		{
			cout << "No transactions recorded yet.\n";
			return;
		}

		cout << "----------------------------------------------------------\n";
		Node* curr = head;
		while (curr != nullptr)
		{
			printTransaction(curr->data);
			curr = curr->next;
		}
		cout << "----------------------------------------------------------\n";
	}

	void displayByMember(int memberId) const
	{
		bool found = false;
		Node* curr = head;

		while (curr != nullptr)
		{
			if (curr->data.memberId == memberId)
			{
				if (!found)
					cout << "----------------------------------------------------------\n";
				printTransaction(curr->data);
				found = true;
			}
			curr = curr->next;
		}

		if (found)
			cout << "----------------------------------------------------------\n";
		else
			cout << "No transactions found for Member ID " << memberId << ".\n";
	}

	void displayByBook(int bookId) const
	{
		bool found = false;
		Node* curr = head;

		while (curr != nullptr)
		{
			if (curr->data.bookId == bookId)
			{
				if (!found)
					cout << "----------------------------------------------------------\n";
				printTransaction(curr->data);
				found = true;
			}
			curr = curr->next;
		}

		if (found)
			cout << "----------------------------------------------------------\n";
		else
			cout << "No transactions found for Book ID " << bookId << ".\n";
	}

	int getCurrentBorrowerId(int bookId) const
	{
		int borrowerId = -1;
		Node* curr = head;

		while (curr != nullptr)
		{
			if (curr->data.bookId == bookId)
			{
				if (curr->data.type == "BORROW")
					borrowerId = curr->data.memberId;
				else if (curr->data.type == "RETURN")
					borrowerId = -1;
			}
			curr = curr->next;
		}
		return borrowerId;
	}

	bool hasActiveBorrow(int memberId) const
	{
		Node* curr = head;
		while (curr != nullptr)
		{
			if (curr->data.memberId == memberId && curr->data.type == "BORROW")
			{
				if (getCurrentBorrowerId(curr->data.bookId) == memberId)
					return true;
			}
			curr = curr->next;
		}
		return false;
	}

	int countByType(const string& type) const
	{
		int total = 0;
		Node* curr = head;
		while (curr != nullptr)
		{
			if (curr->data.type == type)
				total++;
			curr = curr->next;
		}
		return total;
	}

	int getMostBorrowedBookId(int& outBorrowCount) const
	{
		outBorrowCount = 0;
		int bestBookId = -1;

		for (Node* outer = head; outer != nullptr; outer = outer->next)
		{
			if (outer->data.type != "BORROW")
				continue;

			int currentCount = 0;
			for (Node* inner = head; inner != nullptr; inner = inner->next)
			{
				if (inner->data.type == "BORROW" && inner->data.bookId == outer->data.bookId)
					currentCount++;
			}

			if (currentCount > outBorrowCount)
			{
				outBorrowCount = currentCount;
				bestBookId = outer->data.bookId;
			}
		}

		return bestBookId;
	}

	int getMostActiveMemberId(int& outTxCount) const
	{
		outTxCount = 0;
		int bestMemberId = -1;

		for (Node* outer = head; outer != nullptr; outer = outer->next)
		{
			int currentCount = 0;
			for (Node* inner = head; inner != nullptr; inner = inner->next)
			{
				if (inner->data.memberId == outer->data.memberId)
					currentCount++;
			}

			if (currentCount > outTxCount)
			{
				outTxCount = currentCount;
				bestMemberId = outer->data.memberId;
			}
		}

		return bestMemberId;
	}

	bool isEmpty() const { return head == nullptr; }
	int size() const { return count; }

	void clear()
	{
		while (head != nullptr)
		{
			Node* temp = head;
			head = head->next;
			delete temp;
		}
		tail = nullptr;
		count = 0;
	}

	void loadFromFile()
	{
		ifstream file("Transactions.txt");
		if (!file.is_open())
			return;

		string line;
		while (getline(file, line))
		{
			if (line.empty())
				continue;

			stringstream ss(line);
			string txIdStr, memberIdStr, bookIdStr, type, date;

			getline(ss, txIdStr, '|');
			getline(ss, memberIdStr, '|');
			getline(ss, bookIdStr, '|');
			getline(ss, type, '|');
			getline(ss, date, '|');

			if (txIdStr.empty() || memberIdStr.empty() || bookIdStr.empty())
				continue;

			try
			{
				Transaction t;
				t.transactionId = stoi(txIdStr);
				t.memberId = stoi(memberIdStr);
				t.bookId = stoi(bookIdStr);
				t.type = type.empty() ? "BORROW" : type;
				t.date = date.empty() ? "N/A" : date;

				appendNode(t);
				if (t.transactionId >= nextTransactionId)
					nextTransactionId = t.transactionId + 1;
			}
			catch (...)
			{
				continue;
			}
		}

		file.close();
	}

	void saveToFile() const
	{
		ofstream file("Transactions.txt");
		if (!file.is_open())
			return;

		Node* curr = head;
		while (curr != nullptr)
		{
			file << curr->data.transactionId << "|"
				 << curr->data.memberId << "|"
				 << curr->data.bookId << "|"
				 << curr->data.type << "|"
				 << curr->data.date << "|\n";
			curr = curr->next;
		}

		file.close();
	}
};