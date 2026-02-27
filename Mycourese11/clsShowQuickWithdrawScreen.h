#pragma once
#include <iostream>
#include <iomanip>
#include "clsATM.h";
#include "clsScreenATM.h";
#include "clsInputValidate.h";
#include "GlobalClient.h";
#include "MyColor.h";
using namespace std;

class clsShowQuickWithdrawScreen: protected clsScreenATM
{
private:

	static void _GoBackToQuickWithdrawMenue()
	{
		cout << "\nPress any key to back Main Menue...";
		system("pause>0");
		ShowQuickWithdrawScreen();
	}

	static int _ReadItemFromMainQuickScreen()
	{
		int N;
		cout << "\nPlease enter Item Withdraw 1-9 ? ";
		N = clsInputValidate<int>::ReadNumberBetween(1, 9, "\nWrong Number try another Item Withdraw 1-9 ? ");
		return N;
	}

	static int _PerFormMainATM(int ChoiceQuickWithdraw)
	{
		switch (ChoiceQuickWithdraw)
		{
		case 1:
		{
			return 20;
		}
		case 2:
		{
			return 50;
		}
		case 3:
		{
			return 100;
		}
		case 4:
		{
			return 200;
		}
		case 5:
		{
			return 400;
		}
		case 6:
		{
			return 600;
		}
		case 7:
		{
			return 800;
		}
		case 8:
		{
			return 1000;
		}
		default:
		{
			return 0;
			break;
		}
		}
	}

	static void _QuickWithDraw(int AmountQuickWithdraw)
	{
		//0 = Exit
		if (AmountQuickWithdraw == 0)
		{
			return;
		}

		if(AmountQuickWithdraw > CurrentClient.Balance())
		{
			cout <<"\nThe amount exceeds your balance, make another choise.";
			return;
		}

		char Answer = 'n';
		cout << "\nAre you sure you want to perform this operator ? y/n ? ";
		cin >> Answer;
		if (toupper(Answer) == 'Y')
		{
			if (true)
			{
				CurrentClient.Withdraw(AmountQuickWithdraw);
				cout << "\nQuick withdraw done successfully.\n\n";
				cout << "Your New Balance is : " <<GREEN<< CurrentClient.Balance()<<RESET << endl;

			}
			else 
			{
				cout << "\nThe amount exceeds your balance, make another choise.";;
			}
		}

		_GoBackToQuickWithdrawMenue();
	}

public:
	static void ShowQuickWithdrawScreen()
	{
		system("cls");
		clsScreenATM::_DrawScreenHeader("\tQuick Withdraw Screen");
		cout << setw(35) << left << "" << YELLOW << "=============================================" << RESET << endl;;
		cout <<setw(35)<<left <<""<<"\t     Quick Withdraw Screen\n";
		cout << setw(35) << left << "" << YELLOW << "=============================================" << RESET << endl;;
		cout <<setw(35)<<left <<""<<"\t[1] - 20 \t[2] - 50\n";
		cout <<setw(35)<<left <<""<<"\t[3] - 100\t[4] - 200\n";
		cout <<setw(35)<<left <<""<<"\t[5] - 400\t[6] - 600\n";
		cout <<setw(35)<<left <<""<<"\t[7] - 800\t[8] - 1000\n";
		cout <<setw(35)<<left <<""<<"\t[9] - Exit\n";
		cout << setw(35) << left << "" << YELLOW << "=============================================" << RESET << endl;;
		cout <<setw(35)<<left <<""<<"Your Balance is : " << CurrentClient.Balance() << endl;
		_QuickWithDraw(_PerFormMainATM(_ReadItemFromMainQuickScreen()));
	}
};

