#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include "clsScreen.h";
#include "clsUtil.h";
#include "clsPerson.h";
#include "clsBankClient.h";
#include "Global.h";
#include "MyColor.h";

using namespace std;
class clsClientListScreen : protected clsScreen
{
private:
	static void _PrintClientRecordList(clsBankClient Client)

	{
		cout << YELLOW<<"\t| "<< RESET<<setw(15) << left<<Client.AccountNumber();
		cout << YELLOW<<"| " << RESET<<setw(20) << left << Client.FullName();
		cout << YELLOW<<"| " << RESET<<setw(12) << left << Client.Phone;
		cout << YELLOW<<"| " << RESET<<setw(25) << left << Client.Email;
		cout << YELLOW<<"| " << RESET<<setw(10) << left << Client.PineCode;
		cout << YELLOW<<"| " << RESET<<GREEN<<"$ "<< setw(15) << left << Client.Balance <<RESET;
	}

public:
	static void ShowClientsList()
	{
		if (!clsScreen::CheckAccessRights(clsUser::enPermissionAccess::ClientList))
		{
			return;
		}
		vector<clsBankClient>vClients = clsBankClient::GetClientsList();
		string Title = "\t  Client List Screen ";
		string SubTitle = "\t    ("+to_string(vClients.size())+") Client(s)";
		clsScreen::_DrawScreenHeader(Title, SubTitle);
		cout << YELLOW<<"\t____________________________________________________";
		cout << "________________________________________________" <<RESET<< endl;

		cout << "\n";
		cout << YELLOW<<"\t| "<<RESET <<setw(15) << left << "Account Number";
		cout << YELLOW<<"| " <<RESET <<setw(20) << left << "Client Name";
		cout << YELLOW<<"| " <<RESET <<setw(12) << left << "Phone";
		cout << YELLOW<<"| " <<RESET <<setw(25) << left << "Email";
		cout << YELLOW<<"| " <<RESET <<setw(10) << left << "Pin Code";
		cout << YELLOW<<"| " <<RESET <<setw(15) << left << "Balance";

		cout << endl;

		cout << YELLOW << "\t____________________________________________________";
		cout << "________________________________________________" << RESET << endl;

		cout << "\n";
		for (clsBankClient& C : vClients)
		{
			_PrintClientRecordList(C);
			cout << endl;
		}

		cout << YELLOW << "\t____________________________________________________";
		cout << "________________________________________________" << RESET << endl;



	}
};


