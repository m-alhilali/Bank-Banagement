#pragma once
#include <iostream>
#include <string>
#include "clsPerson.h";
#include "clsString.h";
#include "clsDate.h";
#include <fstream>
#include <vector>
using namespace std;


class clsBankClient:public clsPerson
{
private:

	enum enMode{EmptyMode=0,UpdateMode=1,NewClient=2,DeleteClient=3};
	enMode _Mode;
	string _PinCode;
	double _Balance;
	string _AccountNumber;
	bool _MarkForDelete = false;

	void _AddNew()
	{
		_AddDataLineToFile(_ConvertClientObjectToLine(*this));
	}

	static clsBankClient _ConvertLineToClientObject(string Line, string Seperate = "#//#")
	{
		vector<string>vClient =clsString::Split(Line,Seperate);
		return clsBankClient(vClient[0], vClient[1], vClient[2], vClient[3], vClient[4], vClient[5],stod (vClient[6]), enMode::UpdateMode);
	}

	static string _ConvertClientObjectToLine(clsBankClient Client, string Seperate = "#//#")
	{
		string Line;
		Line += Client.FirstName + Seperate;
		Line += Client.LastName + Seperate;
		Line += Client.Email + Seperate;
		Line += Client.Phone + Seperate;
		Line += Client.AccountNumber() + Seperate;
		Line += Client.PineCode + Seperate;
		Line += to_string(Client.Balance);
		return Line;
	}

	string _PrepareTransferLogRecord(double Amount,clsBankClient DistanceClient,string CurrentUser ,string Seperate = "#//#")
	{
		string TransferLogRecord;
		TransferLogRecord += clsDate::_GetSystemDateTimeString() + Seperate;
		TransferLogRecord += this->AccountNumber() + Seperate;
		TransferLogRecord += DistanceClient.AccountNumber() + Seperate;
		TransferLogRecord += to_string(Amount) + Seperate;
		TransferLogRecord += to_string(this->Balance) + Seperate;
		TransferLogRecord += to_string(DistanceClient.Balance) + Seperate;
		TransferLogRecord += CurrentUser;
		
		return TransferLogRecord;
	}

	struct stTransferLogRecord;

	
	static stTransferLogRecord _ConvertTransferLogLinetoRecord(string Line,string Seperate = "#//#")
	{
		vector<string>vRecord = clsString::Split(Line, Seperate);
		stTransferLogRecord Record;
		Record.Date = vRecord[0];
		Record.SourceAccountNumberClient = vRecord[1];
		Record.DstinationAccountNumberClient = vRecord[2];
		Record.Amount = stod(vRecord[3]);
		Record.srcBalanceSourClient = stod(vRecord[4]);
		Record.srcBalanceDstiClient = stod(vRecord[5]);
		Record.UserRegister = vRecord[6];
		return Record;

	}

	static clsBankClient _GetEmptyClientObject()
	{
		return clsBankClient("", "", "", "", "", "", 0, enMode::EmptyMode);
	}

	static vector <clsBankClient> _LoadClientDataFromFile()
	{
		vector <clsBankClient> veClient;

		fstream MyFile;
		MyFile.open("Clients.txt", ios::in);//read mode

		if (MyFile.is_open())
		{
			string Line;

			while (getline(MyFile, Line))
			{
				clsBankClient Client = _ConvertLineToClientObject(Line);
				veClient.push_back(Client);

			}

			MyFile.close();
		}

		return veClient;
	}

	void _SaveClientObjectInFile(vector<clsBankClient>vClints)
	{
		fstream MyFile;
		MyFile.open("Clients.txt", ios::out);// mode

		string DataLine = "";

		if (MyFile.is_open())
		{
			for (clsBankClient& CB : vClints)
			{ 
				if (CB._MarkForDelete==false)
				{
					DataLine = _ConvertClientObjectToLine(CB);
					MyFile << DataLine << endl;
				}
			}
			

			MyFile.close();
		}

	}

	void _Update()
	{
		vector <clsBankClient> vClients = _LoadClientDataFromFile();
		for (clsBankClient& B : vClients)
		{
			if (B.AccountNumber() == AccountNumber())
			{
				B = *this;
				break;
			}
		}

		_SaveClientObjectInFile(vClients);
	}

	void _Delete()
	{
		vector <clsBankClient> vClients = _LoadClientDataFromFile();
		for (clsBankClient& CB : vClients)
		{
			if (( CB.AccountNumber() == AccountNumber()))
			{
				CB._MarkForDelete = true;
				break;
			}
		}

		_SaveClientObjectInFile(vClients);
	}

	void _AddDataLineToFile(string Line)
	{
		fstream MyFile;
		MyFile.open("Clients.txt", ios::out|ios::app);// mode

		if (MyFile.is_open())
		{
			MyFile << Line<<endl;

			MyFile.close();
		}

	}

	void _RegisterTransferLog(double Amount, clsBankClient DestinationClient,string CurrentUser)
	{
		fstream MyFile;
		MyFile.open("TransferLog.txt", ios::out | ios::app);

		string DataLine =_PrepareTransferLogRecord(Amount, DestinationClient, CurrentUser);;

		if (MyFile.is_open())
		{

			MyFile << DataLine << endl;

			MyFile.close();
		}

	}

public:

	
	clsBankClient(string FirstName, string LastName, string Phone,string Email, string AccountNumber, string PinCode, double Balance, enMode Mode) :clsPerson(FirstName,LastName, Phone, Email)
	{
		_PinCode=PinCode;
		_Balance=Balance;
		_AccountNumber=AccountNumber;
		_Mode = Mode;
	}


	struct stTransferLogRecord
	{
		string Date="";
		string SourceAccountNumberClient="";
		string DstinationAccountNumberClient="";
		double srcBalanceSourClient=0;
		double srcBalanceDstiClient=0;
		double Amount=0;
		string UserRegister="";
	};

	string AccountNumber()
	{
		return _AccountNumber;
	}

	bool IsEmpty()
	{
		return (_Mode==enMode::EmptyMode);
	}

	void SetPinCode(string PineCode)
	{
		_PinCode = PineCode;
	}
	string GetPineCode()
	{
		return _PinCode;
	}
	__declspec(property(get = GetPineCode, put = SetPinCode))string PineCode;

	void SetBalance(float Balance)
	{
		_Balance = Balance;
	}
	double GetBalance()
	{
		return _Balance;
	}
	__declspec(property(get = GetBalance, put = SetBalance))double Balance;

	static clsBankClient Find(string AccountNumber)
	{
		fstream MyFile;
		MyFile.open("Clients.txt", ios::in);//read mode

		if (MyFile.is_open())
		{
			string Line;
		
			while (getline(MyFile, Line))
			{
				clsBankClient Client = _ConvertLineToClientObject(Line);
				if (Client._AccountNumber == AccountNumber)
				{
					MyFile.close();
					return Client;
				}
			}

			MyFile.close();
		}

		return _GetEmptyClientObject();

	}
	static clsBankClient Find(string AccountNumber,string PineCode)
	{
		vector<clsBankClient>vClient;
		fstream MyFile;
		MyFile.open("Clients.txt", ios::in);//read mode

		if (MyFile.is_open())
		{
			string Line;

			while (getline(MyFile, Line))
			{
				clsBankClient Client = _ConvertLineToClientObject(Line);
				if (Client._AccountNumber == AccountNumber &&Client._PinCode==PineCode)
				{
					MyFile.close();
					return Client;
				}
				vClient.push_back(Client);
			}

			MyFile.close();
		}

		return _GetEmptyClientObject();

	}


	static bool IsClientExist(string AccountNumber)
	{
		clsBankClient Client = clsBankClient::Find(AccountNumber);
		return (!Client.IsEmpty());
	}

	/*void Print()
	{
		string ColorBalance;
		
		ColorBalance = (_Balance < 0) ? "\033[31m" : "\033[32m";
		cout << "\n\t Client Card ";
		cout << "\n_____________________________";
		cout << "\nFirstName  : " <<  FirstName;
		cout << "\nLastName   : " <<  LastName;
		cout << "\nFull Name  : " <<  FullName();
		cout << "\nEmail      : " <<  Email;
		cout << "\nPassword   : " <<  _PinCode;
		cout << "\nAcc.Number : " <<  _AccountNumber;
		cout << "\nBalance    : " << _Balance;
		cout << "\n_____________________________\n";
	}*/

	enum enSaveResult{svFaildEmptyObject=0,svSucceeded=1,svFaildAccountNumberExist=2};

	enSaveResult Save()
	{
		switch (_Mode)
		{
		case enMode::EmptyMode:
		{
			if(IsEmpty())
				return enSaveResult::svFaildEmptyObject;

		}
		case enMode::UpdateMode:
		{
			_Update();
			return enSaveResult::svSucceeded;
			break;
		}
		case enMode::NewClient:
		{
			if (clsBankClient::IsClientExist(AccountNumber()))
			{
				return enSaveResult::svFaildAccountNumberExist;
				break;
			}
			else
			{
				_AddNew();
				_Mode = enMode::UpdateMode;
				return enSaveResult::svSucceeded;;
			}
		}
		default:
		{
			return enSaveResult::svFaildAccountNumberExist;
		}
		}
	}

	clsBankClient GetNewClientObgect(string AccountNn)
	{

		return clsBankClient("", "", "", "",AccountNn, "", 0, enMode::NewClient);

	}

	bool Delete()
	{
		_Delete();
		*this = _GetEmptyClientObject();
		return true;
	
	}

	static vector <clsBankClient> GetClientsList()
	{
		
		return _LoadClientDataFromFile();
	}

	static double GetTotalBalance()
	{
		vector<clsBankClient>vClients = GetClientsList();
		double Total = 0;
		for (clsBankClient& C : vClients)
		{
			Total += C.Balance;
		}
		return Total;
	}

	void Deposite(double Amount)
	{
		_Balance += Amount;
		Save();
	}
	bool Withdraw(double Amount)
	{
		if (Amount > _Balance)
		{
			return false;
		}
		else
		{
			_Balance -= Amount;
			Save();
			return true;
		}
	}

	
	bool Transfer(double Amount, clsBankClient& DestinationClient,string CurrentUser)
	{
		if (Amount > _Balance)
		{
			return false;
		}
		Withdraw(Amount);
		DestinationClient.Deposite(Amount);
		_RegisterTransferLog(Amount, DestinationClient, CurrentUser);
		return true;
	}

	static vector <stTransferLogRecord> GetTransferLogList()
	{
		vector <stTransferLogRecord> vTransferLogRecord;

		fstream MyFile;
		MyFile.open("TransferLog.txt", ios::in);
		if (MyFile.is_open())
		{
			string Line;
			stTransferLogRecord Record;

			while (getline(MyFile, Line))
			{
				Record = _ConvertTransferLogLinetoRecord(Line);
				vTransferLogRecord.push_back(Record);
			}

			MyFile.close();

		}
		return vTransferLogRecord;
	}

};

