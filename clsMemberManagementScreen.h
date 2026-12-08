#pragma once
#include <iostream>
#include "clsInputValidate.h"
#include "MemberList.h"
#include "BorrowQueue.h"
#include "TransactionHistory.h"
#include "clsRegisterNewMemberScreen.h"
#include "clsDeleteMemberScreen.h"
#include "clsSearchMemberScreen.h"
#include "clsUpdateMemberScreen.h"
#include "clsDisplayAllMembersScreen.h"
#include "clsTotalMembersScreen.h"

using namespace std;

class clsMemberManagementScreen
{
private:
	enum enMemeberManagementMenueOptions {
		eRegisterNewMember = 1, eDeleteMember = 2, eSearchMember = 3, eUpdateMember = 4,
		eDisplayAllMembers = 5, eShowTotalMembers = 6, eMainMenue = 7
	};

	static void _GoBackToMemberManagementMenue()
	{
		cout << "\n\nPress any key to go back to Member Management Menu...";
		system("pause>0");
	}

	static short _ReadMemberManagementMenueOption()
	{
		cout << "Choose what do you want to do? [1 to 7]? ";
		return clsInputValidate::ReadShortNumberBetween(1, 7);
	}

public:
	static void ShowMemberManegementMenue(MemberList& members, BorrowQueue& borrowQueue, TransactionHistory& history)
	{
		short choice = 0;

		do
		{
			system("cls");
			cout << "==========================================================\n";
			cout << "\t\tMember Management Menu\n";
			cout << "==========================================================\n";
			cout << "\t[1] Register New Member.\n";
			cout << "\t[2] Delete Member.\n";
			cout << "\t[3] Search Member.\n";
			cout << "\t[4] Update Member.\n";
			cout << "\t[5] Display All Members.\n";
			cout << "\t[6] Show Total Members.\n";
			cout << "\t[7] Main Menu.\n";
			cout << "==========================================================\n";

			choice = _ReadMemberManagementMenueOption();

			switch ((enMemeberManagementMenueOptions)choice)
			{
			case eRegisterNewMember:
				system("cls");
				clsRegisterNewMemberScreen::ShowRegisterNewMemberScreen(members);
				_GoBackToMemberManagementMenue();
				break;

			case eDeleteMember:
				system("cls");
				clsDeleteMemberScreen::ShowDeleteMemberScreen(members, borrowQueue, history);
				_GoBackToMemberManagementMenue();
				break;

			case eSearchMember:
				system("cls");
				clsSearchMemberScreen::ShowSearchMemberScreen(members);
				_GoBackToMemberManagementMenue();
				break;

			case eUpdateMember:
				system("cls");
				clsUpdateMemberScreen::ShowUpdateMemberScreen(members);
				_GoBackToMemberManagementMenue();
				break;

			case eDisplayAllMembers:
				system("cls");
				clsDisplayAllMembersScreen::ShowDisplayAllMembersScreen(members);
				_GoBackToMemberManagementMenue();
				break;

			case eShowTotalMembers:
				system("cls");
				clsTotalMembersScreen::ShowTotalMembersScreen(members);
				_GoBackToMemberManagementMenue();
				break;

			case eMainMenue:
				break;
			}
		} while (choice != eMainMenue);
	}
};