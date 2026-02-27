#pragma once
#pragma warning(disable : 4996)

#include <iostream>
#include <ctime>
#include <vector>
#include <string>
#include "clsString.h";
using namespace std;

class clsDate
{
private:
	short _Day;
	short _Month;
	short _Year;
	
public:

	enum enDateCompare { Before = -1, Equal = 0, After = 1 };

	clsDate()
	{
		time_t t = time(0);
		tm* now = localtime(&t);
		_Day = now->tm_mday;
		_Month = now->tm_mon + 1;
		_Year = now->tm_year + 1900;

	}

	clsDate(string Date)
	{
		vector<string>vDate = clsString::Split(Date, "/");
		_Day = stoi(vDate[0]);
		_Month = stoi(vDate[1]);
		_Year = stoi(vDate[2]);

	}

	clsDate(short Day, short Month, short Year)
	{
		_Day = Day;
		_Month = Month;
		_Year = Year;

	}

	clsDate(short Days, short Year)
	{
		clsDate Date = DateFromDayOrderInYear(Days, Year);
		_Day = Date._Day;
		_Month = Date._Month;
		_Year = Date._Year;
			
	}

	static clsDate GetSystemDate()
	{
		time_t t = time(0);
		tm* now = localtime(&t);
		short Day, Month, Year;
		Day = now->tm_mday;
		Month = now->tm_mon + 1;
		Year = now->tm_year + 1900;

		return clsDate(Day, Month, Year);
	}

	static bool IsValidDate(clsDate Date)
	{
		if (Date._Year < 1)
			return false;

		if (Date._Month < 1 || Date._Month > 12)
			return false;

		short DayInMonth = HowDaysInMonth(Date);
		if (Date._Day < 1 || Date._Day > DayInMonth)
			return false;

		 
		return true;
	}
	bool IsValidDate()
	{
		return IsValidDate(*this);
	}

	static bool IsLeapYear(short Year)
	{
		return (Year % 4 == 0 && Year % 100 != 0) || Year % 400 == 0;
	}
	bool IsLeapYear()
	{
		return IsLeapYear(_Year);
	}



	static short HowDaysInMonth(short Month, short Year)
	{
		short DaysMonth[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
		if (Month < 1 || Month >12)
			return 0;

		return (Month == 2) ? ((IsLeapYear(Year)) ? 29 : 28) : DaysMonth[Month - 1];
	}
	short HowDaysInMonth()
	{
		return HowDaysInMonth(_Month, _Year);
	}
	static short HowDaysInMonth(clsDate Date)
	{
		return HowDaysInMonth(Date._Month, Date._Year);
	}

	static short NumberOfDaysInYear(short Year)
	{
		return (IsLeapYear(Year)) ? 366 : 365;
	}
	short NumberOfDaysInYear()
	{
		return NumberOfDaysInYear(_Year);
	}

	static int NumberOfHoursInYear(short Year)
	{
		int HoursInDay = 24 * 60 * 60;
		return (IsLeapYear(Year)) ? HoursInDay * 366 : HoursInDay * 365;
	}
	int NumberOfHoursInYear()
	{
		return NumberOfHoursInYear(_Year);
	}

	static int NumberOFMinutesInYear(short Year)
	{
		return NumberOfHoursInYear(Year) * 60;
	}
	int NumberOFMinutesInYear()
	{
		return NumberOFMinutesInYear(_Year);
	}

	static int NumberOfSecondsInYear(short Year)
	{
		return NumberOFMinutesInYear(Year) * 60;
	}
	int NumberOfSecondsInYear()
	{
		return NumberOfSecondsInYear(_Year);
	}

	static short NumberOfHoursInMonth(short Year, short Month)
	{
		short HoursInDay = 24 *3600;
		short DaysInMonth = HowDaysInMonth(Month, Year);
		return DaysInMonth*HoursInDay;
	}
	short NumberOfHoursInMonth()
	{
		return NumberOfHoursInMonth(_Year,_Month);
	}

	static int NumberOfMinutesInMonth(short Year, short Month)
	{
		return NumberOfHoursInMonth(Year,Month) * 60;
	}
	int NumberOfMinutesInYear()
	{
		return NumberOfMinutesInMonth(_Year,_Month);
	}

	static int NumberOfSecondsInMonth(short Year,short Month)
	{
		return NumberOfMinutesInMonth(Year,Month) * 60;
	}
	int NumberOfSecondsInMonth()
	{
		return NumberOfMinutesInMonth(_Year,_Month);
	}

	static short DayOfWeekOrder(short Year, short Month, short Day)
	{
		short a = (14 - Month) / 12;
		short y = Year - a;
		short m = Month + 12 * a - 2;

		return (Day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m) / 12)) % 7;
	}
	short DayOfWeekOrder()
	{
		return DayOfWeekOrder(_Year, _Month, _Day);
	}
	static short DayOfWeekOrder(clsDate Date)
	{
		return DayOfWeekOrder(Date._Year, Date._Month, Date._Day);
	}

	static bool IsLastMonth(short Month)
	{
		return Month == 12;
	}
	bool IsLastMonth()
	{
		return _Month == 12;
	}

	static bool IsLastDayInMonth(clsDate Date)
	{
		return HowDaysInMonth(Date._Month, Date._Year) == Date._Day;
	}
	bool IsLastDayInMonth()
	{
		return IsLastDayInMonth(*this);
	}

	static int CalculateMyAgeInDays(clsDate MyBirthDay)
	{
	
		return GetDifferenceDay(MyBirthDay,clsDate::GetSystemDate(), true);
	}
	static int CalculateMyAgeInHours(clsDate MyBirthDay)
	{
		return CalculateMyAgeInDays(MyBirthDay)*24;
	}
	static int CalculateMyAgeInMinutes(clsDate MyBirthDay)
	{
		return CalculateMyAgeInHours(MyBirthDay) *60;
	}
	static long long int CalculateMyAgeInSeconds(clsDate MyBirthDay)
	{
		return CalculateMyAgeInMinutes(MyBirthDay) * 60;
	}

	static clsDate AddOneDay(clsDate Date)
	{

		if (IsLastDayInMonth(Date))
		{
			if (IsLastMonth(Date._Month))
			{
				Date._Year++;
				Date._Month = 1;
				Date._Day = 1;
			}
			else
			{
				Date._Month++;
				Date._Day = 1;
			}
		}
		else
		{
			Date._Day++;
		}

		return Date;
	}
	void AddOneDay()
	{
		*this = AddOneDay(*this);
	}

	static clsDate IncreaceDateByXDays(clsDate& Date, short Days)
	{
		for (short i = 0; i < Days; i++)
		{
			Date = AddOneDay(Date);
		}
		return Date;
	}
	void IncreaceDateByXDays(short Days)
	{
		*this = IncreaceDateByXDays(*this, Days);
	}

	static clsDate IncreaceDateOneWeek(clsDate& Date)
	{
		for (short i = 0; i < 7; i++)
		{
			Date = AddOneDay(Date);
		}
		return Date;
	}
	void IncreaceDateOneWeek()
	{
		*this = IncreaceDateOneWeek(*this);
	}

	static clsDate IncreaceDateXWeeks(clsDate& Date, short Weeks)
	{
		for (short i = 0; i < Weeks; i++)
		{
			Date = IncreaceDateOneWeek(Date);
		}
		return Date;
	}
	void IncreaceDateXWeeks(short Weeks)
	{
		*this = IncreaceDateXWeeks(*this, Weeks);
	}

	static clsDate IncreaceDateOneMonth(clsDate& Date)
	{
		if (IsLastMonth(Date._Month))
		{
			Date._Month = 1;
			Date._Year++;
		}
		else
		{
			Date._Month++;
			short DayInMonth = HowDaysInMonth(Date);
			if (Date._Day > DayInMonth)
			{
				Date._Day = DayInMonth;
			}
		}

		return Date;
	}
	void IncreaceDateOneMonth()
	{
		*this = IncreaceDateOneMonth(*this);
	}

	static clsDate IncreaceDateXMonths(clsDate& Date, short Months)
	{
		for (short i = 1; i <= Months; i++)
		{
			Date = IncreaceDateOneMonth(Date);
		}
		return Date;
	}
	void IncreaceDateXMonths(short Months)
	{
		*this = IncreaceDateXMonths(*this, Months);
	}

	static clsDate IncreaceDateOneYear(clsDate& Date)
	{
		Date._Year++;
		return Date;
	}
	void IncreaceDateOneYear()
	{
		*this = IncreaceDateOneYear(*this);
	}

	static clsDate IncreaceDateXYears(clsDate& Date, short Years)
	{
		Date._Year += Years;
		return Date;
	}
	void IncreaceDateXYears(short Years)
	{
		_Year += Years;
	}

	static clsDate IncreaseDateByOneDecade(clsDate& Date)
	{
		Date._Year = Date._Year + 10;
		return Date;
	}
	void IncreaseDateByOneDecade()
	{
		_Year += 10;
	}

	static clsDate IncreaseDateByXDecades(clsDate& Date, short Decades)
	{
		Date._Year = Date._Year + (10 * Decades);
		return Date;
	}
	void IncreaseDateByXDecades(short Decades)
	{
		_Year += (10 * Decades);
	}

	static clsDate DecreaceDateByOneDay(clsDate &Date)
	{

		if (Date._Day == 1)
		{
			if (Date._Month)
			{
				Date._Year--;
				Date._Month = 12;
			}
			else
			{
				Date._Month--;
			}
			Date._Day = HowDaysInMonth(Date._Month, Date._Year);
		}
		else
		{
			Date._Day--;
		}

		return Date;
	}
	void DecreaceDateByOneDay()
	{
		*this = DecreaceDateByOneDay(*this);
	}

	static clsDate DecreaceDateByXDays(clsDate &Date, short Days)
	{
		for (short i = 0; i < Days; i++)
		{
			Date = DecreaceDateByOneDay(Date);
		}
		return Date;
	}
	void DecreaceDateByXDays(short Days)
	{
		*this = DecreaceDateByXDays(*this, Days);
	}

	static clsDate DecreaceDateOneWeek(clsDate& Date)
	{
		for (short i = 0; i < 7; i++)
		{
			Date = DecreaceDateByOneDay(Date);
		}
		return Date;
	}
	void DecreaceDateOneWeek()
	{
		*this = DecreaceDateOneWeek(*this);
	}

	static clsDate DecreaceDateXWeeks(clsDate& Date, short Weeks)
	{
		for (short i = 0; i < Weeks; i++)
		{
			Date = DecreaceDateOneWeek(Date);
		}
		return Date;
	}
	void DecreaceDateXWeeks(short Weeks)
	{
		*this = DecreaceDateXWeeks(*this, Weeks);
	}

	static clsDate DecreaceDateByOneMonth(clsDate &Date)
	{
		if (Date._Month == 1)
		{
			Date._Month = 12;
			Date._Year--;
		}
		else
		{
			Date._Month--;
			short DayInMonth = HowDaysInMonth(Date);
			if (Date._Day > DayInMonth)
			{
				Date._Day = DayInMonth;
			}
		}
		return Date;
	}
	void DecreaceDateByOneMonth()
	{
		*this = DecreaceDateByOneMonth(*this);
	}

	static clsDate DecreaceDateXMonths(clsDate &Date, short Months)
	{
		for (short i = 1; i <= Months; i++)
		{
			Date = DecreaceDateByOneMonth(Date);
		}
		return Date;
	}
	void DecreaceDateXMonths(short Months)
	{
		*this = DecreaceDateXMonths(*this, Months);
	}

	static clsDate DecreaceDateOneYear(clsDate &Date)
	{
		Date._Year--;
		return Date;
	}
	void DecreaceDateOneYear()
	{
		*this = DecreaceDateOneYear(*this);
	}

	static clsDate DecreaceDateXYears(clsDate &Date, short Years)
	{
		Date._Year -= Years;
		return Date;
	}
	void DecreaceDateXYears(short Years)
	{
		_Year -= Years;
	}

	static clsDate DecreaceDateByOneDecade(clsDate& Date)
	{
		Date._Year = Date._Year - 10;
		return Date;
	}
	void DecreaceDateByOneDecade()
	{
		_Year -= 10;
	}

	static clsDate DecreaseDateByXDecades(clsDate &Date, short Decades)
	{
		Date._Year = Date._Year - (10 * Decades);
		return Date;
	}
	void DecreaseDateByXDecades(short Decades)
	{
		_Year -= (10 * Decades);
	}

	static bool IsDate1EqualDate2(clsDate Date1, clsDate Date2)
	{
		return ((Date1._Year == Date2._Year) && (Date1._Month == Date2._Month) && (Date1._Day == Date2._Day));
	}
	bool IsDate1EqualDate2(clsDate Date2)
	{
		return IsDate1EqualDate2(*this, Date2);
	}

	static bool IsDate1BeforDate2(clsDate Date1, clsDate Date2)
	{
		return (Date1._Year < Date2._Year) ? true :
			((Date1._Year == Date2._Year) ? ((Date1._Month < Date2._Month) ? true
				: (Date1._Month == Date2._Month) ? (Date1._Day < Date2._Day) ? true : false : false) : false);
	}
	bool IsDate1BeforDate2(clsDate Date2)
	{
		return IsDate1BeforDate2(*this, Date2);
	}

	static bool IsDate1AfterDate2(clsDate Date1, clsDate Date2)
	{
		return (!IsDate1BeforDate2(Date1, Date2)) && (!IsDate1EqualDate2(Date1, Date2));
	}
	bool IsDate1AfterDate2(clsDate Date2)
	{
		return IsDate1AfterDate2(*this, Date2);
	}

	static enDateCompare CompareDates(clsDate Date1, clsDate Date2)
	{
		if (IsDate1BeforDate2(Date1, Date2))
			return enDateCompare::Before;

		if (IsDate1EqualDate2(Date1, Date2))
			return enDateCompare::Equal;

		return enDateCompare::After;
	}
	enDateCompare CompareDates(clsDate Date2)
	{
		return CompareDates(*this, Date2);
	}

	static string DayShortName(short DayOfWeekOrder)
	{
		if (DayOfWeekOrder > 6 || DayOfWeekOrder < 0)
			return "The Day of week order is False";
		string Week[7] = { "Sun","Mon","Tue","Wed","Thur","Fri","Sat" };

		return Week[DayOfWeekOrder];
	}
	static string DayShortName(clsDate Date)
	{
		return DayShortName(DayOfWeekOrder(Date));
	}
	static string DayShortName(short Day, short Month, short Year)
	{
		clsDate Date;
		Date._Day = Day;
		Date._Month = Month;
		Date._Year = Year;
		return DayShortName(Date);
	}
	string DayShortName()
	{
		return DayShortName(*this);
	}


	static string MonthShortName(short Month)
	{
		string NameOfMonth[12] = { "Jun","Feb","Mar","Apr","May","Jun","Jul","Agu","Sep","Oct","Nov","Dec" };
		return NameOfMonth[Month - 1];

	}
	static string MonthShortName(clsDate Date)
	{
		return MonthShortName(Date._Month);
	}
	string MonthShortName()
	{

		return MonthShortName(*this);

	}

	static clsDate DateFromDayOrderInYear(short DaysOrder,short Year)
	{
		clsDate Date;
		Date._Year = Year;
		Date._Month = 1;
		Date._Day = 1;

		Date = IncreaceDateByXDays(Date, DaysOrder);

		return Date;
	}
	void AddDays(short DaysOrder)
	{
		short RemainingDays = DaysOrder + DayFromBeginningYear(_Year, _Month, _Day);
		short MonthDays = 0;
		_Month = 1;
		while (true)
		{
			MonthDays = HowDaysInMonth(_Month, _Year);
			if (RemainingDays > MonthDays)
			{
				RemainingDays -= MonthDays;
				if(_Month==12)
				{
					_Month++;
					_Year++;
				}
			}
			else
			{
				_Day = RemainingDays;
				break;
			}
		}
	}

	static int DayFromBeginningYear(clsDate Date1)
	{
		int Counter = 0;
		clsDate Date2;
		Date2._Year = Date1._Year;
		Date2._Month = 1;
		Date2._Day = 1;
		while (IsDate1BeforDate2(Date1, Date2))
		{
			Counter++;
		}
		return Counter;
	}
	static int DayFromBeginningYear(short Year, short Month, short Day)
	{
		clsDate Date;
		Date._Year = Year;
		Date._Month = Month;
		Date._Day = Day;
		return DayFromBeginningYear(Date);
	}
	int DayFromBeginningYear()
	{
		return DayFromBeginningYear(*this);
	}

	static void SwapDate(clsDate& Date1, clsDate& Date2)
	{
		clsDate TempDate;
		TempDate._Year = Date1._Year;
		TempDate._Month = Date1._Month;
		TempDate._Day = Date1._Day;

		Date1._Year = Date2._Year;
		Date1._Month = Date2._Month;
		Date1._Day = Date2._Day;

		Date2._Year = TempDate._Year;
		Date2._Month = TempDate._Month;
		Date2._Day = TempDate._Day;

	}
	void SwapDate(clsDate& Date2)
	{
		SwapDate(*this, Date2);
	}

	static int GetDifferenceDay(clsDate Date1, clsDate Date2, bool IsCurrentDayIncluding = false)
	{
		int Counter = 0;
		int SwapFalgValue = 1;
		if (IsDate1AfterDate2(Date1, Date2))
		{
			SwapFalgValue = -1;
			SwapDate(Date1, Date2);
		}

		while (IsDate1BeforDate2(Date1, Date2))
		{
			Counter++;
			Date1 = AddOneDay(Date1);
		}

		return (IsCurrentDayIncluding) ? ++Counter * SwapFalgValue : Counter * SwapFalgValue;

	}
	int GetDifferenceDay(clsDate Date2, bool IsCurrentDayIncluding = false)
	{
		GetDifferenceDay(*this, Date2, IsCurrentDayIncluding);
	}

	short DaysUntilEndOfWeek(clsDate Date)
	{
		return 6 - DayOfWeekOrder(Date);
	}

	static short DaysUntilEndOfMonth(clsDate Date)
	{
		clsDate Date2;
		Date2._Year = Date._Year;
		Date2._Month = Date._Month;
		Date2._Day = HowDaysInMonth(Date2);

		return GetDifferenceDay(Date, Date2);
	}
	short DaysUntilEndOfMonth()
	{
		return DaysUntilEndOfMonth(*this);
	}

	static short DaysUntilEndOfYear(clsDate Date)
	{
		clsDate DaysInMonth;
		DaysInMonth._Year = Date._Year;
		DaysInMonth._Month = 12;
		DaysInMonth._Day = 31;

		return GetDifferenceDay(Date, DaysInMonth, true);
	}
	short DaysUntilEndOfYear()
	{
		return DaysUntilEndOfYear(*this);
	}

	static bool IsEndOfWeek(clsDate Date)
	{
		return (DayOfWeekOrder(Date) == 6) ? true : false;
	}
	bool IsEndOfWeek()
	{
		return IsEndOfWeek(*this);
	}

	static bool IsWeekend(clsDate Date)
	{
		return (DayOfWeekOrder(Date) == 4 || DayOfWeekOrder(Date) == 5);
	}
	bool IsWeekend()
	{
		return IsWeekend(*this);
	}

	static bool IsBusinessDay(clsDate Date)
	{
		return !IsWeekend(Date);
	}
	bool IsBusinessDay()
	{
		return IsBusinessDay(*this);
	}

	static short CalculateVacationDays(clsDate Date1, clsDate Date2)
	{
		short Vacation = 0;

		while (IsDate1BeforDate2(Date1, Date2))
		{
			if (IsBusinessDay(Date1))
			{
				Vacation++;
			}
			Date1 = AddOneDay(Date1);
		}

		return Vacation;
	}
	short CalculateVacationDays(clsDate Date2)
	{
		return CalculateVacationDays(*this, Date2);
	}

	static clsDate CalculateVacationReturnDate(clsDate DateFrom, short VacationDays)
	{
		short Days = VacationDays;

		for (short i = 0; i < Days; i++)
		{

			if (!IsWeekend(DateFrom))
			{
				Days++;
			}
			DateFrom = AddOneDay(DateFrom);

		}
		while (IsWeekend(DateFrom))
		{
			DateFrom = AddOneDay(DateFrom);
		}

		return DateFrom;
	}
	clsDate CalculateVacationReturnDate(short VacationDays)
	{
		return CalculateVacationReturnDate(*this, VacationDays);
	}

	static void PrintMonthCalendar(clsDate Date)
	{
		if(IsValidDate(Date))
		{
			short Days = HowDaysInMonth(Date);
			short StartWeek = DayOfWeekOrder(Date);
			printf("\n  _________________%s_______________\n", MonthShortName(Date).c_str());
			cout << "  Sun  Mon  Tue  Wed  Thu  Fri  Sat\n";
			for (short i = 1; i <= StartWeek; i++)
			{
				printf("     ");
			}

			short D = StartWeek;
			for (short i = 1; i <= Days; i++)
			{
				printf("%5d", i);
				D++;

				if (D == 7)
				{
					D = 0;
					cout << "\n";
				}

			}

			cout << "\n  __________________________________\n";
		}

		else
			cout << "Invalid date! Enter a New Date.\n";
	}
	void PrintMonthCalendar()
	{
		PrintMonthCalendar(*this);
	}
	static void PrintMonthCalendar(short Month,short Year)
	{
		clsDate Date;
		Date._Day = 1;
		Date._Month = Month;
		Date._Year = Year;
		PrintMonthCalendar(Date);
	}

	static void PrintYearCalendar(clsDate Date)
	{
		if (IsValidDate(Date))
		{
			printf ("\t   Calender Of %d",Date._Year);
			for (short i = 1; i <= 12; i++)
			{

				PrintMonthCalendar(i, Date._Year);
				cout << endl;

			}
		}
		else
		{
			cout << "Invalid date! Enter a New Date.\n";
		}

	}
	void PrintYearCalendar()
	{
		PrintYearCalendar(*this);
	}
	void PrintYearCalendar(short Year) 
	{
		clsDate Date;
		Date._Day = 1; 
		Date._Month = 1;  
		Date._Year = Year; 
		PrintYearCalendar(Date);
	}

    static string DateToString(clsDate Date)
	{
		if (!IsValidDate(Date))
			return "Wrong Date";
		return  to_string(Date._Day) + "/" + to_string(Date._Month) + "/"+ to_string(Date._Year);
	}
	string DateToString()
	{
		return  DateToString(*this);
	}


	void Print()
	{
		if (IsValidDate(*this))
		{
			cout << DateToString(*this) << endl;
		}
		else
			cout << "Invalid date! Enter a New Date.\n";
	}
	static string _GetSystemDateTimeString()
	{
		
		time_t t = time(0);
		tm* now = localtime(&t);
		short Year = now->tm_year + 1900;
		short Month = now->tm_mon + 1;
		short Day = now->tm_mday;
		short Hour = now->tm_hour;
		short Minutes = now->tm_min + 1;
		short Seconds = now->tm_sec;

		return (to_string(Day) + " / " + to_string(Month) + " / " + to_string(Year) + " - " + to_string(Hour) + ":" + to_string(Minutes) + ":" + to_string(Seconds));
	}
	
};
