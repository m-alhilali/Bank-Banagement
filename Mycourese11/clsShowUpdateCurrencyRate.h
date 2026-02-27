#pragma once
#include <iostream>
#include <iomanip>
#include <vector>
#include "clsScreen.h";
#include "clsInputValidate.h";
#include "clsCurrency.h";
#include "MyColor.h";
class clsShowUpdateCurrencyRate :protected clsScreen
{

	static void _PrintCurrenciesrecord(clsCurrency Currency)
	{

		cout << "\n\t   Currency Card";
		cout << "\n______________________________________\n";
		cout << "\nCountry    : " << Currency.Country();
		cout << "\nCode       : " << Currency.CurrencyCode();
		cout << "\nCur.Name   : " << Currency.CurrencyName();
		cout << "\nRate(" << GREEN << "1$" << RESET << ") = : " << GREEN << Currency.Rate()<<RESET;
		cout << "\n______________________________________\n";


	}

	static bool _UpdateRate(clsCurrency& Currency)
	{
		char Answer = 'n';
		cout << "\nAre you sure you want to update the rate of this currency ? ";
		cin >> Answer;
		if (toupper(Answer) == 'Y')
		{
			float NewRate;
			cout << "\n_________________________\n";
			cout << "\nEnter New Rate : ";
			NewRate = clsInputValidate<float>::ReadNumber();
			Currency.UpdateRate(NewRate);
			cout << "\nCurrency Rate Update Successfully. \n";
			return true;
		}
		return false;
	}
public:
	static void ShowUpdateCurrncyScreen()
	{
		clsScreen::_DrawScreenHeader("  Update Currency Rate Screen");

		cout << "\nPlease enter CurrencyCode : ";
		string CurrencyCode = clsInputValidate<string>::ReadString();

		while (!clsCurrency::IsCurrencyExist(CurrencyCode))
		{
			cout << "\nCurrency does not found Please enter another on : ";
			CurrencyCode = clsInputValidate<string>::ReadString();
		}

		clsCurrency Currency = Currency.FindByCode(CurrencyCode);
		_PrintCurrenciesrecord(Currency);

		
		if(_UpdateRate(Currency))
		{
			_UpdateRate(Currency);
			_PrintCurrenciesrecord(Currency);
		}
		else
		{
			cout << "\nThe Operator was canceled :-( \n";
		}
		




	}
};

