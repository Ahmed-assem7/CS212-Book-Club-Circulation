#pragma once
#include <iostream>
#include <string>
#include <limits>
#include <ctime>

using namespace std;

class clsInputValidate
{
public:

	static bool IsNumberBetween(int Number, int From, int To) {
		return (Number >= From && Number <= To);
	}

	static bool IsNumberBetween(short Number, short From, short To) {
		return (Number >= From && Number <= To);
	}

	static int ReadIntNumber(string ErrorMessage = "Invalid Number, Enter again: ")
	{
		int Number;
		while (!(cin >> Number) || cin.peek() != '\n') {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << ErrorMessage;
		}
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		return Number;
	}

	static int ReadPositiveIntNumber(string ErrorMessage = "ID must be greater than 0, Enter again: ")
	{
		int Number = ReadIntNumber();
		while (Number <= 0) {
			cout << ErrorMessage;
			Number = ReadIntNumber();
		}
		return Number;
	}

	static short ReadShortNumber(string ErrorMessage = "Invalid Number, Enter again: ")
	{
		short Number;
		while (!(cin >> Number) || cin.peek() != '\n') {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << ErrorMessage;
		}
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		return Number;
	}

	static int ReadIntNumberBetween(int From, int To, string ErrorMessage = "Number is not within range, Enter again: ") {
		int num = ReadIntNumber();

		while (!IsNumberBetween(num, From, To)) {
			cout << ErrorMessage;
			num = ReadIntNumber();
		}

		return num;
	}

	static short ReadShortNumberBetween(short From, short To, string ErrorMessage = "Number is not within range, Enter again: ") {
		short num = ReadShortNumber();

		while (!IsNumberBetween(num, From, To)) {
			cout << ErrorMessage;
			num = ReadShortNumber();
		}

		return num;
	}

	static string ReadString()
	{
		string S = "";
		getline(cin >> ws, S);
		while (S.find('|') != string::npos) {
			cout << "Text cannot contain '|'. Please enter again: ";
			getline(cin >> ws, S);
		}
		return S;
	}

	static bool ReadYesNo()
	{
		char answer;
		cin >> answer;
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		return (answer == 'y' || answer == 'Y');
	}

	static string GetCurrentDate()
	{
		time_t now = time(nullptr);
		tm localTime{};
#ifdef _MSC_VER
		localtime_s(&localTime, &now);
#else
		localTime = *localtime(&now);
#endif
		char buffer[16];
		strftime(buffer, sizeof(buffer), "%d/%m/%Y", &localTime);
		return string(buffer);
	}

};