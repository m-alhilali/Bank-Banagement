#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include "clsScreen.h";
#include "clsBankClient.h";
#include "clsInputValidate.h";
#include "MyColor.h";

using namespace std;

class clsShowAddNewClientScreen:protected clsScreen
{
private:
	static void _ReadClientInfo(clsBankClient& Client)
	{
		cout << "Enter First Name : ";
		Client.FirstName = clsInputValidate<string>::ReadString();
		cout << "Enter Last Name : ";
		Client.LastName = clsInputValidate<string>::ReadString();
		cout << "Enter Email : ";
		Client.Email = clsInputValidate<string>::ReadString();
		cout << "Enter Number Phone : ";
		Client.Phone = clsInputValidate<string>::ReadString();
		cout << "Enter PinCode : ";
		Client.PineCode = clsInputValidate<string>::ReadString();
		cout << "Enter Balance : ";
		Client.Balance = clsInputValidate<double>::ReadNumber();

	}
	static void _PrintClientInfo(clsBankClient Client)
	{

		string ColorBalance;

		cout << "\n\t Client Card ";
		cout << "\n_____________________________";
		cout << "\nFirstName  : " << Client.FirstName;
		cout << "\nLastName   : " << Client.LastName;
		cout << "\nFull Name  : " << Client.FullName();
		cout << "\nEmail      : " << Client.Email;
		cout << "\nAcc.Number : " << Client.AccountNumber();
		cout << "\nPhone      : " << Client.Phone;
		cout << "\nPassword   : " << Client.PineCode;
		cout << "\nBalance    : " << GREEN << "$ " << Client.Balance << RESET;
		cout << "\n_____________________________\n";
	}

public:
	static void AddNewClient()
	{
		if (!clsScreen::CheckAccessRights(clsUser::enPermissionAccess::pAddClient))
		{
			return;
		}
		string Title = "\tAdd New Client Screen";
		clsScreen::_DrawScreenHeader(Title);
		string AccountNumber = "";
		cout << "Enter Accountnumber : ";
		AccountNumber = clsInputValidate<string>::ReadString();

		while (clsBankClient::IsClientExist(AccountNumber))
		{
			cout << "Account Number is already used, choose another one : ";
			AccountNumber = clsInputValidate<string>::ReadString();
		}

		clsBankClient NewClient = NewClient.GetNewClientObgect(AccountNumber);
		_ReadClientInfo(NewClient);

		clsBankClient::enSaveResult SaveResult;
		SaveResult = NewClient.Save();

		switch (SaveResult)
		{
		case clsBankClient::enSaveResult::svSucceeded:
		{
			cout << "\nAccount Added Successfuly :-)\n";
			_PrintClientInfo(NewClient);
			break;
		}
		case clsBankClient::enSaveResult::svFaildEmptyObject:
		{
			cout << "Error Account was not saved because it'is empty.\n";
			break;
		}
		case clsBankClient::enSaveResult::svFaildAccountNumberExist:
		{
			cout << "Error Account was not saved because it'is alerady exist .\n";
			break;
		}
		}
	}

};

