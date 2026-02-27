#pragma once
#include <iostream>
#include <iomanip>
#include "clsScreen.h";
#include "clsInputValidate.h";
#include "clsBankClient.h";
#include "Global.h";
#include "MyColor.h";

class clsTransferScreen :protected clsScreen
{

private:

	static double _ReadAmountDeposite(clsBankClient SourceClient)
	{
		cout << "\nEnter Transfer Amount ? ";
		double Amount = clsInputValidate<double>::ReadNumber();

		while (Amount > SourceClient.Balance || Amount <=0)
		{
			if(Amount < 0)
			{
				cout << "\nPlease Enter Positive Transfer Amount ? ";
			}
			else
			{
				cout << "\nAmount Exceeds the available Balance! , enter another Amount ? ";
			}
			Amount = clsInputValidate<double>::ReadNumber();
		}
		return Amount;
	}

	static void _PrintClientInfo(clsBankClient Client)
	{
		cout << "\n\tClient Card";
		cout << "\n____________________________________\n";
		cout << "\nFull Name       : " << Client.FullName();
		cout << "\nAccount Number  : " << Client.AccountNumber();
		cout << "\nBalance         : " << GREEN << "$ " << Client.Balance << RESET;
		cout << "\n____________________________________\n";
	}

	static string _ReadAccountNumber()
	{
		cout << "\nEnter Account Number to Transfer from ? ";
		string AccountNumberFrom = clsInputValidate<string>::ReadString();

		while (!clsBankClient::IsClientExist(AccountNumberFrom))
		{
			cout << "\nAccount Number does not found! Try again by another Account Number ? ";
			AccountNumberFrom = clsInputValidate<string>::ReadString();
		}
		return AccountNumberFrom;
	}

public:
	static void ShowTransferScreen()
	{
		clsScreen::_DrawScreenHeader("\tTransfer Screen");

		clsBankClient SourceClient = clsBankClient::Find(_ReadAccountNumber());
		_PrintClientInfo(SourceClient);

		clsBankClient DestinationClient = clsBankClient::Find(_ReadAccountNumber());
		_PrintClientInfo(DestinationClient);

		double Amount = _ReadAmountDeposite(SourceClient);

		char Answer = 'n';
		cout << "\nAre you sure do you want to perform this operation ? ( y / n ) ? ";
		cin >> Answer;

		if (toupper(Answer) == 'Y')
		{
			if (SourceClient.Transfer(Amount, DestinationClient,CurrentUser.UserName))
			{
				cout << "\nTransfer done successfully :-) \n";
			}
			else
			{
				cout << "\nTransfer Failed :-( \n";
			}


		}
		else
		{
			cout << "\nOperation was canceled :-( \n";
		}
		_PrintClientInfo(SourceClient);
		_PrintClientInfo(DestinationClient);





	}


	
};

