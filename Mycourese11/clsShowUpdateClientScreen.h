#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include "clsScreen.h";
#include "clsBankClient.h";
#include "clsInputValidate.h";
#include "MyColor.h";

using namespace std;

class clsShowUpdateClientScreen: protected clsScreen
{
private:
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
	static void _ReadUpdateClientInfo(clsBankClient& Client)
	{
		cout << "\nEnter First Name : ";
		Client.FirstName = clsInputValidate<string>::ReadString();
		cout << "Enter Last Name : ";
		Client.LastName = clsInputValidate<string>::ReadString();
		cout << "Enter Email : ";
		Client.Email = clsInputValidate<string>::ReadString();
		cout << "Enter Number Phone : ";
		Client.PineCode = clsInputValidate<string>::ReadString();
		cout << "Enter PinCode : ";
		Client.PineCode = clsInputValidate<string>::ReadString();
		cout << "Enter Balance : ";
		Client.Balance = clsInputValidate<double>::ReadNumber();

	}
	static int _ReadWhatDoYouWantToUpdate()
	{
		system("cls");
		cout << "Choose what do you want to update.\n\n";
		cout << "1 - First Name.\n";
		cout << "2 - Last Name.\n";
		cout << "3 - Email.\n";
		cout << "4 - PinCode.\n";
		cout << "5 - Phone.\n";
		cout << "6 - Balance.\n";
		cout << "7 - All Of Them.\n";

		return clsInputValidate<int>::ReadNumberBetween(1,7,"Invalid number! try again from 1 to 7 ? ");
	}
public:
	static void UpdateClient()
	{
		if (!clsScreen::CheckAccessRights(clsUser::enPermissionAccess::pUpdateClient))
		{
			return;
		}
		clsScreen::_DrawScreenHeader("\tUpdate Client Screen");
		string AccountNumber = "";
		cout << "Please Enter Accountnumber : ";
		AccountNumber = clsInputValidate<string>::ReadString();

		while (!clsBankClient::IsClientExist(AccountNumber))
		{
			cout << "Account Number is not fount, choose another one : ";
			AccountNumber = clsInputValidate<string>::ReadString();
		}

		clsBankClient Client = clsBankClient::Find(AccountNumber);
		_PrintClientInfo(Client);

		cout << "\n\nUpdate Client Info\n";
		_ReadUpdateClientInfo(Client);

		clsBankClient::enSaveResult SaveResult;
		SaveResult = Client.Save();

		switch (SaveResult)
		{
		case clsBankClient::enSaveResult::svSucceeded:
		{
			cout << "\nAccount Update Successfuly :-)\n";
			_PrintClientInfo(Client);
			break;
		}
		case clsBankClient::enSaveResult::svFaildEmptyObject:
		{
			cout << "Error Account was not saved because it'is empty.\n";
			break;
		}
		}

	}

};
