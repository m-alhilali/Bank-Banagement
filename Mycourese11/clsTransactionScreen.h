#pragma once
#include <iostream>
#include <iomanip>
#include "clsScreen.h";
#include "clsTransferScreen.h";
#include "clsInputValidate.h";
#include "clsDepositeScreen.h";
#include "clsShowWithdrawScreen.h";
#include "clsTotalBalanceScreen.h";
#include "clsTransferLogScreen.h";
#include "MyColor.h";
using namespace std;

class clsTransactionScreen:protected clsScreen
{
private:
	enum enTransactionsMenueOptions
	{
		eDeposite=1, eWithDraw=2, eTotalBalances=3,eTransfer=4,eTransferLog=5, eMainMenue=6
	};

	static int _ReadTransactionMenue()
	{
		cout << setw(35) << "" << "Choose What Do you want to do [1-6] : ";
		int Choice = clsInputValidate<int>::ReadNumberBetween(1, 6, "\nInvalid number,choose another on from 1 to 6 : ");
		return Choice;
	}

	static void _GoBackToTransactionMenue()
	{
		cout << "\nPress any key to back Transaction Menue...";
		system("pause>0");
		ShowTransactionMenue();
	}

	
	static void _ShowTotalBalanceList()
	{
		clsTotalBalanceScreen::ShowTotalBalance();
	}
	static void _ShowWithdrawList()
	{
		clsShowWithdrawScreen::ShowWithdrawScreen();
	}
	static void _ShowTransferScreen()
	{
		clsTransferScreen::ShowTransferScreen();
	}

	static void _ShowTransferLogScreen()
	{

		clsTransferLogScreen::ShowTransferLogScreen();

	}

	static void _ShowDepositeList()
	{
		clsDepositeScreen::ShowDepositeScreen();

	}

	static void _PerFromTransactionsMenueOption(enTransactionsMenueOptions TransactionMenueOption)
	{
		switch (TransactionMenueOption)
		{
		case enTransactionsMenueOptions::eDeposite:
		{
			system("cls");
			_ShowDepositeList();
			_GoBackToTransactionMenue();
			break;
		}
		case enTransactionsMenueOptions::eWithDraw:
		{
			system("cls");
			_ShowWithdrawList();
			_GoBackToTransactionMenue();
			break;
		}
		case enTransactionsMenueOptions::eTotalBalances:
		{
			system("cls");
			_ShowTotalBalanceList();
			_GoBackToTransactionMenue();
			break;
		}
		case enTransactionsMenueOptions::eTransfer:
		{
			system("cls");
			_ShowTransferScreen();
			_GoBackToTransactionMenue();
			break;
		}
		case enTransactionsMenueOptions::eTransferLog:
		{
			system("cls");
			_ShowTransferLogScreen();
			_GoBackToTransactionMenue();
			break;
		}
		case enTransactionsMenueOptions::eMainMenue:
		{
			system("cls");
			break;
		}
		}
	}

public:
	static void ShowTransactionMenue()
	{
		if (!clsScreen::CheckAccessRights(clsUser::enPermissionAccess::pTransactions))
		{
			return;
		}
		system("cls");
		clsScreen::_DrawScreenHeader("\tTransactions Screen");
		cout << setw(34) << left << "" << YELLOW << "=================================================" << RESET << "\n";
		cout << setw(35) << left << "" << "\t     Transactions Menue Screen\n";
		cout << setw(34) << left << "" << YELLOW << "=================================================" << RESET << "\n";
		cout << setw(35) << left << "" << "   [1] Deposite.\n";
		cout << setw(35) << left << "" << "   [2] WithDraw.\n";
		cout << setw(35) << left << "" << "   [3] Total Balances.\n";
		cout << setw(35) << left << "" << "   [4] Transfer.\n";
		cout << setw(35) << left << "" << "   [5] Transfer Log.\n";
		cout << setw(35) << left << "" << "   [6] Main Menue.\n";
		cout << setw(34) << left << "" << YELLOW << "=================================================" << RESET << "\n";
		_PerFromTransactionsMenueOption(enTransactionsMenueOptions(_ReadTransactionMenue()));
	}

};
