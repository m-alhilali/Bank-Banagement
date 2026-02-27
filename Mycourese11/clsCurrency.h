#pragma once
#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include "clsString.h";


using namespace std;

class clsCurrency
{
private:
	enum enMode {eEmptyMode=0,eUpdateMode=1};

	enMode _Mode;
	string _CurrencyCode;
	string _Country;
	string _CurrencyName;
	float  _Rate;

	static clsCurrency _ConvertLineDataToCurrencyRecord(string Line, string Separater = "#//#")
	{
		vector <string> vCurrency = clsString::Split(Line, Separater);
		return clsCurrency(vCurrency[0], vCurrency[1], vCurrency[2], stof(vCurrency[3]),enMode::eUpdateMode);

	}

	static string _ConvertDataCurrencyRecordToLine(clsCurrency CurrencyRecord, string Separater = "#//#")
	{
		string CurrencyLine = "";
		CurrencyLine += CurrencyRecord.Country() + Separater;
		CurrencyLine += CurrencyRecord.CurrencyCode() + Separater;
		CurrencyLine += CurrencyRecord.CurrencyName() + Separater;
		CurrencyLine += to_string(CurrencyRecord.Rate());

		return CurrencyLine;
	;
	}

	static clsCurrency _GetEmptyCurrencyRecord()
	{
		return clsCurrency("", "","",0, enMode::eEmptyMode);

	}

	void _SaveUpdate(vector<clsCurrency> _vCurrency)
	{
		fstream MyFile;
		MyFile.open("Currencies.txt", ios::out);
		if (MyFile.is_open())
		{
			string Line;
			for (clsCurrency& C : _vCurrency)
			{
				Line = _ConvertDataCurrencyRecordToLine(C);
				MyFile << Line << endl;
			}

			MyFile.close();
		}
	}
	
	static vector <clsCurrency> _LoadAllCurrencyList()
	{
		vector <clsCurrency> vCurreny;
		fstream MyFile;
		MyFile.open("Currencies.txt", ios::in);
		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				clsCurrency CurrencyRecord = _ConvertLineDataToCurrencyRecord(Line);
				vCurreny.push_back(CurrencyRecord);
			}
			MyFile.close();
		}
		return vCurreny;
	}

	void _Update()
	{
		vector<clsCurrency> _vCurrency = _LoadAllCurrencyList();
		for (clsCurrency& C : _vCurrency)
		{
			if (C.CurrencyCode() == CurrencyCode())
			{
				C = *this;
			}
			break;
		}
		_SaveUpdate(_vCurrency);

	}

public:
	clsCurrency(string Country, string CurrenyCode, string currenyName, float Rate,enMode Mode)
	{
		_Country = Country;
		_CurrencyCode=CurrenyCode;
		_CurrencyName = currenyName;
		_Rate = Rate;
		_Mode = Mode;
	}

	string CurrencyCode()
	{
		return _CurrencyCode;
	}
	string CurrencyName()
	{
		return _CurrencyName;
	}
	string Country()
	{
		return _Country;
	}
	float Rate()
	{
		return _Rate;
	}

	bool IsEmpty()
	{
		return this->_Mode == enMode::eEmptyMode;
	}

	void UpdateRate(float NewRate)
	{
		_Rate = NewRate;
		_Update();

	}

	static clsCurrency FindByCountry(string Country)
	{
		Country = clsString::UpperAllString(Country);

		fstream MyFile;
		MyFile.open("Currencies.txt", ios::in);

		if (MyFile.is_open())
		{
			string Line;

			while (getline(MyFile, Line))
			{
				clsCurrency CurrencyRecord = _ConvertLineDataToCurrencyRecord(Line);

				if (Country == clsString::UpperAllString(CurrencyRecord._Country))
				{
					MyFile.close();
					return CurrencyRecord;
				}
			}
			MyFile.close();
		}

		return _GetEmptyCurrencyRecord();
	}

	static clsCurrency FindByCode(string CurrencyCode)
	{
		CurrencyCode= clsString::UpperAllString(CurrencyCode);
		fstream MyFile;

		MyFile.open("Currencies.txt", ios::in);

		if (MyFile.is_open())
		{
			string Line;

			while (getline(MyFile, Line))
			{
				clsCurrency CurrencyRecord = _ConvertLineDataToCurrencyRecord(Line);

				if (CurrencyCode == clsString::UpperAllString(CurrencyRecord._CurrencyCode))
				{
					MyFile.close();
					return CurrencyRecord;
				}
			}
			MyFile.close();
		}

		return _GetEmptyCurrencyRecord();
	}

	static bool IsCurrencyExist(string CurrencyCode)
	{
		clsCurrency C1 = clsCurrency::FindByCode(CurrencyCode);
		return (!C1.IsEmpty());
	}

	static vector <clsCurrency> GetCurrencyList()
	{
		vector <clsCurrency> VCurrencyList = _LoadAllCurrencyList();
		return VCurrencyList;
	}

	float ConvertToUSD(float Amount)
	{
		return(float)(Amount/ Rate()) ;
	}
	float ConvertUSDtoAnother(float Amount)
	{
		return(float)(Amount * Rate()) ;
	}
	float ConvertToAnotherCurrency(float Amount,clsCurrency Currency2)
	{
		float AmountInUSD = ConvertToUSD(Amount);

		if (Currency2.CurrencyCode() == "USD")
		{
			return (AmountInUSD);
		}

		return (float)(AmountInUSD * Currency2.Rate());
	}


};

