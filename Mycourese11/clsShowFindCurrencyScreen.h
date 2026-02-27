#pragma once
#include <iostream>
#include <iomanip>
#include <vector>
#include "clsScreen.h";
#include "clsInputValidate.h";
#include "clsCurrency.h";
#include "MyColor.h";
class clsShowFindCurrencyScreen:protected clsScreen
{

	static short _ReadTypCurrencyCodeOrCountry()
	{
		short Choice =0;
		cout << "\nFind By: [1] Code or [2] Country ? ";
		Choice = clsInputValidate<int>::ReadNumberBetween(1, 2, "\nFind By: [1] Code or [2] Country ? ");
		return Choice;
	}

	static void _PrintCurrenciesrecord(clsCurrency Currency)
	{
		
		cout << "\n\t   Currency Card";
		cout << "\n______________________________________\n";
		cout << "\nCountry    : "<< Currency.Country();
		cout << "\nCode       : " << Currency.CurrencyCode();
		cout << "\nCur.Name   : " << Currency.CurrencyName();
		cout << "\nRate(" << GREEN << "1$" << RESET << ") = : " << GREEN << Currency.Rate()<<RESET;
		cout << "\n______________________________________\n";


	}

	static void _ShowResult(clsCurrency Currency)
	{
		if (Currency.IsEmpty())
		{
			cout << "\nCurrency does not find :-(\n";
		}
		else
		{
			cout << "\nCurrency find :-)\n";
			_PrintCurrenciesrecord(Currency);
		}
	}

public:
	static void ShowFindCurrncyScreen()
	{
		clsScreen::_DrawScreenHeader("\tFind Currency Screen");

		short Choice = _ReadTypCurrencyCodeOrCountry();
		string CodeOrCountryTOFind = "";

		if (Choice == 1)
		{
			cout << "\nPlease enter CurrencyCode : ";
			CodeOrCountryTOFind = clsInputValidate<string>::ReadString();
			clsCurrency Currency = Currency.FindByCode(CodeOrCountryTOFind);
			_ShowResult(Currency);

		}
			
		else
		{
			cout << "\nPlease enter Country : ";
			CodeOrCountryTOFind = clsInputValidate<string>::ReadString();
			clsCurrency Currency = Currency.FindByCountry(CodeOrCountryTOFind);
			_ShowResult(Currency);

		}

		

		
		
		
	}
};

