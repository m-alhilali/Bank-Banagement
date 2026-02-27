#pragma once
#include <iostream>
#include "clsScreen.h";
#include "clsPerson.h";
#include "clsBankClient.h";
#include "clsInputValidate.h";
#include "MyColor.h";

class clsShowFindClientScreen :protected clsScreen
{

private:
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
		cout << "\nBalance    : " << GREEN<<"$ " << Client.Balance<<RESET;
		cout << "\n_____________________________\n";
	}
	static string _ReadAccountNumber()
	{
		cout << "\nPlease enter account Number : ";
		string AccountNumber = clsInputValidate<string>::ReadString();
		while (!clsBankClient::IsClientExist(AccountNumber))
		{
			cout << "\nAccount Number is not fount , choose another one : ";
			AccountNumber = clsInputValidate<string>::ReadString();
		}
		return AccountNumber;

	}

public:
	static void ShowFindClientScreen()
	{
		if (!clsScreen::CheckAccessRights(clsUser::enPermissionAccess::pFindClient))
		{
			return;
		}
		clsScreen::_DrawScreenHeader("\tFind Client Screen");
		string AccountNumber = _ReadAccountNumber();
		clsBankClient Client2 = clsBankClient::Find(AccountNumber);
		if (!Client2.IsEmpty())
		{
			cout << "\nClient Found :-)\n";
		}
		else
		{
			cout << "\nClient is not found :-(\n";
		}
		_PrintClientInfo(Client2);

	}



};
