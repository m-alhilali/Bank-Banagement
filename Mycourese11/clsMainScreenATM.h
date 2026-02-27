#pragma once
#include <iostream>
#include <string>
#include <iomanip>
#include "clsInputValidate.h";
#include "clsScreenATM.h";
#include "GlobalClient.h";
#include "MyColor.h";
#include "clsShowQuickWithdrawScreen.h";
#include "clsShowNormalWithdraw.h";
#include "clsDepositeATM.h";

using namespace std;

class clsMainScreenATM :protected clsScreenATM
{
private:


	enum enMainMenueOption
	{
		eQuickWithdraw = 1, eNormalWithdraw = 2, eDeposite = 3, eExit = 4
	};

	static void _ShowMainMenueScreen()
	{
		system("cls");
		clsScreenATM::_DrawScreenHeader("\tATM Main Menuec Screen");
		cout << setw(35) << left << "" <<YELLOW <<"=================================================\n"<<RESET;
		cout << setw(35) << left << ""  <<"\t\t       Main Menue\n";
		cout << setw(35) << left << "" <<YELLOW <<"=================================================\n"<<RESET;
		cout << setw(35) << left << "" <<"   [1] - Quick Withdraw.\n";
		cout << setw(35) << left << "" <<"   [2] - Normal Withdraw.\n";
		cout << setw(35) << left << "" <<"   [3] - Deposite.\n";
		cout << setw(35) << left << "" <<"   [4] - Logout .\n";
		cout << setw(35) << left << "" <<YELLOW <<"=================================================\n"<<RESET;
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
		cout << setw(35) << "" << "Please Choice What Do you want to do [1-5] : ";
		Number = clsInputValidate<int>::ReadNumberBetween(1, 5, "Invalid Choice, try again from 1 to 5 : ");
		return Number;
	}

	static void _QuickWithdrawScreen()
	{
		clsShowQuickWithdrawScreen::ShowQuickWithdrawScreen();
	}

	static void _NormalWithdrawScreen()
	{
		clsShowNormalWithdraw::ShowNormalWithdraw();
	}

	static void _DepositeScreen()
	{
		clsDepositeATM::ShowDepositeScreen();
	}


	static void _Logout()
	{
		cout << "Logout";
		//CurrentATM = clsATM::Find("", "");
	}

	static void _PerFormMainMenue(enMainMenueOption MainMenueOption)
	{
		switch (MainMenueOption)
		{
		case enMainMenueOption::eQuickWithdraw:
		{
			system("cls");
			_QuickWithdrawScreen();
			_GoBackToMenue();
			break;
		}
		case enMainMenueOption::eNormalWithdraw:
		{
			system("cls");
			_NormalWithdrawScreen();
			_GoBackToMenue();
			break;
		}
		case enMainMenueOption::eDeposite:
		{
			system("cls");
			_DepositeScreen();
			_GoBackToMenue();
			break;
		}
		case enMainMenueOption::eExit:
		{
			system("cls");
			_Logout();
			_GoBackToMenue();
			break;
		}
		default:
		{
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




