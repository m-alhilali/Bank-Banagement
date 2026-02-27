#pragma once
#include <iostream>
#include <string>
#include "clsPerson.h";
#include "clsString.h";
#include "clsDate.h";
#include <fstream>
#include <vector>
using namespace std;


class clsATM:public clsPerson
{
	enum enMode { EmptyMode = 0, UpdateMode = 1};
	enMode _Mode;
	string _PinCode;
	double _Balance;
	string _AccountNumber;


	static clsATM _GetEmptyClientObject()
	{
		return clsATM("", "", "", "", "", "", 0, enMode::EmptyMode);
	}

	static vector <clsATM> _LoadClientDataFromFile()
	{
		vector <clsATM> veClient;

		fstream MyFile;
		MyFile.open("Clients.txt", ios::in);//read mode

		if (MyFile.is_open())
		{
			string Line;

			while (getline(MyFile, Line))
			{
				clsATM Client = _ConvertLineToClientObject(Line);
				veClient.push_back(Client);

			}

			MyFile.close();
		}

		return veClient;
	}

	static string _ConvertClientObjectToLine(clsATM Client, string Seperate = "#//#")
	{
		string Line;
		Line += Client.FirstName + Seperate;
		Line += Client.LastName + Seperate;
		Line += Client.Email + Seperate;
		Line += Client.Phone + Seperate;
		Line += Client.AccountNumber() + Seperate;
		Line += Client.PineCode() + Seperate;
		Line += to_string(Client.Balance());
		return Line;
	}

	static clsATM _ConvertLineToClientObject(string Line, string Separator = "#//#")
	{
		vector<string >vClient = clsString::Split(Line, Separator);
		return clsATM(vClient[0], vClient[1], vClient[2], vClient[3], vClient[4], vClient[5], stod(vClient[6]), enMode::UpdateMode);

	}

	void _SaveClientObjectInFile(vector<clsATM>vClints)
	{
		fstream MyFile;
		MyFile.open("Clients.txt", ios::out);// mode

		string DataLine = "";

		if (MyFile.is_open())
		{
			for (clsATM& CB : vClints)
			{
				DataLine = _ConvertClientObjectToLine(CB);
				MyFile << DataLine << endl;
				
			}


			MyFile.close();
		}

	}

	void _Save()
	{
		vector<clsATM> vClient = _LoadClientDataFromFile();
		for (clsATM& C : vClient)
		{
			if (C.AccountNumber() == this->AccountNumber())
			{
				C = *this;
				break;
			}
		}

		_SaveClientObjectInFile(vClient);
	}

public:


	clsATM(string FirstName, string LastName, string Email, string Phone, string AccountNumber, string PinCode, double Balance, enMode Mode) :clsPerson(FirstName,LastName,Email,Phone)
	{
		_PinCode = PinCode;
		_Balance = Balance;
		_AccountNumber = AccountNumber;
		_Mode = Mode;
	}

	string AccountNumber()
	{
		return _AccountNumber;
	}

	bool IsEmpty()
	{
		return (_Mode == enMode::EmptyMode);
	}

	double Balance()
	{
		return _Balance;
	}

	string PineCode()
	{
		return _PinCode;
	}

	static clsATM Find(string AccountNumber, string PineCode)
	{
		vector<clsATM>vClient;
		fstream MyFile;
		MyFile.open("Clients.txt", ios::in);//read mode

		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				clsATM Client = _ConvertLineToClientObject(Line);
				if (Client._AccountNumber == AccountNumber && Client._PinCode == PineCode)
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

	static bool IsClientExist(string AccountNumber,string PinCode)
	{
		clsATM Client = clsATM::Find(AccountNumber,PinCode);
		return (!Client.IsEmpty());
	}

	void Deposite(double Amount)
	{
		_Balance += Amount;
		_Save();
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
			_Save();
			return true;
		}
	}


};

