#pragma once
#include <iostream>
#include <string>
#include "clsDate.h";

using namespace std;


template <class T>

class clsInputValidate
{
public:

	static bool isNumberBetween(const T &Number,const T& From,const T& To)
	{
		if (Number >= From && Number <= To)
			return true;
		return false;
	}
	//static bool isNumberBetween(const short& Number, const short& From, const short& To)
	//{
	//	if (Number >= From && Number <= To)
	//		return true;
	//	
	//	return false;
	//}
	//static bool isNumberBetween(const float& Number, const float& From, const float& To)
	//{
	//	if (Number >= From && Number <= To)
	//		return true;
	//	return false;
	//}
	//static bool isNumberBetween(const double &Number,const double &From, const double &To)
	//{
	//	if (Number >= From && Number <= To)
	//		return true;
	//	return false;
	//}

	static bool isDateBetween(const clsDate &Date,const clsDate &DateFrom,const clsDate &DateTo)
	{
		if (clsDate::IsDate1AfterDate2(Date, DateFrom)||clsDate::IsDate1EqualDate2(Date, DateFrom) &&
			clsDate::IsDate1BeforDate2(Date, DateTo) ||clsDate::IsDate1EqualDate2(Date, DateTo))
		{
			return true;
		}

		if (clsDate::IsDate1AfterDate2(Date,DateTo ) || clsDate::IsDate1EqualDate2(Date, DateTo) &&
			clsDate::IsDate1BeforDate2(Date,DateFrom ) || clsDate::IsDate1EqualDate2(Date, DateFrom))
		{
			return true;
		}
		return false;
	}

	static bool IsValidDate(clsDate Date)
	{
		return clsDate::IsValidDate(Date);
	}

	static T ReadNumber(string ErrorMessage = "\nInvalid Number ,Enter Number Again :\n")
	{
		T Number ;
		
		while (!(cin >> Number))
		{
			cin.clear();
			cin.ignore(std::numeric_limits<::streamsize>::max(), '\n');
			cout << ErrorMessage;
		}

		return Number;
	}
	//static float ReadFtNumber(string ErrorMessage = "\nInvalid Number ,Enter Number Again :\n")
	//{
	//	
	//	float Number = 0.0;
	//	while (!(cin >> Number))
	//	{
	//		cin.clear();
	//		cin.ignore(std::numeric_limits<::streamsize>::max(), '\n');
	//		cout << ErrorMessage;
	//	}
	//
	//	return Number;
	//}
	// 
	//static double ReadDbNumber(string ErrorMessage = "\nInvalid Number ,Enter Number Again :\n")
	//{
	//	double Number = 0.0;
	//	while (!(cin >> Number))
	//	{
	//		cin.clear();
	//		cin.ignore(std::numeric_limits<::streamsize>::max(), '\n');
	//		cout << ErrorMessage;
	//
	//	}
	//
	//	return Number;
	//}

	static T ReadNumberBetween(const T &From,const T & To,string ErrorMessage = "\nNumber is not within range try again:\n")
	{
		T Number =ReadNumber();
		while (!(isNumberBetween(Number,From,To)))
		{
			cout << ErrorMessage;
			Number=ReadNumber();
		}

		return Number;
	}

	/*static double ReadDbNumberBetween(const double& From, const double& To, string ErrorMessage = "\nNumber is not within range try again:\n")
	{
		double Number = ReadDbNumber();
		while (!(isNumberBetween(Number, From, To)))
		{
			cout << ErrorMessage;
			Number = ReadDbNumber();

		}

		return Number;
	}

	static float ReadFtNumberBetween(const float& From, const float& To, string ErrorMessage = "\nNumber is not within range try again:\n")
	{
		float Number = ReadFtNumber();
		while (!(isNumberBetween(Number, From, To)))
		{
			cout << ErrorMessage;
			Number= ReadFtNumber();
		}

		return Number;
	}*/

	static T ReadString()
	{
		T S1 = "";
		getline(cin >>ws, S1);
		return S1;
	}


	 
};
