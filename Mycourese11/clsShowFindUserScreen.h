#pragma once
#include <iostream>
#include "clsScreen.h";
#include "clsInputValidate.h";
#include "clsUser.h";
#include "clsPerson.h";
#include "Global.h";
class clsShowFindUserScreen :protected clsScreen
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
	static void ShowFindUserScreen()
	{
		clsScreen::_DrawScreenHeader("\tFind Users Screen");

		cout << "\nPlease enter User Name ? ";
		string UserName = clsInputValidate<string>::ReadString();

        while (!(clsUser::IsUserExist(UserName)))
		{
			cout << "\nUser does not exist, enter another one ? ";
			string UserName = clsInputValidate<string>::ReadString();
		}

		clsUser User = clsUser::Find(UserName);
		if (User.UserName == "Admin" && CurrentUser.UserName != "Admin")
		{
			cout << "\nYou Can not to watch or do any thing to this UserName.\n";
			return;
		}
		if (!User.IsEmpty())
		{
			cout << "\nUser Found :-).\n";
		}
		else
		{
			cout << "\nUser Is not found :-(\n";
		}

		_PrintUserInfo(User);

	}
};
