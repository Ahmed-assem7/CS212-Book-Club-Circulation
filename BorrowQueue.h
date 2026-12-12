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

    static const int MAX_SIZE = 1000;

    BorrowRequest Q[MAX_SIZE];

    int frontIndex;
    int rearIndex;
    int count;

    int nextRequestId;

public:

    BorrowQueue()
    {
        frontIndex = 0;
        rearIndex = -1;
        count = 0;
        nextRequestId = 1;

        loadFromFile();
    }

    
    bool enqueue(int memberId, int bookId, const string& date)
    {
        if (isFull())
        {
            cout << "Borrowing Queue is Full!\n";
            return false;
        }

        rearIndex = (rearIndex + 1) % MAX_SIZE;

        Q[rearIndex].requestId = nextRequestId++;
        Q[rearIndex].memberId = memberId;
        Q[rearIndex].bookId = bookId;
        Q[rearIndex].requestDate = date;

        count++;

        saveToFile();

        return true;
    }

   
    bool dequeue(BorrowRequest& outRequest)
    {
        if (isEmpty())
            return false;

        outRequest = Q[frontIndex];

        frontIndex = (frontIndex + 1) % MAX_SIZE;

        count--;

        if (count == 0)
        {
            frontIndex = 0;
            rearIndex = -1;
        }

        saveToFile();

        return true;
    }

   
    bool front(BorrowRequest& outRequest) 
    {
        if (isEmpty())
            return false;

        outRequest = Q[frontIndex];

        return true;
    }

    
    bool hasPendingRequest(int memberId, int bookId) 
    {
        for (int i = 0; i < count; i++)
        {
            int index = (frontIndex + i) % MAX_SIZE;

            if (Q[index].memberId == memberId &&
                Q[index].bookId == bookId)
            {
                return true;
            }
        }

        return false;
    }

    
    bool hasPendingRequestForMember(int memberId) 
    {
        for (int i = 0; i < count; i++)
        {
            int index = (frontIndex + i) % MAX_SIZE;

            if (Q[index].memberId == memberId)
                return true;
        }

        return false;
    }

    
    bool hasPendingRequestForBook(int bookId) 
    {
        for (int i = 0; i < count; i++)
        {
            int index = (frontIndex + i) % MAX_SIZE;

            if (Q[index].bookId == bookId)
                return true;
        }

        return false;
    }

    
    bool isEmpty() 
    {
        return count == 0;
    }

    
    bool isFull() 
    {
        return count == MAX_SIZE;
    }

    int size() 
    {
        return count;
    }

    
    void displayAll() 
    {
        if (isEmpty())
        {
            cout << "No pending borrowing requests.\n";
            return;
        }

        cout << "----------------------------------------------------------\n";

        for (int i = 0; i < count; i++)
        {
            int index = (frontIndex + i) % MAX_SIZE;

            cout << "Req #" << Q[index].requestId
                << " | Member ID: " << Q[index].memberId
                << " | Book ID: " << Q[index].bookId
                << " | Date: " << Q[index].requestDate << "\n";
        }

        cout << "----------------------------------------------------------\n";
    }

    
    void clear()
    {
        frontIndex = 0;
        rearIndex = -1;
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

            if (reqIdStr.empty() ||
                memberIdStr.empty() ||
                bookIdStr.empty())
            {
                continue;
            }

            try
            {
                if (isFull())
                    break;

                BorrowRequest req;

                req.requestId = stoi(reqIdStr);
                req.memberId = stoi(memberIdStr);
                req.bookId = stoi(bookIdStr);
                req.requestDate = date.empty() ? "N/A" : date;

                rearIndex = (rearIndex + 1) % MAX_SIZE;

                Q[rearIndex] = req;

                count++;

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

        for (int i = 0; i < count; i++)
        {
            int index = (frontIndex + i) % MAX_SIZE;

            file << Q[index].requestId << "|"
                << Q[index].memberId << "|"
                << Q[index].bookId << "|"
                << Q[index].requestDate << "|\n";
        }

        file.close();
    }
};