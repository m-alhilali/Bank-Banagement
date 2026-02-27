#pragma once
#include <iostream>
#include <iomanip>
#include <vector>
#include "clsScreen.h";
#include "clsCurrency.h";
#include "MyColor.h";
using namespace std;
class clsShowCurrenciesList: protected clsScreen 
{
private:
	static void _PrintCurrenciesrecord(clsCurrency currency)

	{
		cout <<YELLOW<<"\t| "<<RESET << setw(35) << left << currency.Country();
		cout <<YELLOW<<"| "<<RESET << setw(8) << left << currency.CurrencyCode();
		cout <<YELLOW<<"| "<<RESET << setw(42) << left << currency.CurrencyName();
		cout <<YELLOW<<"| "<<RESET <<GREEN <<setw(12) << left << currency.Rate()<<RESET;

	}

public:
	static void ShowCurennciesList()
	{
		vector<clsCurrency> vCurrencies = clsCurrency::GetCurrencyList();
		string Title = "\tCurrencies List";
		string SubTitle = "\t("+ to_string(vCurrencies.size())+") Currencies";
		clsScreen::_DrawScreenHeader(Title,SubTitle);
		cout <<YELLOW<< "\t___________________________________________________________";
		cout << "____________________________________________"<<RESET << endl;

		cout << "\n";
		cout <<YELLOW <<"\t| " <<RESET<< setw(35) << left << "Country";
		cout <<YELLOW <<"| "<<RESET << setw(8) << left << "Code";
		cout <<YELLOW <<"| "<<RESET << setw(42) << left << "Currncy Name";
		cout <<YELLOW <<"| "<<RESET << setw(12) << left <<" Rate/($1)" ;
		

		cout << endl;

		cout << YELLOW << "\t___________________________________________________________";
		cout << "____________________________________________" << RESET << endl;

		cout << "\n";
		if (vCurrencies.size() == 0)
		{
			cout << "\t\t\t\t\tNo Currency availibls In The System\n";
		}
		else
		{
			for (clsCurrency& C : vCurrencies)
			{
				_PrintCurrenciesrecord(C);
				cout << endl;
			}
		}

		cout << YELLOW << "\t___________________________________________________________";
		cout << "____________________________________________" << RESET << endl;



	}


};

