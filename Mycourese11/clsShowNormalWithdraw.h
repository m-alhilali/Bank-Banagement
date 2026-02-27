#pragma once
#include <iostream>
#include <iomanip>
#include "clsATM.h";
#include "clsScreenATM.h";
#include "clsInputValidate.h";
#include "GlobalClient.h";
#include "MyColor.h";
using namespace std;
class clsShowNormalWithdraw:protected clsScreenATM
{


public:
	static void ShowNormalWithdraw()
	{
		system("cls");
		clsScreenATM::_DrawScreenHeader("\tNormal Withdraw Screen");

		cout << "\nEnter amount of withdraw ? ";
		int Amount = clsInputValidate<int>::ReadNumber();
		
		if (Amount > CurrentClient.Balance())
		{
			cout << "\nSorry you can withdraw up tp " << GREEN << CurrentClient.Balance() << RESET << "  :-(\n";
			return;
		}

		char Answer = 'n';
		cout << "\nAre you sure you want to perform this operator ? y/n ? ";
		cin >> Answer;
		if (toupper(Answer) == 'Y')
		{
			if (true)
			{
				CurrentClient.Withdraw(Amount);
				cout << "\nwithdraw done successfully.\n\n";
				cout << "Your New Balance is : " <<GREEN<< CurrentClient.Balance()<<RESET << endl;

			}
			else
			{
				cout << "\nThe amount exceeds your balance, make another choise.";;
			}
		}


	}
};

