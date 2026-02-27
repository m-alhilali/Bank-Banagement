#pragma once
#include <fstream>
#include <string>
#include <vector>
#include "clsString.h";
#include "clsPerson.h";
#include <iomanip>
#include "clsBankClient.h";
#include "clsUtil.h";
#include "MyColor.h";

using namespace std;


class clsUser : public clsPerson
{

private:
	enum enMode { EmptyMode = 0, UpdateMode = 1, AddNew = 2 };
	enMode _Mode;
	string _UserName;
	string _Password;
	int _Permissions;
	string _RegisterDate;
	bool _MarkForDelete = false;

	static clsUser _ConvertLineToUserObject(string Line, string Seperate = "#//#")
	{
		vector<string>vClient = clsString::Split(Line, Seperate);
		 clsUser User(vClient[0], vClient[1],vClient[2], vClient[3],vClient[4], clsUtil::DecryptText(vClient[5]), stoi(vClient[6]), enMode::UpdateMode);
		 return User;
	}



    struct stLoginRegisterRecord;

	static stLoginRegisterRecord _convertLoginRegisterInLineRecord(string Line, string Seperate = "#//#")
	{
		stLoginRegisterRecord LoginRecord;

		vector<string>vRegister = clsString::Split(Line, Seperate);

		LoginRecord.Date = vRegister[0];
		LoginRecord.UserName = vRegister[1];
		LoginRecord.Password = clsUtil::DecryptText(vRegister[2]);
		LoginRecord.Permission = stoi(vRegister[3]);

		return LoginRecord;
	}


	static string _ConvertUserObjectToLine(clsUser User, string Seperate = "#//#")
	{
		string Line="";
		Line += User.FirstName + Seperate;
		Line += User.LastName + Seperate;
		Line += User.Email + Seperate;
		Line += User.Phone + Seperate;
		Line += User.UserName + Seperate;
		Line += clsUtil::EncryptText(User.Password) + Seperate;
		Line += to_string(User.Permissions);
		return Line;
	}

	static clsUser _GetEmptyUsertObject()
	{
		return clsUser("", "", "", "", "", "", 0, enMode::EmptyMode);
	}

	static vector <clsUser> _LoadUsersDataFromFile()
	{
		vector <clsUser> veUsers;

		fstream MyFile;
		MyFile.open("Users.txt", ios::in);//read mode

		if (MyFile.is_open())
		{
			string Line;

			while (getline(MyFile, Line))
			{
				clsUser User = _ConvertLineToUserObject(Line);

				veUsers.push_back(User);

			}

			MyFile.close();
		}

		return veUsers;
	}

	void _SaveUserObjectInFile(vector<clsUser>vUsers)
	{
		fstream MyFile;
		MyFile.open("Users.txt", ios::out);// mode

		string DataLine = "";

		if (MyFile.is_open())
		{
			for (clsUser& CB : vUsers)
			{
				if (CB._MarkForDelete == false)
				{
					DataLine = _ConvertUserObjectToLine(CB);
					MyFile << DataLine << endl;
				}
			}


			MyFile.close();
		}

	}

	void _Update()
	{
		vector <clsUser> vUser = _LoadUsersDataFromFile();
		for (clsUser& B : vUser)
		{
			if (B.UserName == UserName)
			{
				B = *this;
				break;
			}
		}

		_SaveUserObjectInFile(vUser);
	}

	void _AddDataLineToUserFile(string Line)
	{
		fstream MyFile;
		MyFile.open("Users.txt", ios::out | ios::app);// mode

		if (MyFile.is_open())
		{
			MyFile << Line << endl;

			MyFile.close();
		}

	}

	void _AddNew()
	{
		_AddDataLineToUserFile(_ConvertUserObjectToLine(*this));
	}

	string _PrepareLoginUserObjectToLine(string Seperate = "#//#")
	{
		string Line="";
		Line += clsDate::_GetSystemDateTimeString()+Seperate;
		Line += UserName + Seperate;
		Line += clsUtil::EncryptText(Password) + Seperate;
		Line += to_string(Permissions);
		return Line;
	}

public:


	clsUser(string FirstName, string LastName,string Phone,string Email, string UserName, string Password, int Permissions, enMode Mode) :clsPerson(FirstName, LastName, Email, Phone)
	{
		this->_Password = Password;
		this->_UserName = UserName;
		this->_Permissions = Permissions;
		this->_Mode = Mode;
	}

	struct stLoginRegisterRecord
	{
		string Date;
		string UserName;
		string Password;
		int Permission;
	};

	void SetUserName(string UserName)
	{
		this->_UserName = UserName;
	}
	string GetUserName()

	{
		return _UserName;
	}
	__declspec(property(get = GetUserName, put = SetUserName))string UserName;

	bool IsEmpty()
	{
		return (_Mode == enMode::EmptyMode);
	}
	bool MarkForDelete()
	{
		return _MarkForDelete;
	}

	void setPermissions(int Permissions)
	{
		this->_Permissions = Permissions;
	}
	int GetPermissions()
	{
		return _Permissions;
	}
	__declspec(property(get = GetPermissions, put = setPermissions))int Permissions;

	void SetPassword(string Password)
	{
		this->_Password = Password;
	}
	string GetPassword()
	{
		return _Password;
	}

	__declspec(property(get = GetPassword, put = SetPassword))string Password;

	static clsUser Find(string UserName)
	{
		fstream MyFile;
		MyFile.open("Users.txt", ios::in);//read mode

		if (MyFile.is_open())
		{
			string Line;

			while (getline(MyFile, Line))
			{
				clsUser User = _ConvertLineToUserObject(Line);
				if (User._UserName == UserName)
				{
					MyFile.close();
					return User;
				}
			}

			MyFile.close();
		}

		return _GetEmptyUsertObject();

	}
	static clsUser Find(string UserName, string Password)
	{
		fstream MyFile;
		MyFile.open("Users.txt", ios::in);//read mode

		if (MyFile.is_open())
		{
			string Line;

			while (getline(MyFile, Line))
			{
				clsUser User = _ConvertLineToUserObject(Line);

				if (User._UserName == UserName && User._Password == Password)
				{
					MyFile.close();
					return User;
				}
			}

			MyFile.close();
		}

		return _GetEmptyUsertObject();

	}

	static bool IsUserExist(string UserName)
	{
		clsUser Client = clsUser::Find(UserName);
		return (!Client.IsEmpty());
	}

	clsUser GetNewUserObject(string UserName)
	{

		return clsUser("", "","", "",UserName, "", 0, enMode::AddNew);

	}

	bool Delete()
	{
		vector <clsUser> vUsers = _LoadUsersDataFromFile();
		for (clsUser& CB : vUsers)
		{
			if ((CB.UserName == UserName))
			{
				CB._MarkForDelete = true;
				break;
			}
		}

		_SaveUserObjectInFile(vUsers);
		*this = _GetEmptyUsertObject();

		return true;
	}

	enum enSaveResult { svFaildEmptyObject = 0, svSucceeded = 1, svFaildAccountNumberExist = 2 };

	enSaveResult Save()
	{
		switch (_Mode)
		{
		case enMode::EmptyMode:
		{
			if (IsEmpty())
				return enSaveResult::svFaildEmptyObject;
			break;
		}
		case enMode::UpdateMode:
		{
			_Update();
			return enSaveResult::svSucceeded;
			break;
		}
		case enMode::AddNew:
		{
			if (clsUser::IsUserExist(UserName))
			{
				return enSaveResult::svFaildAccountNumberExist;
			}
			else
			{
				_AddNew();
				_Mode = enMode::UpdateMode;
				return enSaveResult::svSucceeded;;
			}
			break;
		}
		default:
		{
			break;
		}

		}

	}

	static vector <clsUser> GetUsersList()
	{

		return _LoadUsersDataFromFile();
	}

	enum enPermissionAccess
	{
		pAll = -1, ClientList = 1, pAddClient = 2, pDeleteClient = 4, pUpdateClient = 8, pFindClient = 16, pTransactions = 32, pManageUsers = 64, eCurrencyExchange=128, eLoginRegister = 256
	};
	
	bool _IsAllowAccess(enPermissionAccess Choice)
	{
		if (CheckAccessPermissions(Choice))
		{
			return true;
		}
		return false;
	}

	string ColorPermission(clsUser::enPermissionAccess Choice)
	{
		return (_IsAllowAccess(Choice)) ? GREEN : RED;

	}

	bool CheckAccessPermissions(enPermissionAccess Choice)
	{
		if (this->Permissions == enPermissionAccess::pAll)
		{
			return true;
		}
		if ((this->Permissions & Choice) == Choice)
		{
			return true;
		}
		else
		{
			return false;
		}
	}
	
	void RegisterLogIn()
	{
		string LineOfData = _PrepareLoginUserObjectToLine();
		fstream MyFile;
		MyFile.open("LoginRegister.txt", ios::out | ios::app);// mode

		if (MyFile.is_open())
		{
			MyFile << LineOfData << endl;

			MyFile.close();
		}
	}

	static vector <stLoginRegisterRecord> GetLoginRegistreList()
	{
		vector <stLoginRegisterRecord> Record;

		fstream MyFile;
		MyFile.open("LoginRegister.txt", ios::in);

		if (MyFile.is_open())
		{
			string Line;
			stLoginRegisterRecord LoginRegister;

			while (getline(MyFile, Line))
			{
				LoginRegister = _convertLoginRegisterInLineRecord(Line);
				Record.push_back(LoginRegister);
			}
			MyFile.close();
		}
		return Record;
	}
};




