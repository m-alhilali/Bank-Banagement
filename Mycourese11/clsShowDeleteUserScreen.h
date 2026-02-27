#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include "clsPerson.h";
#include "clsScreen.h";
#include "clsUser.h";
#include "clsInputValidate.h";
class clsShowDeleteUserScreen :protected clsScreen
{
private:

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


public:
	static void DeleteUser()
	{
		clsScreen::_DrawScreenHeader("\tDelete User Screen");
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
		cout << "\nAre you sure you want to Delete tis user y/n : ";

		cin >> Answer;
		if (toupper(Answer) == 'Y')
		{
			if (User.Delete())
			{
				_PrintUserInfo(User);
				cout << "\nUser Delete Successfuly :-)\n";
			}

			else
			{
				cout << "\nOperator Was Canceled :-(\n";
			}
		}

	}


};
