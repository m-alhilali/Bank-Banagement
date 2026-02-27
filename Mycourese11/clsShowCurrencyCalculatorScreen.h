#pragma once
#include <iostream>
#include <iomanip>
#include <vector>
#include "clsScreen.h";
#include "clsInputValidate.h";
#include "clsCurrency.h";
#include "MyColor.h";
class clsShowCurrencyCalculatorScreen :protected clsScreen
{
	static float _ReadAmount()
	{
		cout << "\nEnter Currency Amount ? ";
		float Amount = clsInputValidate<float>::ReadNumber();
		return Amount;
	}
	static void _PrintCurrencyCard(clsCurrency Currency,string Text)
	{
		cout << Text;
		cout << "\n______________________________________\n";
		cout << "\nCountry    : " << Currency.Country();
		cout << "\nCode       : " << Currency.CurrencyCode();
		cout << "\nCur.Name   : " << Currency.CurrencyName();
		cout << "\nRate(" << GREEN << "1$"<<RESET<<") = : "<<GREEN<< Currency.Rate()<<RESET;
		cout << "\n______________________________________\n";
	}
	static void _PrintCurrenciesResault(clsCurrency Currency1,clsCurrency Currency2,float Amount)
	{
		if (Currency2.CurrencyCode() == Currency1.CurrencyCode())
		{
			cout << "\nYou Cann't Calculator The Same Currency.\n";
			return;
		}

		if(Currency1.CurrencyCode() != "USD")
		{
			_PrintCurrencyCard(Currency1, "\nConvert From : ");

			float AmountInUSD = Currency1.ConvertToUSD(Amount);
			cout <<" " << GREEN << Amount << RESET << " " << Currency1.CurrencyCode() << " = " << GREEN << AmountInUSD << RESET << " USD" << endl;
		}

		if (Currency2.CurrencyCode() == "USD")
		{
			return;
		}

		cout << "\nConvert USD to :";
		_PrintCurrencyCard(Currency2, "To");

		float AmountInAthoerCurrency = Currency1.ConvertToAnotherCurrency(Amount, Currency2);

		cout <<" " << GREEN << Amount << RESET << " " << Currency1.CurrencyCode() << " = " << GREEN << AmountInAthoerCurrency << RESET << " " << Currency2.CurrencyCode() << endl;


	}

	static clsCurrency _GetCurrency(string Text)
	{
		cout << Text;
		string CurrencyCode = clsInputValidate<string>::ReadString();

		while (!clsCurrency::IsCurrencyExist(CurrencyCode))
		{
			cout << "\nCurrency 1 does not found Please enter another on : ";
			CurrencyCode = clsInputValidate<string>::ReadString();
		}

		clsCurrency Currency = Currency.FindByCode(CurrencyCode);

		return Currency;
		
	}
public:
	static void ShowCurrencyCalculatorScreen()
	{

		char Answer = 'y';
		while(toupper(Answer)=='Y')
		{
			system("cls");
			clsScreen::_DrawScreenHeader("  Currency Calculator Screen");

			clsCurrency CurrencyFrom = _GetCurrency("\nPlease enter Currency1 Code : ");
			clsCurrency CurrencyTo = _GetCurrency("\nPlease enter Currency2 Code : ");
			
			float Amount = _ReadAmount();
			_PrintCurrenciesResault(CurrencyFrom,CurrencyTo,Amount);

			cout << "\nDo you want to perform another calculation ? y/n ?";
			cin >> Answer;
		}
	}
};


