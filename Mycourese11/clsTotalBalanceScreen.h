#pragma once
#include <iostream>
#include "clsScreen.h";
#include "clsUtil.h";
#include "clsInputValidate.h";
#include "clsBankClient.h";
#include "MyColor.h";
class clsTotalBalanceScreen:protected clsScreen
{
private:
	static void _PrintClientRecordBalanceLine(clsBankClient Client)
	{
		cout << setw(10)<<left<<"" <<"| " << setw(15) << left << Client.AccountNumber();
		cout << setw(10)<<left<<"" <<"| " << setw(45) << left << Client.FullName();
		cout << setw(10)<<left<<"" <<"| " <<GREEN<<"$ " << setw(30) << left << Client.Balance<<RESET;
	}
public:
	static void ShowTotalBalance()
	{
		vector<clsBankClient>vClients = clsBankClient::GetClientsList();
		string Title = "\tTotal Balance List";
		string SubTitle = "\t   "+to_string(vClients.size()) + " Client(s)";
		clsScreen::_DrawScreenHeader(Title,SubTitle);
		cout <<setw(10)<<left<<"" <<YELLOW<<"_____________________________________________________________________________________________"<<RESET<<"\n" << endl;
		cout <<setw(10)<<left<<"" <<"| " << setw(15) << left << "Account Number";
		cout <<setw(10)<<left<<"" <<"| " << setw(45) << left << "Client Name";
		cout <<setw(10)<<left<<"" <<"| " << setw(30) << left << "Balance";
		cout << endl;
		cout <<setw(10)<<left<<"" <<YELLOW<<"_____________________________________________________________________________________________"<<RESET<<"\n" << endl;
		if (vClients.size() == 0)
			cout << "No clients availibls in the system!\n";
		else
		{
			for (clsBankClient& C : vClients)
			{
				_PrintClientRecordBalanceLine(C);
				cout << endl;
			}
		}

		cout <<setw(10)<<left<<"" <<YELLOW<<"_____________________________________________________________________________________________"<<RESET<<"\n" << endl;
		double TotalBalance = clsBankClient::GetTotalBalance();
		cout << setw(25)<<left<<""<<"\n\t\t\t\t\t\tTotal Balance =";
		cout <<GREEN<<" $ " << TotalBalance<<RESET << "\n";
		cout << setw(25)<<left<<"" << "\t\t\t(" << clsUtil::NumberToString(TotalBalance) << ")" << endl;
	}
};


