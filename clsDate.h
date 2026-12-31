#pragma once

#include <iostream>
#include <cctype>
#include <vector>
#include <string>
#include <ctime>
#include "ClsString.h"
using namespace std;

class clsDate
{
private:
	unsigned short Day;
	unsigned short Month;
	int Year;

public:
	// Constructors
	clsDate()
	{
		*this = GetSystemDate();
	}

	clsDate(string ddmmyy)
	{
		vector<string> vDate = clsString::FillvectorsWithStringWords(ddmmyy, "/");
		if (vDate.size() >= 3)
		{
			this->Day = stoi(vDate[0]);
			this->Month = stoi(vDate[1]);
			this->Year = stoi(vDate[2]);
		}
	}

	clsDate(short Day, short Month, int Year)
	{
		this->Day = Day;
		this->Month = Month;
		this->Year = Year;
	}

	clsDate(short DayFromBegginingOfYear, short Year)
	{
		*this = ConvertNumberOfDaysToDate(Year, DayFromBegginingOfYear);
	}

	// Getters and Setters
	void SetDay(unsigned short Day) { this->Day = Day; }
	unsigned short GetDay() const { return Day; }

	void SetMonth(unsigned short Month) { this->Month = Month; }
	unsigned short GetMonth() const { return Month; }

	void SetYear(int Year) { this->Year = Year; }
	int GetYear() const { return Year; }

	// Year/Month Calculation Utilities
	static bool IsLeapYear(clsDate Date)
	{
		return ((Date.Year % 4 == 0 && Date.Year % 100 != 0) || (Date.Year % 400 == 0));
	}
	bool IsLeapYear() const
	{
		return clsDate::IsLeapYear(*this);
	}

	static short CalcDaysInYear(clsDate Date)
	{
		return IsLeapYear(Date) ? 366 : 365;
	}
	short CalcDaysInYear() const
	{
		return clsDate::CalcDaysInYear(*this);
	}

	static short CalcHoursInYear(clsDate Date)
	{
		return 24 * CalcDaysInYear(Date);
	}
	short CalcHoursInYear() const
	{
		return clsDate::CalcHoursInYear(*this);
	}

	static int CalcMinsInYear(clsDate Date)
	{
		return 60 * CalcHoursInYear(Date);
	}
	int CalcMinsInYear() const
	{
		return clsDate::CalcMinsInYear(*this);
	}

	static int CalcSecsInYear(clsDate Date)
	{
		return 60 * CalcMinsInYear(Date);
	}
	int CalcSecsInYear() const
	{
		return clsDate::CalcSecsInYear(*this);
	}

	static void PrintDaysHoursMinsSecsInYear(clsDate Date)
	{
		cout << "\nNumber of Days in Year [" << Date.Year << "] is " << CalcDaysInYear(Date);
		cout << "\nNumber of Hours in Year [" << Date.Year << "] is " << CalcHoursInYear(Date);
		cout << "\nNumber of Minutes in Year [" << Date.Year << "] is " << CalcMinsInYear(Date);
		cout << "\nNumber of Seconds in Year [" << Date.Year << "] is " << CalcSecsInYear(Date) << "\n";
	}
	void PrintDaysHoursMinsSecsInYear() const
	{
		clsDate::PrintDaysHoursMinsSecsInYear(*this);
	}

	static short CalcDaysInMonth(clsDate Date)
	{
		if (Date.Month < 1 || Date.Month > 12)
			return 0;
		short arrMonthsDays[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
		return (Date.Month == 2) ? (IsLeapYear(Date) ? 29 : 28) : arrMonthsDays[Date.Month - 1];
	}
	short CalcDaysInMonth() const
	{
		return clsDate::CalcDaysInMonth(*this);
	}

	static short CalcHoursInMonth(clsDate Date)
	{
		return 24 * CalcDaysInMonth(Date);
	}
	short CalcHoursInMonth() const
	{
		return clsDate::CalcHoursInMonth(*this);
	}

	static int CalcMinsInMonth(clsDate Date)
	{
		return 60 * CalcHoursInMonth(Date);
	}
	int CalcMinsInMonth() const
	{
		return clsDate::CalcMinsInMonth(*this);
	}

	static int CalcSecsInMonth(clsDate Date)
	{
		return 60 * CalcMinsInMonth(Date);
	}
	int CalcSecsInMonth() const
	{
		return clsDate::CalcSecsInMonth(*this);
	}

	static void PrintDaysHoursMinsSecsInMonth(clsDate Date)
	{
		cout << "\nNumber of Days in Month [" << Date.Month << "] is " << CalcDaysInMonth(Date);
		cout << "\nNumber of Hours in Month [" << Date.Month << "] is " << CalcHoursInMonth(Date);
		cout << "\nNumber of Minutes in Month [" << Date.Month << "] is " << CalcMinsInMonth(Date);
		cout << "\nNumber of Seconds in Month [" << Date.Month << "] is " << CalcSecsInMonth(Date) << "\n";
	}
	void PrintDaysHoursMinsSecsInMonth() const
	{
		clsDate::PrintDaysHoursMinsSecsInMonth(*this);
	}

	// Day/Date Formatting & Printing
	static short DayOrderInWeek(clsDate Date)
	{
		short a = (14 - Date.Month) / 12;
		short y = Date.Year - a;
		short m = Date.Month + 12 * a - 2;
		return (Date.Day + y + (y / 4) - (y / 100) + (y / 400) + (31 * m / 12)) % 7;
	}
	short DayOrderInWeek() const
	{
		return clsDate::DayOrderInWeek(*this);
	}

	static string GetDayName(short dayOrder)
	{
		string Days[7] = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};
		return (dayOrder >= 0 && dayOrder < 7) ? Days[dayOrder] : "";
	}

	static string GetMonthName(short month)
	{
		string months[12] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sept", "Oct", "Nov", "Dec"};
		return (month >= 1 && month <= 12) ? months[month - 1] : "";
	}
	string GetMonthName() const
	{
		return GetMonthName(this->Month);
	}

	static string StrDate(clsDate Date, string Delim = "/")
	{
		return to_string(Date.Day) + Delim + to_string(Date.Month) + Delim + to_string(Date.Year);
	}
	string StrDate(string Delim = "/") const
	{
		return clsDate::StrDate(*this, Delim);
	}

	static void PrintDayOrderAndName(clsDate Date)
	{
		short DayOrder = DayOrderInWeek(Date);
		cout << "Date: " << StrDate(Date) << "\n";
		cout << "Day Order: " << DayOrder + 1 << endl;
		cout << "Day Name : " << GetDayName(DayOrder) << "\n";
	}
	void PrintDayOrderAndName() const
	{
		clsDate::PrintDayOrderAndName(*this);
	}

	static void PrintMonthCalander(clsDate Date)
	{
		Date.Day = 1;
		printf("___________________%s___________________\n", GetMonthName(Date.Month).c_str());
		short current = DayOrderInWeek(Date);

		for (short i = 0; i < 7; i++)
		{
			cout << "  " << GetDayName(i);
		}
		cout << endl;

		for (short j = 0; j < current; j++)
		{
			printf("     ");
		}

		short Days = CalcDaysInMonth(Date);
		for (short i = 1; i <= Days; i++)
		{
			printf("%5d", i);
			if (++current == 7)
			{
				current = 0;
				cout << "\n";
			}
		}
		cout << "\n";
	}
	void PrintMonthCalander() const
	{
		clsDate::PrintMonthCalander(*this);
	}

	static void PrintYearCalander(clsDate Date)
	{
		cout << "-----------------------------------\n";
		cout << "|         " << Date.Year << " - Calendar         |\n";
		cout << "-----------------------------------\n";
		for (short i = 1; i <= 12; i++)
		{
			Date.Month = i;
			PrintMonthCalander(Date);
			cout << "\n";
		}
	}

	// Days Accumulation & Conversions
	static short DaysFromBegginingOfYear(clsDate Date)
	{
		short TotalDays = 0;
		for (short i = 1; i < Date.Month; i++)
		{
			clsDate TempDate = Date;
			TempDate.Month = i;
			TotalDays += CalcDaysInMonth(TempDate);
		}
		TotalDays += Date.Day;
		return TotalDays;
	}
	short DaysFromBegginingOfYear() const
	{
		return clsDate::DaysFromBegginingOfYear(*this);
	}

	static clsDate ConvertNumberOfDaysToDate(short Year, short TotalDays)
	{
		short RemainingDays = TotalDays;
		clsDate Date;
		Date.Year = Year;
		Date.Month = 1;

		while (true)
		{
			short MonthDays = CalcDaysInMonth(Date);
			if (RemainingDays > MonthDays)
			{
				RemainingDays -= MonthDays;
				Date.Month++;
			}
			else
			{
				Date.Day = RemainingDays;
				break;
			}
		}
		return Date;
	}
	clsDate ConvertNumberOfDaysToDate(short TotalDays) const
	{
		return ConvertNumberOfDaysToDate(this->Year, TotalDays);
	}

	// Comparison Utilities
	static bool IsDate1BeforeDate2(clsDate Date1, clsDate Date2)
	{
		if (Date1.Year != Date2.Year)
			return Date1.Year < Date2.Year;
		if (Date1.Month != Date2.Month)
			return Date1.Month < Date2.Month;
		return Date1.Day < Date2.Day;
	}
	bool IsBeforeDate2(clsDate Date2) const
	{
		return clsDate::IsDate1BeforeDate2(*this, Date2);
	}

	static bool IsDate1EqualToDate2(clsDate Date1, clsDate Date2)
	{
		return (Date1.Year == Date2.Year && Date1.Month == Date2.Month && Date1.Day == Date2.Day);
	}
	bool IsEqualToDate2(clsDate Date2) const
	{
		return clsDate::IsDate1EqualToDate2(*this, Date2);
	}

	static bool IsDate1AfterDate2(clsDate Date1, clsDate Date2)
	{
		return (!IsDate1BeforeDate2(Date1, Date2) && !IsDate1EqualToDate2(Date1, Date2));
	}
	bool IsAfterDate2(clsDate Date2) const
	{
		return clsDate::IsDate1AfterDate2(*this, Date2);
	}

	enum enCompareDates
	{
		Before = -1,
		Equal = 0,
		After = 1
	};
	static enCompareDates CompareDates(clsDate Date1, clsDate Date2)
	{
		if (IsDate1BeforeDate2(Date1, Date2))
			return enCompareDates::Before;
		if (IsDate1EqualToDate2(Date1, Date2))
			return enCompareDates::Equal;
		return enCompareDates::After;
	}
	enCompareDates CompareDates(clsDate Date2) const
	{
		return clsDate::CompareDates(*this, Date2);
	}

	static bool IsLastDayInMonth(clsDate Date)
	{
		return (CalcDaysInMonth(Date) == Date.Day);
	}
	bool IsLastDayInMonth() const
	{
		return clsDate::IsLastDayInMonth(*this);
	}

	static bool IsLastMonthInYear(clsDate Date)
	{
		return (Date.Month == 12);
	}
	bool IsLastMonthInYear() const
	{
		return clsDate::IsLastMonthInYear(*this);
	}

	static void SwapDates(clsDate &Date1, clsDate &Date2)
	{
		clsDate TempDate = Date1;
		Date1 = Date2;
		Date2 = TempDate;
	}
	void SwapDates(clsDate &Date2)
	{
		clsDate::SwapDates(*this, Date2);
	}

	static int DiffInDays(clsDate Date1, clsDate Date2, bool IncludingLastDay = false)
	{
		int diff = 0;
		short SwapFlagValue = 1;

		if (!IsDate1BeforeDate2(Date1, Date2))
		{
			SwapDates(Date1, Date2);
			SwapFlagValue = -1;
		}

		while (IsDate1BeforeDate2(Date1, Date2))
		{
			AddOneDay(Date1);
			diff++;
		}

		return IncludingLastDay ? ++diff * SwapFlagValue : diff * SwapFlagValue;
	}
	int DiffInDays(clsDate Date2, bool IncludingLastDay = false) const
	{
		return clsDate::DiffInDays(*this, Date2, IncludingLastDay);
	}

	static clsDate GetSystemDate()
	{
		time_t now = time(0);
		tm *t = localtime(&now);
		return clsDate(t->tm_mday, t->tm_mon + 1, t->tm_year + 1900);
	}
	void SystemDate()
	{
		*this = GetSystemDate();
	}

	// Addition Functions
	static void AddOneDay(clsDate &Date)
	{
		if (IsLastDayInMonth(Date))
		{
			if (IsLastMonthInYear(Date))
			{
				Date.Day = 1;
				Date.Month = 1;
				Date.Year++;
			}
			else
			{
				Date.Day = 1;
				Date.Month++;
			}
		}
		else
		{
			Date.Day++;
		}
	}
	void AddOneDay()
	{
		clsDate::AddOneDay(*this);
	}

	static void AddXdays(clsDate &Date, int NumberOfDays)
	{
		for (int i = 1; i <= NumberOfDays; i++)
		{
			AddOneDay(Date);
		}
	}
	void AddXdays(int NumberOfDays)
	{
		clsDate::AddXdays(*this, NumberOfDays);
	}

	static void Add1Week(clsDate &Date)
	{
		AddXdays(Date, 7);
	}
	void Add1Week()
	{
		clsDate::Add1Week(*this);
	}

	static void AddXWeeks(clsDate &Date, short NumberOfWeeks)
	{
		for (short i = 1; i <= NumberOfWeeks; i++)
		{
			Add1Week(Date);
		}
	}
	void AddXWeeks(short NumberOfWeeks)
	{
		clsDate::AddXWeeks(*this, NumberOfWeeks);
	}

	static void Add1Month(clsDate &Date)
	{
		if (IsLastMonthInYear(Date))
		{
			Date.Month = 1;
			Date.Year++;
		}
		else
		{
			Date.Month++;
		}

		short DaysInNewMonth = CalcDaysInMonth(Date);
		if (Date.Day > DaysInNewMonth)
		{
			Date.Day = DaysInNewMonth;
		}
	}
	void Add1Month()
	{
		clsDate::Add1Month(*this);
	}

	static void AddXMonths(clsDate &Date, short NumberOfMonths)
	{
		for (short i = 1; i <= NumberOfMonths; i++)
		{
			Add1Month(Date);
		}
	}
	void AddXMonths(short NumberOfMonths)
	{
		clsDate::AddXMonths(*this, NumberOfMonths);
	}

	static void AddOneYear(clsDate &Date)
	{
		Date.Year++;
	}
	void AddOneYear()
	{
		clsDate::AddOneYear(*this);
	}

	static void AddXYears(clsDate &Date, short NumberOfYears)
	{
		Date.Year += NumberOfYears;
	}
	void AddXYears(short NumberOfYears)
	{
		clsDate::AddXYears(*this, NumberOfYears);
	}

	static void Add1Decade(clsDate &Date)
	{
		Date.Year += 10;
	}
	void Add1Decade()
	{
		clsDate::Add1Decade(*this);
	}

	static void AddXDecade(clsDate &Date, short NumberOfDecades)
	{
		Date.Year += NumberOfDecades * 10;
	}
	void AddXDecade(short NumberOfDecades)
	{
		clsDate::AddXDecade(*this, NumberOfDecades);
	}

	static void AddOneCentury(clsDate &Date)
	{
		Date.Year += 100;
	}
	void AddOneCentury()
	{
		clsDate::AddOneCentury(*this);
	}

	static void AddXCentury(clsDate &Date, short NumberOfCenturies)
	{
		Date.Year += 100 * NumberOfCenturies;
	}
	void AddXCentury(short NumberOfCenturies)
	{
		clsDate::AddXCentury(*this, NumberOfCenturies);
	}

	static void AddOneMillenium(clsDate &Date)
	{
		Date.Year += 1000;
	}
	void AddOneMillenium()
	{
		clsDate::AddOneMillenium(*this);
	}

	static void AddXMillenium(clsDate &Date, short NumberOfMilleniums)
	{
		Date.Year += 1000 * NumberOfMilleniums;
	}
	void AddXMillenium(short NumberOfMilleniums)
	{
		clsDate::AddXMillenium(*this, NumberOfMilleniums);
	}

	// Subtraction Functions
	static void SubOneDay(clsDate &Date)
	{
		if (Date.Day == 1)
		{
			if (Date.Month == 1)
			{
				Date.Year--;
				Date.Month = 12;
				Date.Day = 31;
			}
			else
			{
				Date.Month--;
				Date.Day = CalcDaysInMonth(Date);
			}
		}
		else
		{
			Date.Day--;
		}
	}
	void SubOneDay()
	{
		clsDate::SubOneDay(*this);
	}

	static void SubXdays(clsDate &Date, int NumberOfDays)
	{
		for (int i = 1; i <= NumberOfDays; i++)
		{
			SubOneDay(Date);
		}
	}
	void SubXdays(int NumberOfDays)
	{
		clsDate::SubXdays(*this, NumberOfDays);
	}

	static void Sub1Week(clsDate &Date)
	{
		SubXdays(Date, 7);
	}
	void Sub1Week()
	{
		clsDate::Sub1Week(*this);
	}

	static void SubXWeeks(clsDate &Date, short NumberOfWeeks)
	{
		for (short i = 1; i <= NumberOfWeeks; i++)
		{
			Sub1Week(Date);
		}
	}
	void SubXWeeks(short NumberOfWeeks)
	{
		clsDate::SubXWeeks(*this, NumberOfWeeks);
	}

	static void Sub1Month(clsDate &Date)
	{
		if (Date.Month == 1)
		{
			Date.Month = 12;
			Date.Year--;
		}
		else
		{
			Date.Month--;
		}

		short DaysInNewMonth = CalcDaysInMonth(Date);
		if (Date.Day > DaysInNewMonth)
		{
			Date.Day = DaysInNewMonth;
		}
	}
	void Sub1Month()
	{
		clsDate::Sub1Month(*this);
	}

	static void SubXMonths(clsDate &Date, short NumberOfMonths)
	{
		for (short i = 1; i <= NumberOfMonths; i++)
		{
			Sub1Month(Date);
		}
	}
	void SubXMonths(short NumberOfMonths)
	{
		clsDate::SubXMonths(*this, NumberOfMonths);
	}

	static void SubOneYear(clsDate &Date)
	{
		Date.Year--;
	}
	void SubOneYear()
	{
		clsDate::SubOneYear(*this);
	}

	static void SubXYears(clsDate &Date, short NumberOfYears)
	{
		Date.Year -= NumberOfYears;
	}
	void SubXYears(short NumberOfYears)
	{
		clsDate::SubXYears(*this, NumberOfYears);
	}

	static void Sub1Decade(clsDate &Date)
	{
		Date.Year -= 10;
	}
	void Sub1Decade()
	{
		clsDate::Sub1Decade(*this);
	}

	static void SubXDecade(clsDate &Date, short NumberOfDecades)
	{
		Date.Year -= NumberOfDecades * 10;
	}
	void SubXDecade(short NumberOfDecades)
	{
		clsDate::SubXDecade(*this, NumberOfDecades);
	}

	static void SubOneCentury(clsDate &Date)
	{
		Date.Year -= 100;
	}
	void SubOneCentury()
	{
		clsDate::SubOneCentury(*this);
	}

	static void SubXCentury(clsDate &Date, int NumberOfCenturies)
	{
		Date.Year -= 100 * NumberOfCenturies;
	}
	void SubXCentury(int NumberOfCenturies)
	{
		clsDate::SubXCentury(*this, NumberOfCenturies);
	}

	static void SubOneMillenium(clsDate &Date)
	{
		Date.Year -= 1000;
	}
	void SubOneMillenium()
	{
		clsDate::SubOneMillenium(*this);
	}

	static void SubXMillenium(clsDate &Date, short NumberOfMilleniums)
	{
		Date.Year -= 1000 * NumberOfMilleniums;
	}
	void SubXMillenium(short NumberOfMilleniums)
	{
		clsDate::SubXMillenium(*this, NumberOfMilleniums);
	}

	// Business Days / Weekend Functions
	static bool IsItEndOfWeek(clsDate Date)
	{
		return (DayOrderInWeek(Date) == 6);
	}
	bool IsItEndOfWeek() const
	{
		return clsDate::IsItEndOfWeek(*this);
	}

	static bool IsItWeekEndDay(clsDate Date)
	{
		short DayIndex = DayOrderInWeek(Date);
		return (DayIndex == 5 || DayIndex == 6); // Fri (5) & Sat (6)
	}
	bool IsItWeekEndDay() const
	{
		return clsDate::IsItWeekEndDay(*this);
	}

	static bool IsItBusinessDay(clsDate Date)
	{
		return !IsItWeekEndDay(Date);
	}
	bool IsItBusinessDay() const
	{
		return clsDate::IsItBusinessDay(*this);
	}

	static short DaysUntilEndOfWeek(clsDate Date)
	{
		return (6 - DayOrderInWeek(Date));
	}
	short DaysUntilEndOfWeek() const
	{
		return clsDate::DaysUntilEndOfWeek(*this);
	}

	static short DaysUntilEndOfMonth(clsDate Date)
	{
		clsDate EndOfMonthDate = Date;
		EndOfMonthDate.Day = CalcDaysInMonth(Date);
		return DiffInDays(Date, EndOfMonthDate, true);
	}
	short DaysUntilEndOfMonth() const
	{
		return clsDate::DaysUntilEndOfMonth(*this);
	}

	static short DaysUntilEndOfYear(clsDate Date)
	{
		clsDate EndOfYearDate(31, 12, Date.Year);
		return DiffInDays(Date, EndOfYearDate, true);
	}
	short DaysUntilEndOfYear() const
	{
		return clsDate::DaysUntilEndOfYear(*this);
	}

	static short GetActualVacationDays(clsDate VacationStart, clsDate VacationEnd)
	{
		short ActualVacationDays = 0;
		while (IsDate1BeforeDate2(VacationStart, VacationEnd))
		{
			if (IsItBusinessDay(VacationStart))
			{
				ActualVacationDays++;
			}
			AddOneDay(VacationStart);
		}
		return ActualVacationDays;
	}

	static clsDate GetReturnDatefromActVacDays(clsDate VacStart, short ActVacDays)
	{
		short BusinessDaysCounter = 0;
		while (BusinessDaysCounter < ActVacDays)
		{
			if (IsItBusinessDay(VacStart))
			{
				BusinessDaysCounter++;
			}
			AddOneDay(VacStart);
		}

		while (IsItWeekEndDay(VacStart))
		{
			AddOneDay(VacStart);
		}
		return VacStart;
	}

	static bool IsValidDate(clsDate Date)
	{
		if (Date.Month < 1 || Date.Month > 12)
			return false;
		if (Date.Day < 1 || Date.Day > CalcDaysInMonth(Date))
			return false;
		return true;
	}
	bool IsValid() const
	{
		return clsDate::IsValidDate(*this);
	}

	static clsDate StringToDate(string stringDate, string delim = "/")
	{
		vector<string> vDate = clsString::FillvectorsWithStringWords(stringDate, delim);
		clsDate Date;
		if (vDate.size() >= 3)
		{
			Date.Day = stoi(vDate[0]);
			Date.Month = stoi(vDate[1]);
			Date.Year = stoi(vDate[2]);
		}
		return Date;
	}

	static string DateToString(clsDate Date, string delim = "/")
	{
		return to_string(Date.Day) + delim + to_string(Date.Month) + delim + to_string(Date.Year);
	}
	string DateToString(string delim = "/") const
	{
		return clsDate::DateToString(*this, delim);
	}

	enum enformat
	{
		ddmmyy = 1,
		yyddmm = 2,
		mmddyy = 3
	};
	static string DateFormat(enformat Format, clsDate Date, string Delim = "/")
	{
		switch (Format)
		{
		case enformat::ddmmyy:
			return to_string(Date.Day) + Delim + to_string(Date.Month) + Delim + to_string(Date.Year);
		case enformat::mmddyy:
			return to_string(Date.Month) + Delim + to_string(Date.Day) + Delim + to_string(Date.Year);
		case enformat::yyddmm:
			return to_string(Date.Year) + Delim + to_string(Date.Day) + Delim + to_string(Date.Month);
		default:
			return "";
		}
	}
	string DateFormat(enformat Format, string Delim = "/") const
	{
		return DateFormat(Format, *this, Delim);
	}

	static int YourAgeInDays(clsDate BirthDay)
	{
		return DiffInDays(BirthDay, GetSystemDate(), false);
	}
	static void PrintDate(clsDate Date)
	{
		cout << '\n'
			 << DateToString(Date) << endl;
	}
	void Print()
	{
		PrintDate(*this);
	}
	static string StringClockTime(string Delim = ":")
	{
		time_t now = time(0);
		tm *t = localtime(&now);
		string Time = to_string(t->tm_hour) + Delim + to_string(t->tm_min) + Delim + to_string(t->tm_sec);
		return Time;
	}
};