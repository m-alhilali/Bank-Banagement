#pragma once
#include <iostream>
#include "clsDate.h";
#include "clsUser.h";
#include "Global.h";
#include "MyColor.h";

using namespace std;
class clsScreen
{
	
protected:

	static void _DrawScreenHeader(string Title,string SubTitle="")
	{

		
   		cout << "\t\t\t\t\t\t     " ;
		cout  << "\n\t\t\t\t\t_____________________________________";
		cout  <<"\n\n\t\t\t\t\t  " << Title ;
		if (SubTitle != "")
			cout << "\n\t\t\t\t\t  " << SubTitle;
		cout  <<"\n\t\t\t\t\t_____________________________________\n\n";
		cout << "\t\t\t\t\tUser : "<<YELLOW<<CurrentUser.UserName<< RESET<<endl;
		cout << "\t\t\t\t\tDate : " <<YELLOW<< clsDate::DateToString(clsDate()) <<RESET <<endl;
	}
	static bool CheckAccessRights(clsUser::enPermissionAccess Permission)
	{
		if (!CurrentUser.CheckAccessPermissions( Permission))
		{
			system("cls");
			cout << "\n\t\t\t\t\t_____________________________________";
			cout << "\n\n\t\t\t\t\t  Access Denied! Contact Your Admin!";
			cout << "\n\t\t\t\t\t_____________________________________\n\n";
			return false;
		}
		else
		{
			return true;
		}
	}
	
};

