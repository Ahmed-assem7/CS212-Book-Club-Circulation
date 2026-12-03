#pragma once
#include <iostream>
#include "clsInputValidate.h"
#include "MemberList.h"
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

	static void _ShowRegisterNewMemberScreen(MemberList& members)
	{
		clsRegisterNewMemberScreen::ShowRegisterNewMemberScreen(members);
	}

	static void _ShowDeleteMemberScreen(MemberList& members)
	{
		clsDeleteMemberScreen::ShowDeleteMemberScreen(members);
	}

	static void _ShowSearchMemberScreen(MemberList& members)
	{
		clsSearchMemberScreen::ShowSearchMemberScreen(members);
	}

	static void _ShowUpdateMemberScreen(MemberList& members)
	{
		clsUpdateMemberScreen::ShowUpdateMemberScreen(members);
	}

	static void _ShowDisplayAllMembersScreen(MemberList& members)
	{
		clsDisplayAllMembersScreen::ShowDisplayAllMembersScreen(members);
	}

	static void _ShowTotalMembersScreen(MemberList& members)
	{
		clsTotalMembersScreen::ShowTotalMembersScreen(members);
	}

	static void _GoBackToMemberManagementMenue(MemberList& members)
	{
		cout << "\n\nPress any key to go back to Member Management Menu...";
		system("pause>0");
		ShowMemberManegementMenue(members);
	}

	static short _ReadMemberManagementMenueOption()
	{
		cout << "Choose what do you want to do? [1 to 7]? ";
		short Choice = clsInputValidate::ReadShortNumberBetween(1, 7);
		return Choice;
	}

	static void _PerformMemberManagementMenue(enMemeberManagementMenueOptions MemeberManagementMenueOption, MemberList& members)
	{
		switch (MemeberManagementMenueOption)
		{

		case enMemeberManagementMenueOptions::eRegisterNewMember:
		{
			system("cls");
			_ShowRegisterNewMemberScreen(members);
			_GoBackToMemberManagementMenue(members);
			break;
		}
		case enMemeberManagementMenueOptions::eDeleteMember:
		{
			system("cls");
			_ShowDeleteMemberScreen(members);
			_GoBackToMemberManagementMenue(members);
			break;
		}

		case enMemeberManagementMenueOptions::eSearchMember:
		{
			system("cls");
			_ShowSearchMemberScreen(members);
			_GoBackToMemberManagementMenue(members);
			break;
		}

		case enMemeberManagementMenueOptions::eUpdateMember:
		{
			system("cls");
			_ShowUpdateMemberScreen(members);
			_GoBackToMemberManagementMenue(members);
			break;
		}

		case enMemeberManagementMenueOptions::eDisplayAllMembers:
		{
			system("cls");
			_ShowDisplayAllMembersScreen(members);
			_GoBackToMemberManagementMenue(members);
			break;
		}

		case enMemeberManagementMenueOptions::eShowTotalMembers:
		{
			system("cls");
			_ShowTotalMembersScreen(members);
			_GoBackToMemberManagementMenue(members);
			break;
		}

		case enMemeberManagementMenueOptions::eMainMenue:
		{
			break;
		}

		}
	}

public:
	static void ShowMemberManegementMenue(MemberList& members)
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

		_PerformMemberManagementMenue((enMemeberManagementMenueOptions)_ReadMemberManagementMenueOption(), members);
	}
};