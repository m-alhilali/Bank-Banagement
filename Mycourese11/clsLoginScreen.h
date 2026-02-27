#pragma once
#include <iostream>
#include "clsScreen.h";
#include "clsUser.h";
#include "Global.h";
#include "clsMainScreen.h";


using namespace std;

class clsLoginScreen:protected clsScreen
{
private:
	
	
	static bool _Login()
	{
		bool LoginFaild = false;
		string UserName, Password;
		short UserTring = 0;
		do
		{
			if (LoginFaild)
			{
				++UserTring;
				cout << "\nInvalid UserName/Password! \n";
				cout << "You have " <<3-UserTring << " Trials to login.\n";
			}

			if (UserTring == 3)
			{ 

				cout << "\nYou Are Locked After 3 Failed Trials \n";
				return false;
			}

			cout << "\nEnter User Name ? ";
			cin >> UserName;
			cout << "Enter Password ? ";
			cin >>Password;
			CurrentUser = clsUser::Find(UserName, Password);

			LoginFaild = CurrentUser.IsEmpty();

		} while (LoginFaild);

		CurrentUser.RegisterLogIn();
		clsMainScreen::ShowMainMenue();
		return true;

	}
public:
	static bool ShowLoginScreen()
	{
		system("cls");
		clsScreen::_DrawScreenHeader("\t   Login Screen");
		return _Login();
	}
};


