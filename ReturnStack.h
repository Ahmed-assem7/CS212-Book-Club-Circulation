#pragma once
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
using namespace std;

struct ReturnedBookRecord
{
	int memberId;
	int bookId;
	string bookTitle;
	string returnDate;
};

class ReturnStack
{
private:
	struct Node
	{
		ReturnedBookRecord data;
		Node* next;

		Node(ReturnedBookRecord r) : data(r), next(nullptr) {}
	};

	Node* topNode;
	int count;

	void pushNode(const ReturnedBookRecord& rec)
	{
		Node* newNode = new Node(rec);
		newNode->next = topNode;
		topNode = newNode;
		count++;
	}

	void saveBottomToTop(Node* node, ofstream& file) const
	{
		if (node == nullptr)
			return;

		saveBottomToTop(node->next, file);
		file << node->data.memberId << "|"
			 << node->data.bookId << "|"
			 << node->data.bookTitle << "|"
			 << node->data.returnDate << "|\n";
	}

public:
	ReturnStack() : topNode(nullptr), count(0)
	{
		loadFromFile();
	}

	~ReturnStack()
	{
		clear();
	}

	void push(int memberId, int bookId, const string& bookTitle, const string& date)
	{
		ReturnedBookRecord rec{ memberId, bookId, bookTitle, date };
		pushNode(rec);
		saveToFile();
	}

	bool pop(ReturnedBookRecord& outRecord)
	{
		if (isEmpty())
			return false;

		Node* temp = topNode;
		outRecord = temp->data;
		topNode = topNode->next;
		delete temp;
		count--;
		saveToFile();
		return true;
	}

	bool peek(ReturnedBookRecord& outRecord) const
	{
		if (isEmpty())
			return false;

		outRecord = topNode->data;
		return true;
	}

	bool isEmpty() const { return topNode == nullptr; }
	int size() const { return count; }

	void displayAll() const
	{
		if (isEmpty())
		{
			cout << "Return stack is empty (no books waiting to be reshelved).\n";
			return;
		}

		cout << "Return Stack (Top -> Bottom):\n";
		cout << "----------------------------------------------------------\n";
		Node* curr = topNode;
		int pos = 1;
		while (curr != nullptr)
		{
			cout << "[" << pos++ << "] Book ID: " << curr->data.bookId
				 << " | Title: " << curr->data.bookTitle
				 << " | Returned by Member: " << curr->data.memberId
				 << " | Date: " << curr->data.returnDate << "\n";
			curr = curr->next;
		}
		cout << "----------------------------------------------------------\n";
	}

	void clear()
	{
		while (topNode != nullptr)
		{
			Node* temp = topNode;
			topNode = topNode->next;
			delete temp;
		}
		count = 0;
	}

	void loadFromFile()
	{
		ifstream file("Returns.txt");
		if (!file.is_open())
			return;

		string line;
		while (getline(file, line))
		{
			if (line.empty())
				continue;

			stringstream ss(line);
			string memberIdStr, bookIdStr, title, date;

			getline(ss, memberIdStr, '|');
			getline(ss, bookIdStr, '|');
			getline(ss, title, '|');
			getline(ss, date, '|');

			if (memberIdStr.empty() || bookIdStr.empty())
				continue;

			try
			{
				ReturnedBookRecord rec;
				rec.memberId = stoi(memberIdStr);
				rec.bookId = stoi(bookIdStr);
				rec.bookTitle = title.empty() ? "Unknown" : title;
				rec.returnDate = date.empty() ? "N/A" : date;

				pushNode(rec);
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
		ofstream file("Returns.txt");
		if (!file.is_open())
			return;

		saveBottomToTop(topNode, file);
		file.close();
	}
};