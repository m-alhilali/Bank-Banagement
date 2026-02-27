#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include "clsPerson.h";
#include "clsScreen.h";
#include "clsUser.h";
#include "clsInputValidate.h";
#include "MyColor.h";
class clsLoginRegisterScreen:protected clsScreen
{
private:
	
	static void _PrintUserRegisterRecordList(clsUser::stLoginRegisterRecord User)
	{
		cout << setw(8) << left << "" <<YELLOW<<"| "<<RESET << setw(35) << left << User.Date;
		cout <<YELLOW<< "| "<<RESET << setw(25) << User.UserName;
		cout <<YELLOW<< "| "<<RESET << setw(20) << User.Password;
		cout <<YELLOW<< "| "<<RESET << setw(20) << User.Permission;
		
	}
public:
	static void ShowLoginReisterLisetScreen()
	{
		if (!clsScreen::CheckAccessRights(clsUser::enPermissionAccess::eLoginRegister))
		{
			return;
		}
		vector <clsUser::stLoginRegisterRecord> vUsers = clsUser::GetLoginRegistreList();
		string Title = "   Login Register List Screen";
		string SubTitle = "\t  ("+to_string(vUsers.size()) + ") Record(s)";
		clsScreen::_DrawScreenHeader(Title, SubTitle);

		cout << setw(8)<<left<<"" << endl<<YELLOW<<"\t__________________________________________________";
		cout << "________________________________________________"<<RESET<<"\n" << endl;

		cout << "\n";
		cout <<setw(8)<<left<<"" <<YELLOW<< "| "<<RESET << setw(35) << left << "Date / Time";
		cout <<YELLOW<< "| "<<RESET << setw(25) << left << "User Name";
		cout <<YELLOW<< "| "<<RESET << setw(20) << left << "Password";
		cout <<YELLOW<< "| "<<RESET << setw(20) << left << "Permission";
		

		cout << endl;

		cout << setw(8) << left << "" << endl << YELLOW << "\t__________________________________________________";
		cout << "________________________________________________" << RESET << "\n" << endl;

		if (vUsers.size() == 0)
		{
			cout << "\t\t\t\tNo LogIns Available In The System\n";
		}
		else
		{
			for (clsUser::stLoginRegisterRecord& C : vUsers)
			{
				_PrintUserRegisterRecordList(C);
				cout << endl;
			}
		}
		cout << endl;
		cout << YELLOW << "\t__________________________________________________";
		cout << "________________________________________________" << RESET << "\n" << endl;
	}
};

