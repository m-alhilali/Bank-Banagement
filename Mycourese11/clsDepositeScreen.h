#pragma once
#include <iostream>
#include "clsScreen.h";
#include "clsInputValidate.h";
#include "clsBankClient.h";
using namespace std;

class clsDepositeScreen:protected clsScreen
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
		cout << "\nBalance    : " << GREEN<<"$ "<<RESET<<Client.Balance;
		cout << "\n_____________________________\n";
	}
	static double _ReadAmountDeposite()
	{
		cout << "\nPlease enter deposite amount ? ";
		double Depos = clsInputValidate<double>::ReadNumber();
		while (Depos < 0)
		{
			cout << "\nPlease enter positive deposite amount ? ";
			Depos = clsInputValidate<double>::ReadNumber();
		}
		return Depos;
	}
	
public:
	static void ShowDepositeScreen()
	{
		clsScreen::_DrawScreenHeader("\tDeposite Screen");
		string AccountNumber = _ReadAccountNumbrt();

		while (!clsBankClient::IsClientExist(AccountNumber))
		{
			cout << "\nClient ["<<AccountNumber<<"] is not found, choose another Account Number : ";
			AccountNumber = _ReadAccountNumbrt();
		}

		clsBankClient Client = clsBankClient::Find(AccountNumber);
		_PrintClientInfo(Client);

		float Amount = _ReadAmountDeposite();

		char Answer = 'n';
		cout << "\nAre you sure do you want to perform this operation ? ( y / n ) ? ";
		cin >> Answer;

		if (toupper(Answer) == 'Y')
		{
			Client.Deposite(Amount);
			cout << "\nAmount deposite successfully.\n";
			cout << "\nNew Balance Is [" <<GREEN <<"$ " << Client.Balance <<RESET <<"] .\n";
		}
		else
		{
			cout << "\nOperation was canceled :-( \n";
		}
	}
};
