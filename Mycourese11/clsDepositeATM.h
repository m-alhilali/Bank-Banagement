#pragma once
#include <iostream>
#include "clsATM.h";
#include "clsScreenATM.h";
#include "clsInputValidate.h";
#include "GlobalClient.h";
class clsDepositeATM:protected clsScreenATM
{



public:
	static void ShowDepositeScreen()
	{
		clsScreenATM::_DrawScreenHeader("\t ATM Deposite Screen ");

		cout << "\nPlease enter amount of deposite ?";
		int AmountDeposite = clsInputValidate<int>::ReadNumber();

		char Answer = 'n';
		cout << "\nAre you sure you want to perform this operator ? y/n ? ";
		cin >> Answer;

		if (toupper(Answer) == 'Y')
		{
			CurrentClient.Deposite(AmountDeposite);
			cout << "\nOperator done successfully.\n";
		}
		else
		{
			cout << "\nOperator was not canceled.\n";
		}
	}
};

