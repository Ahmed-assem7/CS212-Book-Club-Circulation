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

    static const int MAX_SIZE = 1000;

    ReturnedBookRecord S[MAX_SIZE];

    int topIndex;
    int count;

public:

    ReturnStack()
    {
        topIndex = -1;
        count = 0;

        loadFromFile();
    }

    
    bool push(int memberId, int bookId, const string& bookTitle, const string& date)
    {
        if (isFull())
        {
            cout << "Return Stack is Full!\n";
            return false;
        }

        ReturnedBookRecord rec;

        rec.memberId = memberId;
        rec.bookId = bookId;
        rec.bookTitle = bookTitle;
        rec.returnDate = date;

        topIndex++;

        S[topIndex] = rec;

        count++;

        saveToFile();

        return true;
    }

   
    bool pop(ReturnedBookRecord& outRecord)
    {
        if (isEmpty())
            return false;

        outRecord = S[topIndex];

        topIndex--;

        count--;

        saveToFile();

        return true;
    }

   
    bool peek(ReturnedBookRecord& outRecord) 
    {
        if (isEmpty())
            return false;

        outRecord = S[topIndex];

        return true;
    }

    bool isEmpty() 
    {
        return topIndex == -1;
    }

    
    bool isFull() 
    {
        return topIndex == MAX_SIZE - 1;
    }

  
    int size() 
    {
        return count;
    }

    
    void displayAll() 
    {
        if (isEmpty())
        {
            cout << "Return stack is empty (no books waiting to be reshelved).\n";
            return;
        }

        cout << "Return Stack (Top -> Bottom):\n";

        cout << "----------------------------------------------------------\n";

        int pos = 1;

        for (int i = topIndex; i >= 0; i--)
        {
            cout << "[" << pos++ << "] Book ID: " << S[i].bookId
                << " | Title: " << S[i].bookTitle
                << " | Returned by Member: " << S[i].memberId
                << " | Date: " << S[i].returnDate << "\n";
        }

        cout << "----------------------------------------------------------\n";
    }

    
    void clear()
    {
        topIndex = -1;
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
                if (isFull())
                    break;

                ReturnedBookRecord rec;

                rec.memberId = stoi(memberIdStr);
                rec.bookId = stoi(bookIdStr);

                rec.bookTitle = title.empty() ? "Unknown" : title;

                rec.returnDate = date.empty() ? "N/A" : date;

                topIndex++;

                S[topIndex] = rec;

                count++;
            }
            catch (...)
            {
                continue;
            }
        }

        file.close();
    }

    
    void saveToFile() 
    {
        ofstream file("Returns.txt");

        if (!file.is_open())
            return;

        // Save from Bottom to Top
        for (int i = 0; i <= topIndex; i++)
        {
            file << S[i].memberId << "|"
                << S[i].bookId << "|"
                << S[i].bookTitle << "|"
                << S[i].returnDate << "|\n";
        }

        file.close();
    }
};