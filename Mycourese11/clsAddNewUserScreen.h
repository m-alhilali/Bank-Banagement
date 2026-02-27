#pragma once
#include <iostream>
#include <iomanip>
#include "clsPerson.h";
#include "clsScreen.h";
#include "clsUser.h";
#include "clsInputValidate.h";
using namespace std;
class clsAddNewUserScreen: protected clsScreen
{
private:


	static void _ReadUserInfo(clsUser& User)
	{
		cout << "\nEnter First Name : ";
		User.FirstName = clsInputValidate<string>::ReadString();
		cout << "\nEnter Last Name : ";
		User.LastName = clsInputValidate<string>::ReadString();
		cout << "\nEnter Email : ";
		User.Email = clsInputValidate<string>::ReadString();
		cout << "\nEnter Number Phone : ";
		User.Phone = clsInputValidate<string>::ReadString();
		cout << "\nEnter Passsword : ";
		User.Password = clsInputValidate<string>::ReadString();
		cout << "\nEnter Permissions:";
		User.Permissions=_ReadPermission();

	}
	     
	static void _PrintUserInfo(clsUser User)
	{

		cout << "\n\t User Card ";
		cout << "\n_____________________________";
		cout << "\nFirstName  : " << User.FirstName;
		cout << "\nLastName   : " << User.LastName;
		cout << "\nFull Name  : " << User.FullName();
		cout << "\nPhone      : " << User.Phone;
		cout << "\nEmail      : " << User.Email;
		cout << "\nUser Name  : " << User.UserName;
		cout << "\nPassword   : " << User.Password;
		cout << "\nPermissions: " << User.Permissions;
		cout << "\n_____________________________\n";
	}

	static int _ReadPermission()
	{
		int AccessNumber = 0;
		char Answer = 'y';

		cout << "\nDo you want to give full access ? y/n  ";
		cin >> Answer;
		if (tolower(Answer) == 'y')
			return -1;

		cout << "\nDo you want to give access to:\n";

		cout << "\nShow Client List ? y/n ?";
		cin >> Answer;
		if (tolower(Answer) == 'y')
			AccessNumber += clsUser::enPermissionAccess::ClientList;

		cout << "\nAdd New Client ? y/n ?";
		cin >> Answer;
		if (tolower(Answer) == 'y')
			AccessNumber += clsUser::enPermissionAccess::pAddClient;

		cout << "\nDelete Client ? y/n ?";
		cin >> Answer;
		if (tolower(Answer) == 'y')
			AccessNumber += clsUser::enPermissionAccess::pDeleteClient;

		cout << "\nUpdate Client ? y/n ?";
		cin >> Answer;
		if (tolower(Answer) == 'y')
			AccessNumber += clsUser::enPermissionAccess::pUpdateClient;


		cout << "\nFind Client ? y/n ?";
		cin >> Answer;
		if (tolower(Answer) == 'y')
			AccessNumber += clsUser::enPermissionAccess::pFindClient;

		cout << "\nTransaction ? y/n ?";
		cin >> Answer;
		if (tolower(Answer) == 'y')
			AccessNumber += clsUser::enPermissionAccess::pTransactions;

		cout << "\nManage Users ? y/n ?";
		cin >> Answer;
		if (tolower(Answer) == 'y')
			AccessNumber += clsUser::enPermissionAccess::pManageUsers;

		cout << "\nCurrency Echange ? y/n ?";
		cin >> Answer;
		if (tolower(Answer) == 'y')
			AccessNumber += clsUser::enPermissionAccess::eCurrencyExchange;

		cout << "\nShow Login Register List ? y/n ?";
		cin >> Answer;
		if (tolower(Answer) == 'y')
			AccessNumber += clsUser::enPermissionAccess::eLoginRegister;

		return AccessNumber;

	}

public:
	static void AddNewUser()
	{
		string Title = "\tAdd New User Screen";
		clsScreen::_DrawScreenHeader(Title);
		string UserName = "";
		cout << "Enter User Name : ";
		UserName = clsInputValidate<string>::ReadString();

		while (clsUser::IsUserExist(UserName))
		{
			cout << "Account Number is already used, choose another one : ";
			UserName = clsInputValidate<string>::ReadString();
		}

		clsUser NewUser = NewUser.GetNewUserObject(UserName);
		_ReadUserInfo(NewUser);

		clsUser::enSaveResult SaveResult;
		SaveResult = NewUser.Save();

		switch (SaveResult)
		{
		case clsUser::enSaveResult::svSucceeded:
		{
			cout << "\nAccount Added Successfuly :-)\n";
			_PrintUserInfo(NewUser);
			break;
		}
		case clsUser::enSaveResult::svFaildEmptyObject:
		{
			cout << "Error Account was not saved because it'is empty.\n";
			break;
		}
		case clsUser::enSaveResult::svFaildAccountNumberExist:
		{
			cout << "Error Account was not saved because it'is alerady exist .\n";
			break;
		}
		}
	}
};
