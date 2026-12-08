#pragma once
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
using namespace std;

struct BorrowRequest
{
	int requestId;
	int memberId;
	int bookId;
	string requestDate;
};

class BorrowQueue
{
private:
	struct Node
	{
		BorrowRequest data;
		Node* next;

		Node(BorrowRequest r) : data(r), next(nullptr) {}
	};

	Node* frontNode;
	Node* rearNode;
	int count;
	int nextRequestId;

	void appendNode(const BorrowRequest& req)
	{
		Node* newNode = new Node(req);
		if (rearNode == nullptr)
		{
			frontNode = rearNode = newNode;
		}
		else
		{
			rearNode->next = newNode;
			rearNode = newNode;
		}
		count++;
	}

public:
	BorrowQueue() : frontNode(nullptr), rearNode(nullptr), count(0), nextRequestId(1)
	{
		loadFromFile();
	}

	~BorrowQueue()
	{
		clear();
	}

	void enqueue(int memberId, int bookId, const string& date)
	{
		BorrowRequest req{ nextRequestId++, memberId, bookId, date };
		appendNode(req);
		saveToFile();
	}

	bool dequeue(BorrowRequest& outRequest)
	{
		if (isEmpty())
			return false;

		Node* temp = frontNode;
		outRequest = temp->data;
		frontNode = frontNode->next;

		if (frontNode == nullptr)
			rearNode = nullptr;

		delete temp;
		count--;
		saveToFile();
		return true;
	}

	bool front(BorrowRequest& outRequest) const
	{
		if (isEmpty())
			return false;

		outRequest = frontNode->data;
		return true;
	}

	bool hasPendingRequest(int memberId, int bookId) const
	{
		Node* curr = frontNode;
		while (curr != nullptr)
		{
			if (curr->data.memberId == memberId && curr->data.bookId == bookId)
				return true;
			curr = curr->next;
		}
		return false;
	}

	bool hasPendingRequestForMember(int memberId) const
	{
		Node* curr = frontNode;
		while (curr != nullptr)
		{
			if (curr->data.memberId == memberId)
				return true;
			curr = curr->next;
		}
		return false;
	}

	bool hasPendingRequestForBook(int bookId) const
	{
		Node* curr = frontNode;
		while (curr != nullptr)
		{
			if (curr->data.bookId == bookId)
				return true;
			curr = curr->next;
		}
		return false;
	}

	bool isEmpty() const { return frontNode == nullptr; }
	int size() const { return count; }

	void displayAll() const
	{
		if (isEmpty())
		{
			cout << "No pending borrowing requests.\n";
			return;
		}

		cout << "----------------------------------------------------------\n";
		Node* curr = frontNode;
		while (curr != nullptr)
		{
			cout << "Req #" << curr->data.requestId
				 << " | Member ID: " << curr->data.memberId
				 << " | Book ID: " << curr->data.bookId
				 << " | Date: " << curr->data.requestDate << "\n";
			curr = curr->next;
		}
		cout << "----------------------------------------------------------\n";
	}

	void clear()
	{
		while (frontNode != nullptr)
		{
			Node* temp = frontNode;
			frontNode = frontNode->next;
			delete temp;
		}
		rearNode = nullptr;
		count = 0;
	}

	void loadFromFile()
	{
		ifstream file("Requests.txt");
		if (!file.is_open())
			return;

		string line;
		while (getline(file, line))
		{
			if (line.empty())
				continue;

			stringstream ss(line);
			string reqIdStr, memberIdStr, bookIdStr, date;

			getline(ss, reqIdStr, '|');
			getline(ss, memberIdStr, '|');
			getline(ss, bookIdStr, '|');
			getline(ss, date, '|');

			if (reqIdStr.empty() || memberIdStr.empty() || bookIdStr.empty())
				continue;

			try
			{
				BorrowRequest req;
				req.requestId = stoi(reqIdStr);
				req.memberId = stoi(memberIdStr);
				req.bookId = stoi(bookIdStr);
				req.requestDate = date.empty() ? "N/A" : date;

				appendNode(req);
				if (req.requestId >= nextRequestId)
					nextRequestId = req.requestId + 1;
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
		ofstream file("Requests.txt");
		if (!file.is_open())
			return;

		Node* curr = frontNode;
		while (curr != nullptr)
		{
			file << curr->data.requestId << "|"
				 << curr->data.memberId << "|"
				 << curr->data.bookId << "|"
				 << curr->data.requestDate << "|\n";
			curr = curr->next;
		}

		file.close();
	}
};