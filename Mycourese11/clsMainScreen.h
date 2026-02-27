#pragma once
#include <iostream>
#include <string>
#include <iomanip>
#include "clsInputValidate.h";
#include "clsShowClientListScreen.h";
#include "clsShowAddNewClientScreen.h";
#include "clsShowDeleteClientScreen.h";
#include "clsShowUpdateClientscreen.h";
#include "clsShowFindClientScreen.h";
#include "clsTransactionScreen.h";
#include "clsShowManageUserScreen.h";
#include "Global.h";
#include "clsUser.h";
#include "clsScreen.h";
#include "clsLoginRegisterScreen.h";
#include "clsShowCurrencyExchangeScreen.h";
#include "MyColor.h";

using namespace std;

class clsMainScreen:protected clsScreen
{
private:


	enum enMainMenueOption
	{
		eShowList = 1, eAddClient = 2, eDeleteClient = 3, eUpdateClient = 4,
		eFindClient = 5, eShowTransactionMenue = 6, eManageUser = 7,eLoginRegister =8,eCurrencyExchange=9,eExit = 10
	};

	static void _ShowLoginRegister()
	{
		clsLoginRegisterScreen::ShowLoginReisterLisetScreen();
	}

	static void _ShowCurrencyExchangeScreen()
	{
		clsShowCurrencyExchangeScreen::ShowCurrencyExcchangeScreen();
	}

	static void _ShowMainMenueScreen()
	{
		system("cls");
		clsScreen::_DrawScreenHeader("\t     Main Menue");
		cout << setw(35) << left << "" <<YELLOW <<"================================================="<<RESET<<"\n";
		cout << setw(35) << left << "" << "\t\t\tMain Menue\n";
		cout << setw(35) << left << "" << YELLOW<<"================================================="<<RESET<<"\n";
		cout << setw(35) << left << "" << CurrentUser.ColorPermission(clsUser::enPermissionAccess::ClientList) <<"[1] "<<RESET<<"- Show Client List.\n";
		cout << setw(35) << left << "" << CurrentUser.ColorPermission(clsUser::enPermissionAccess::pAddClient) <<"[2] "<< RESET <<"- Add New Client.\n";
		cout << setw(35) << left << "" << CurrentUser.ColorPermission(clsUser::enPermissionAccess::pDeleteClient) <<"[3] "<< RESET <<"- Delete Client.\n";
		cout << setw(35) << left << "" << CurrentUser.ColorPermission(clsUser::enPermissionAccess::pUpdateClient) <<"[4] "<< RESET <<"- Update Client Info.\n";
		cout << setw(35) << left << "" << CurrentUser.ColorPermission(clsUser::enPermissionAccess::pFindClient) <<"[5] "<< RESET <<"- Find Client .\n";
		cout << setw(35) << left << "" << CurrentUser.ColorPermission(clsUser::enPermissionAccess::pTransactions) <<"[6] "<< RESET <<"- Transaction .\n";
		cout << setw(35) << left << "" << CurrentUser.ColorPermission(clsUser::enPermissionAccess::pManageUsers) <<"[7] "<< RESET <<"- Manage User .\n";
		cout << setw(35) << left << "" << CurrentUser.ColorPermission(clsUser::enPermissionAccess::eLoginRegister) <<"[8] "<< RESET <<"- Login Register .\n";
		cout << setw(35) << left << "" << CurrentUser.ColorPermission(clsUser::enPermissionAccess::eCurrencyExchange) <<"[9] "<< RESET <<"- Currency Exchange .\n";
		cout << setw(35) << left << "" <<GREEN<<"[10] "<< RESET <<"- Logout .\n";
		cout << setw(35) << left << "" << YELLOW << "=================================================" << RESET << "\n";
		_PerFormMainMenue(enMainMenueOption(_ReadMainMenueOption()));
	}

	static void _GoBackToMenue()
	{
		cout << "\nPress any key to back Main Menue...";
		system("pause>0");
		_ShowMainMenueScreen();
	}

	static short _ReadMainMenueOption()
	{
		int Number = 0;
		cout << setw(35) << "" << "Please Choice What Do you want to do [1-10] : ";
		Number = clsInputValidate<int>::ReadNumberBetween(1, 10, "Invalid Choice, try again from 1 to 10 : ");
		return Number;
	}

	static void _ShowClientsList()
	{
		clsClientListScreen::ShowClientsList();
	}

	static void _AddNewClient()
	{
		clsShowAddNewClientScreen::AddNewClient();
	}

	static void _DeleteClient()
	{
		clsShowDeleteClientScreen::DeleteClient();
	}

	static void _UpdateClient()
	{
		clsShowUpdateClientScreen::UpdateClient();
	}

	static void _FindClient()
	{
		
		clsShowFindClientScreen::ShowFindClientScreen();
	}

	static void _ShowTransactionMenue()
	{	
		clsTransactionScreen::ShowTransactionMenue();
	}

	static void _ManageUser()
	{
		
			clsShowManageUserScreen::ShowManageUsersMenue();
	}

	static void _Logout()
	{
		CurrentUser = clsUser::Find("", "");
	}

	static void _PerFormMainMenue(enMainMenueOption MainMenueOption)
	{
		switch (MainMenueOption)
		{
		case enMainMenueOption::eShowList:
		{
			system("cls");
			_ShowClientsList();
			_GoBackToMenue();
			break;
		}
		case enMainMenueOption::eAddClient:
		{
			system("cls");
			_AddNewClient();
			_GoBackToMenue();
			break;
		}
		case enMainMenueOption::eDeleteClient:
		{
			system("cls");
			_DeleteClient();
			_GoBackToMenue();
			break;
		}
		case enMainMenueOption::eUpdateClient:
		{
			system("cls");
			_UpdateClient();
			_GoBackToMenue();
			break;
		}
		case enMainMenueOption::eFindClient:
		{
			system("cls");
			_FindClient();
			_GoBackToMenue();
			break;
		}
		case enMainMenueOption::eShowTransactionMenue:
		{
			system("cls");
			_ShowTransactionMenue();
			_GoBackToMenue();
			break;
		}
		case enMainMenueOption::eManageUser:
		{
			system("cls");
			_ManageUser();
			_GoBackToMenue();
			break;
		}
		case enMainMenueOption::eLoginRegister:
		{
			system("cls");
			_ShowLoginRegister();
			_GoBackToMenue();
			break;
		}
		case enMainMenueOption::eCurrencyExchange:
		{
			system("cls");
			_ShowCurrencyExchangeScreen();
			_GoBackToMenue();
			break;
		}
		case enMainMenueOption::eExit:
		{
			system("cls");
			_Logout();
			break;
		}
		}
	}

public:
	static void ShowMainMenue()
	{
		_ShowMainMenueScreen();
	}
};



