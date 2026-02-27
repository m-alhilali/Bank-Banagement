#pragma once
#include <iostream>
#include "clsBankClient.h";
#include "clsScreen.h";
#include "clsInputValidate.h";
#include "MyColor.h";
using namespace std;

class clsShowWithdrawScreen :protected clsScreen
{
private:
	static string _ReadAccountNumbrt()
	{
		cout << "\nEnter Account Number : ";
		string AccountNumber = clsInputValidate<string>::ReadString();
		return AccountNumber;
	}
	static void _PrintClientInfo(clsBankClient Client)
	{

		cout << "\n\t Client Card ";
		cout << "\n_____________________________";
		cout << "\nFirstName  : " << Client.FirstName;
		cout << "\nLastName   : " << Client.LastName;
		cout << "\nFull Name  : " << Client.FullName();
		cout << "\nEmail      : " << Client.Email;
		cout << "\nPhone      : " << Client.Phone;
		cout << "\nAcc.Number : " << Client.AccountNumber();
		cout << "\nPassword   : " << Client.PineCode;
		cout << "\nBalance    : " << GREEN << "$ " << Client.Balance << RESET;
		cout << "\n_____________________________\n";
	}
	static double _ReadAmountWithdraw()
	{
		cout << "\nPlease enter withdraw amount ? ";
		double Depos = clsInputValidate<double>::ReadNumber();
		while (Depos < 0)
		{
			cout << "\nPlease enter positive withdraw amount ? ";
			Depos = clsInputValidate<double>::ReadNumber();
		}
		return Depos;
	}

public:
	static void ShowWithdrawScreen()
	{
		clsScreen::_DrawScreenHeader("\tWithdraw Screen");
		string AccountNumber = _ReadAccountNumbrt();

		while (!clsBankClient::IsClientExist(AccountNumber))
		{
			cout << "\nClient [" << AccountNumber << "] dose not exist, choose another Account Number : ";
			AccountNumber = _ReadAccountNumbrt();
		}

		clsBankClient Client = clsBankClient::Find(AccountNumber);
		_PrintClientInfo(Client);

		double Amount = _ReadAmountWithdraw();

		char Answer = 'n';
		cout << "\nAre you sure do you want to perform this operation ? ( y / n ) ? ";
		cin >> Answer;

		if (toupper(Answer) == 'Y')
		{
			if(Client.Withdraw(Amount))
			{
				cout << "\nAmount withdraw successfully.\n";
				cout << "\nNew Balance Is [" <<GREEN << "$ " << Client.Balance << RESET << "] .\n";
			}
			else
			{
				cout << "\nCann't withdraw , Insuffecient Balance!\n";
				cout <<"\nAmount to withdraw is : " << Amount << "\n";
				cout <<"Your balance is : " << Client.Balance << "\n";
			}
		}
		else
		{
			cout << "\nOperation was canceled :-( \n";
		}
	}
};
