#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include "clsPerson.h";
#include "clsScreen.h";
#include "clsUser.h";
#include "clsInputValidate.h";

class clsShowUpdateUserScreen:protected clsScreen
{
private:
	
private:

	enum enChoiceUpdate {eAll=1,ePermission=2};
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
	static void _ReadUpdateUserInfo(clsUser& User)
	{
		cout << "\nEnter First Name : ";
		User.FirstName = clsInputValidate<string>::ReadString();
		cout << "Enter Last Name : ";
		User.LastName = clsInputValidate<string>::ReadString();
		cout << "Enter Email : ";
		User.Email = clsInputValidate<string>::ReadString();
		cout << "Enter Number Phone : ";
		User.Phone = clsInputValidate<string>::ReadString();
		cout << "Enter Password : ";
		User.Password = clsInputValidate<string>::ReadString();
		User.Permissions=_ReadPermission();

	}
    enum enUpdateChoice{All=1,Permissions=2};

	static void _PerFormChoiceUpdate(enChoiceUpdate Choice,clsUser &User)
	{
		switch (Choice)
		{
		case enChoiceUpdate::eAll:
		{
			system("cls");
			_ReadUpdateUserInfo(User);
			break;
		}
		case enChoiceUpdate::ePermission:
		{
			system("cls");
			User.Permissions = _ReadPermission();
			break;
		}
		}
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

		return AccessNumber;

	}

	static void UpdateMenue(clsUser &User)
	{
		system("cls");
		clsScreen::_DrawScreenHeader("\tUpdate User Screen");
		cout << setw(35) << "" << "______________________________________________________\n";
		cout << setw(35) << "" << "   [1] - Update Full Info.\n";
		cout << setw(35) << "" << "   [2] - Update Permissions.\n";
		cout << setw(35) << "" << "______________________________________________________\n";
		int Number = _ReadUpdateChoice();
		_PerFormChoiceUpdate(enChoiceUpdate(Number),User);
	}

	static int _ReadUpdateChoice()
	{
		cout <<setw(35) <<"" << "Enter what do you want to updat ? ";
		int Number =clsInputValidate<int>::ReadNumberBetween(1, 2, "\nChoose again from 1 to 2 ? ");
		return Number;
	}


public:
	static void UpdateUser()
	{
		clsScreen::_DrawScreenHeader("\tUpdate User Screen");
		string UserName = "";
		cout << "Please enter User Name : ";
		UserName = clsInputValidate<string>::ReadString();

		while (!clsUser::IsUserExist(UserName))
		{
			cout << "User Name [" << UserName << "] is not found, choose another one : ";
			UserName = clsInputValidate<string>::ReadString();
		}

		clsUser User = clsUser::Find(UserName);
		if (User.UserName == "Admin")
		{
			cout << "\nYou Can not to watch or do any thing to this UserName.\n";
			return;
		}
		_PrintUserInfo(User);


		char Answer; 'Y';
		cout << "\nAre you sure you want to Update tis user y/n : ";

		cin >> Answer;
		if (toupper(Answer) == 'Y')
		{
			UpdateMenue(User);
			clsUser::enSaveResult SaveResault;
			SaveResault = User.Save();

			switch (SaveResault)
			{
			case clsBankClient::enSaveResult::svSucceeded:
			{
				cout << "\nUser Update Successfuly :-)\n";
				_PrintUserInfo(User);
				break;
			}
			case clsBankClient::enSaveResult::svFaildEmptyObject:
			{
				cout << "Error Account was not saved because it'is empty.\n";
				break;
			}
			}
		}

		else
		{
			cout << "\nOperator Was Canceled :-(\n";
		}

	}
};
