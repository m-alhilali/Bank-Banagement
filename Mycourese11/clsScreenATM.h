#pragma once
#include <iostream>
#include "clsDate.h";
#include "GlobalClient.h";
#include "MyColor.h";
using namespace std;

class clsScreenATM
{

protected:

	static void _DrawScreenHeader(string Title, string SubTitle = "")
	{


		cout << "\t\t\t\t\t\t     ";
		cout << "\n\t\t\t\t\t_____________________________________";
		cout << "\n\n\t\t\t\t\t  " << Title;
		if (SubTitle != "")
			cout << "\n\t\t\t\t\t  " << SubTitle;
		cout << "\n\t\t\t\t\t_____________________________________\n\n";
		cout << "\t\t\t\t\tClient  : " << CurrentClient.FullName() << endl;
		cout << "\t\t\t\t\tBalance : " << GREEN << CurrentClient.Balance() << RESET << endl;
		cout << "\t\t\t\t\tDate    : " << clsDate::DateToString(clsDate()) << endl;
	}

};


