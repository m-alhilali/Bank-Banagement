#pragma once
#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include "clsScreen.h";
#include "clsUser.h";
#include "MyColor.h";
class clsShowUserListScreen: protected clsScreen
{
	private:
		static void _PrintUserRecordList(clsUser User)

		{
			cout << YELLOW<<"\t| " << RESET << setw(12) << left << User.UserName;
			cout << YELLOW<<"| " <<RESET<< setw(25) << left << User.FullName();
			cout << YELLOW<<"| " <<RESET<< setw(12) << left << User.Phone;
			cout << YELLOW<<"| " <<RESET<< setw(20) << left << User.Email;
			cout << YELLOW<<"| " <<RESET<< setw(10) << left << User.Password;
			cout << YELLOW<<"| " <<RESET<< setw(10) << left << User.Permissions;
		}

	public:
		static void ShowUsersList()
		{

			vector<clsUser>vUser = clsUser::GetUsersList();

			string Title = "\t  User List Screen ";
			string SubTitle = "\t    (" + to_string(vUser.size()) + ") User(s)";

			clsScreen::_DrawScreenHeader(Title, SubTitle);
			cout << YELLOW<<"\t___________________________________________________________";
			cout << "____________________________________________" <<RESET<< endl;

			cout << "\n";
			cout << YELLOW<<"\t| "<< RESET<<setw(12) << left << "User Name";
			cout << YELLOW<<"| " << RESET<<setw(25) << left << "Full Name";
			cout << YELLOW<<"| " << RESET<<setw(12) << left << "Phon";
			cout << YELLOW<<"| " << RESET<<setw(20) << left << "Email";
			cout << YELLOW<<"| " << RESET<<setw(10) << left << "Password";
			cout << YELLOW<<"| " << RESET<<setw(10) << left << "Permissions";

			cout << endl;

			cout << YELLOW << "\t___________________________________________________________";
			cout << "____________________________________________" << RESET << endl;

			cout << "\n";
			if (vUser.size() == 0)
			{
				cout << "\t\t\t\t\tNo Users availibls In The System\n";
			}
			else
			{
				for (clsUser& C : vUser)
				{
					if (C.UserName == "Admin")
					{
						continue;
					}
					_PrintUserRecordList(C);
					cout << endl;
				}
			}

			cout << YELLOW << "\t___________________________________________________________";
			cout << "____________________________________________" << RESET << endl;



		}
};
