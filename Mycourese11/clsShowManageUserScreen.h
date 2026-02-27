#pragma once
#include <iostream>
#include "clsPerson.h";
#include "clsBankClient.h";
#include "clsScreen.h";
#include "clsUtil.h";
#include "clsInputValidate.h";
#include "clsShowFindUserScreen.h";
#include "clsShowUserListScreen.h";
#include "clsAddNewUserScreen.h";
#include "clsShowDeleteUserScreen.h";
#include "clsShowUpdateUserScreen.h";
#include "MyColor.h";

class clsShowManageUserScreen:protected clsScreen
{
private:
	enum enManageUsersMenue
	{
		eShowListUser = 1, eAddNewUserList = 2, eDeleteUserList = 3, eUpdateUserList=4,eFindUserList=5,eMainMenue = 6
	};

	static short _ReadMainMenueOption()
	{
		cout << "\t\t\t\t   Choose what do you want to do from 1 to 6 ? ";
		short Number = clsInputValidate<int>::ReadNumberBetween(1, 6, "\n\t\t\t\t   Choose again from 1 to 6 ? ");
		return Number;
	}

	static void _ShowUsersList()
	{
		clsShowUserListScreen::ShowUsersList();
	}
	static void _ShowAddNewUserList()
	{
		clsAddNewUserScreen::AddNewUser();
	}
	static void _ShowDeleteUserList()
	{
		clsShowDeleteUserScreen::DeleteUser();
	}
	static void _ShowUpdateUserList()
	{
		clsShowUpdateUserScreen::UpdateUser();
	}
	static void _ShowFindUserList()
	{
	    clsShowFindUserScreen::ShowFindUserScreen();
	}
	static void _GoBackToManageUserMenue()
	{
	
		cout << "\nEnter any key tp go back manage menue ...";
		system("pause>0");
		ShowManageUsersMenue();
	}
	

	static void _PerFormManageMenue(enManageUsersMenue ManageMenueOption)
	{
		switch (ManageMenueOption)
		{
		case enManageUsersMenue::eShowListUser:
		{
			system("cls");
			_ShowUsersList();
			_GoBackToManageUserMenue();
			break;
		}
		case enManageUsersMenue::eAddNewUserList:
		{
			system("cls");
			_ShowAddNewUserList();
			_GoBackToManageUserMenue();
			break;
		}
		case enManageUsersMenue::eDeleteUserList:
		{
			system("cls");
			_ShowDeleteUserList();
			_GoBackToManageUserMenue();
			break;
		}
		case enManageUsersMenue::eUpdateUserList:
		{
			system("cls");
			_ShowUpdateUserList();
			_GoBackToManageUserMenue();
			break;
		}
		case enManageUsersMenue::eFindUserList:
		{
			system("cls");
			_ShowFindUserList();
			_GoBackToManageUserMenue();
			break;
		}
		case enManageUsersMenue::eMainMenue:
		{
			system("cls");
			break;
		}
		}
	}

public:
	static void ShowManageUsersMenue()
	{
		if (!clsScreen::CheckAccessRights(clsUser::enPermissionAccess::pManageUsers))
		{
			return;
		}
		system("cls");
		clsScreen::_DrawScreenHeader("\t Manage Users Screen");
		cout << setw(35) << left << "" <<YELLOW<< "================================================="<<RESET<<endl;
		cout << setw(35) << left << "" << "\t\tManage Users Screen\n";
		cout << setw(35) << left << "" << YELLOW << "=================================================" << RESET << endl;
		cout << setw(35) << left << "" << " [1] - List Users.\n";
		cout << setw(35) << left << "" << " [2] - Add New User.\n";
		cout << setw(35) << left << "" << " [3] - Delete User.\n";
		cout << setw(35) << left << "" << " [4] - Update User Info.\n";
		cout << setw(35) << left << "" << " [5] - Find User .\n";
		cout << setw(35) << left << "" << " [6] - Main Menue .\n";
		cout << setw(35) << left << "" << YELLOW << "=================================================" << RESET << endl;

		_PerFormManageMenue(enManageUsersMenue(_ReadMainMenueOption()));
	}
};
