#pragma once
#include <iostream>
#include <iomanip>
#include "clsScreen.h";
#include "Global.h";
#include "clsShowCurrenciesList.h";
#include "clsShowFindCurrencyScreen.h";
#include "clsShowUpdateCurrencyRate.h";
#include "clsShowCurrencyCalculatorScreen.h";
#include "MyColor.h";

using namespace std;
class clsShowCurrencyExchangeScreen: protected clsScreen
{
private:
	enum enCurrencyExchangeMenueOption
	{
		eShowListCurrencies = 1, eFindCurrency = 2, eUpdateRate = 3,
		eCurrencyCalculator = 4, eMainMenue = 5
	};

	static void _GoBackToCurrencyMenue()
	{
		cout << "\nPress any key to back Main Menue...";
		system("pause>0");
		ShowCurrencyExcchangeScreen();
	}

	static void _ShowCurrencyList()
	{
		clsShowCurrenciesList::ShowCurennciesList();
	}

	static void _UpdateRate()
	{
		clsShowUpdateCurrencyRate::ShowUpdateCurrncyScreen();
	}

	static void _FindCurrency()
	{
		clsShowFindCurrencyScreen::ShowFindCurrncyScreen();
	}

	static void _CurrencyCalculator()
	{
		clsShowCurrencyCalculatorScreen::ShowCurrencyCalculatorScreen();
	}

	static short _ReadCurrencyExchangeMainMenueOption()
	{
		int Number = 0;
		cout << setw(35) << "" << "Please Choice What Do you want to do [1-5] : ";
		Number = clsInputValidate<int>::ReadNumberBetween(1, 5, "Invalid Choice, try again from 1 to 5 : ");
		return Number;
	}

	static void _PerFromCurrencyExchangeMenueOption(enCurrencyExchangeMenueOption MainMenueOption)
	{
		switch (MainMenueOption)
		{
		case enCurrencyExchangeMenueOption::eShowListCurrencies:
		{
			system("cls");
			_ShowCurrencyList();
			_GoBackToCurrencyMenue();
			break;
		}
		case enCurrencyExchangeMenueOption::eUpdateRate:
		{
			system("cls");
			_UpdateRate();
			_GoBackToCurrencyMenue();
			break;
		}
		case enCurrencyExchangeMenueOption::eFindCurrency:
		{
			system("cls");
			_FindCurrency();
			_GoBackToCurrencyMenue();
			break;
		}
		case enCurrencyExchangeMenueOption::eCurrencyCalculator:
		{
			system("cls");
			_CurrencyCalculator();
			_GoBackToCurrencyMenue();
			break;
		}
		case enCurrencyExchangeMenueOption::eMainMenue:
		{
			system("cls");
			break;
		}
		default:
		{
			break;
		}
		}
	}
public:
	static void ShowCurrencyExcchangeScreen()
	{
		if (!clsScreen::CheckAccessRights(clsUser::enPermissionAccess::pDeleteClient))
		{
			return;
		}
		system("cls");
		clsScreen::_DrawScreenHeader("Currency Exchange Main Screen");
		cout << setw(34) << left << "" << YELLOW<<"================================================="<<RESET<<"\n";
		cout << setw(35) << left << "" << "\t   Currency Exchange Menue\n";
		cout << setw(34) << left << "" << YELLOW << "=================================================" << RESET << "\n";
		cout << setw(35) << left << "" << "   [1] List Currencies.\n";
		cout << setw(35) << left << "" << "   [2] Find Currency.\n";
		cout << setw(35) << left << "" << "   [3] Update Rate.\n";
		cout << setw(35) << left << "" << "   [4] Currency Calculator.\n";
		cout << setw(35) << left << "" << "   [5] Main Menue.\n";
		cout << setw(34) << left << "" << YELLOW << "=================================================" << RESET << "\n";
		_PerFromCurrencyExchangeMenueOption(enCurrencyExchangeMenueOption(_ReadCurrencyExchangeMainMenueOption()));
	}
};

