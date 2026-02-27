#pragma once
#include <iostream>
#include "clsScreenATM.h";
#include "GlobalClient.h";
#include "clsATM.h";
#include "clsMainScreenATM.h";

class clsLoginScreenToATM:protected clsScreenATM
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
				cout << "\nInvalid AccountNumber/Password! \n";
				cout << "You have " << 3 - UserTring << " Trials to login.\n";
			}

			if (UserTring == 3)
			{

				cout << "\nYou Are Locked After 3 Failed Trials \n";
				return false;
			}

			cout << "\nEnter Account Number ? ";
			cin >> UserName;
			cout << "Enter Password ? ";
			cin >> Password;
			CurrentClient = clsATM::Find(UserName, Password);

			LoginFaild = CurrentClient.IsEmpty();

		} while (LoginFaild);

		clsMainScreenATM::ShowMainMenue();
		return true;

	}
public:
	static bool ShowLoginScreen()
	{
		system("cls");
		clsScreenATM::_DrawScreenHeader("\t   Login Screen");
		return _Login();
	}

};

