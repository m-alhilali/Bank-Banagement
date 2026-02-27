#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h";
#include "MyColor.h";

class clsTransferLogScreen:protected clsScreen
{

	static void _PrintTransferlogRecordList(clsBankClient::stTransferLogRecord TransferLog)
	{
		cout << setw(8) << left << "" << "| " << setw(25) << left << TransferLog.Date;
		cout << "| " << setw(8) << left << TransferLog.SourceAccountNumberClient;
		cout << "| " << setw(8) << left << TransferLog.DstinationAccountNumberClient;
		cout << "| " <<GREEN<<"$ "<<RESET<< setw(8) << left << TransferLog.Amount;
		cout << "| " <<GREEN<<"$ "<<RESET<< setw(10) << left << TransferLog.srcBalanceSourClient;
		cout << "| " <<GREEN<<"$ "<<RESET<< setw(10) << left << TransferLog.srcBalanceDstiClient;
		cout << "| " << setw(8) << left << TransferLog.UserRegister;

	}

public:
	static void ShowTransferLogScreen()
	{
		vector <clsBankClient::stTransferLogRecord> TransferLogRecord = clsBankClient::GetTransferLogList();
		string Title = "   Transfer Log List Screen";
		string SubTitle = "\t  (" + to_string(TransferLogRecord.size()) + ") Record(s)";
		clsScreen::_DrawScreenHeader(Title, SubTitle);

		cout << setw(8) << left << "" << YELLOW<<"\n\t______________________________________________________";
		cout << "________________________________________________" <<RESET<< endl;

		cout << "\n";
		cout << setw(8) << left << "" << "| " << setw(25) << left << "Date / Time";
		cout << "| " << setw(8) << left << "S.Acct";
		cout << "| " << setw(8) << left << "D.Acct";
		cout << "| " << setw(10) << left << "Amount";
		cout << "| " << setw(12) << left << "S.Balance";
		cout << "| " << setw(12) << left << "D.Balance";
		cout << "| " << setw(18) << left << "User";


		cout << endl;

		cout << setw(8) << left << "" << YELLOW << "\n\t______________________________________________________";
		cout << "________________________________________________" << RESET << endl;

		if (TransferLogRecord.size() == 0)
		{
			cout << "\n\t\t\t\tNo Transfer Log Available In The System\n";
		}
		else
		{
			for (clsBankClient::stTransferLogRecord& C : TransferLogRecord)
			{
				_PrintTransferlogRecordList(C);
				cout << endl;
			}
		}
		cout << endl;
		cout << setw(8) << left << "" << YELLOW << "\n\t______________________________________________________";
		cout << "________________________________________________" << RESET << endl;
	}
	
};

