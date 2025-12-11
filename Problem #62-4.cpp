
#include <iostream>
#include <iomanip>

using namespace std;

struct sDate
{
    short Day = 0;
    short Month = 0;
    short Year = 0;
};

struct sPeriod
{
    sDate StartDate;
    sDate EndDate;
};

bool IsLeapYear(short Year)
{
    return ((Year % 4 == 0 && Year % 100 != 0) || (Year % 400 == 0));
}

short NumberOfDaysInAMonth(short Month, short Year)
{
    if (Month < 1 || Month > 12)
        return 0;

    short NumberOfDays[] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
    return (Month == 2) ? (IsLeapYear(Year)) ? 29 : 28 : NumberOfDays[Month - 1];
}

string DayShortName(short DayOfWeekOrder)
{
    string arrDayNames[7] = { "Sun","Mon","Tue","Wed","Thu","Fri","Sat" };

    return arrDayNames[DayOfWeekOrder];
}

short DayOfWeekOrder(short Day, short Month, short Year)
{
    short a, y, m;
    a = (14 - Month) / 12;
    y = Year - a;
    m = Month + (12 * a) - 2;
    return (Day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m) / 12)) % 7;
}

short DayOfWeekOrder(sDate Date)
{
    return DayOfWeekOrder(Date.Day, Date.Month, Date.Year);
}

bool IsDate1BeforeDate2(sDate Date1, sDate Date2)
{
    return  (Date1.Year < Date2.Year) ? true :
        ((Date1.Year == Date2.Year) ?
            (Date1.Month < Date2.Month ? true :
                (Date1.Month == Date2.Month ?
                    Date1.Day < Date2.Day
                    : false))
            : false);
}

bool IsLastDayInMonth(sDate Date)
{
    return (Date.Day == NumberOfDaysInAMonth(Date.Month, Date.Year));
}

bool IsDate1EqualDate2(sDate Date1, sDate Date2)
{
    return (Date1.Year == Date2.Year) ? ((
        Date1.Month == Date2.Month) ? ((Date1.Day ==
            Date2.Day) ? true : false) : false) : false;
}

bool IsLastMonthInYear(short Month)
{
    return (Month == 12);
}

sDate IncreaseDateByOneDay(sDate Date)
{
    if (IsLastDayInMonth(Date))
    {
        if (IsLastMonthInYear(Date.Month))
        {
            Date.Month = 1;
            Date.Day = 1;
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
    return Date;
}

bool IsWeekEnd(sDate Date)
{
    short index = DayOfWeekOrder(Date);
    return (index == 5 || index == 6);
}

bool IsBusinessDay(sDate Date)
{
    return !IsWeekEnd(Date);
}

sDate CalculateVacationReturnDate(sDate DateFrom, short VacationDays)
{
    short WeekEndsDays = 0;

    while (IsWeekEnd(DateFrom))
    {
        DateFrom = IncreaseDateByOneDay(DateFrom);
    }

    for (short i = 1; i <= VacationDays + WeekEndsDays; i++)
    {
        if (IsWeekEnd(DateFrom))
        {
            WeekEndsDays++;
        }
        DateFrom = IncreaseDateByOneDay(DateFrom);
    }

    while (IsWeekEnd(DateFrom))
        DateFrom = IncreaseDateByOneDay(DateFrom);
    return DateFrom;
}

bool IsDate1AfterDate2(sDate Date1, sDate Date2)
{
    return (!IsDate1BeforeDate2(Date1, Date2) && !IsDate1EqualDate2(Date1, Date2));
}

int GetDifferenceInDays(sDate Date1, sDate Date2, bool IncludeEndDay = false)
{
    int Days = 0;

    while (IsDate1BeforeDate2(Date1, Date2))
    {
        Days++;
        Date1 = IncreaseDateByOneDay(Date1);
    }
    return IncludeEndDay ? ++Days : Days;
}

enum enCompareDates { Befor = -1, Equal = 0, After = 1 };

short CompareDates(sDate Date1, sDate Date2)
{
    if (IsDate1BeforeDate2(Date1, Date2))
        return enCompareDates::Befor;
    if (IsDate1EqualDate2(Date1, Date2))
        return enCompareDates::Equal;

    return enCompareDates::After;
}

//bool IsOverLap(sPeriod Period1, sPeriod Period2)
//{
//    if (IsDate1BeforeDate2(Period2.StartDate, Period1.StartDate) && IsDate1BeforeDate2(Period2.EndDate, Period1.EndDate) && IsDate1BeforeDate2(Period1.StartDate,Period2.EndDate))
//        return true;
//    else if (IsDate1BeforeDate2(Period1.StartDate, Period2.StartDate) && IsDate1BeforeDate2(Period1.EndDate, Period2.EndDate) && IsDate1BeforeDate2(Period2.StartDate,Period1.EndDate))
//        return true;
//    else if (IsDate1BeforeDate2(Period2.StartDate, Period1.StartDate) && IsDate1AfterDate2(Period2.EndDate, Period1.EndDate))
//        return true;
//    else if (IsDate1BeforeDate2(Period1.StartDate, Period2.StartDate) && IsDate1AfterDate2(Period1.EndDate, Period2.EndDate))
//        return true;
//    else if (IsDate1EqualDate2(Period1.StartDate, Period2.EndDate))
//        return true;
//    else if (IsDate1EqualDate2(Period2.StartDate, Period1.EndDate))
//        return true;
//    else
//        return false;
//}

bool IsOverLapPeriods(sPeriod Period1, sPeriod Period2)
{
    if (CompareDates(Period2.StartDate, Period1.EndDate) == enCompareDates::After
        ||
        CompareDates(Period2.EndDate, Period1.StartDate) == enCompareDates::Befor)
        return false;
    return true;
}

int PeriodLengthInDays(sPeriod Period, bool IsIncludeEndDate = false)
{
    return GetDifferenceInDays(Period.StartDate, Period.EndDate, IsIncludeEndDate);
}

bool IsDateInPeriod(sDate Date, sPeriod Period)
{
    return !(CompareDates(Date, Period.StartDate) == enCompareDates::Befor

        ||
        CompareDates(Date, Period.EndDate) == enCompareDates::After);
}

int CountOverlabDays(sPeriod Period1, sPeriod Period2)
{
    int OverLapDays = 0;
    int Period1Length = PeriodLengthInDays(Period1, true);
    int Period2Length = PeriodLengthInDays(Period2, true);

    if (!IsOverLapPeriods(Period1, Period2))
        return 0;

    if (Period1Length < Period2Length)
    {
        while (IsDate1BeforeDate2(Period1.StartDate, Period1.EndDate))
        {
            if (IsDateInPeriod(Period1.StartDate, Period2))
                OverLapDays++;
            Period1.StartDate = IncreaseDateByOneDay(Period1.StartDate);
        }
    }
    else
    {
        while (IsDate1BeforeDate2(Period2.StartDate, Period2.EndDate))
        {
            if (IsDateInPeriod(Period2.StartDate, Period1))
                OverLapDays++;
            Period2.StartDate = IncreaseDateByOneDay(Period2.StartDate);
        }
    }
    return OverLapDays;
}

bool IsValidateDate(sDate Date)
{
    if (Date.Day < 1 || Date.Day > 31)
        return false;

    if (Date.Month < 1 || Date.Month > 12)
        return false;

    if (Date.Month == 2)
    {
        if (IsLeapYear(Date.Year))
        {
            if (Date.Day > 29)
                return false;
        }
        else
        {
            if (Date.Day > 28)
                return false;
        }
    }

    short DaysInMonth = NumberOfDaysInAMonth(Date.Month, Date.Year);

    if (Date.Day > DaysInMonth)
        return false;

    return true;
}

short ReadDay()
{
    short Day = 0;
    cout << "Please Enter a Day? ";
    cin >> Day;
    return Day;
}

short ReadMonth()
{
    short Month = 0;
    cout << "Please Enter a Month? ";
    cin >> Month;
    return Month;
}

short ReadYear()
{
    short Year = 0;
    cout << "Please Enter a Year? ";
    cin >> Year;
    return Year;
}

sDate ReadFullDate()
{
    sDate Date;

    Date.Day = ReadDay();
    Date.Month = ReadMonth();
    Date.Year = ReadYear();

    return Date;
}

sPeriod ReadPeriod()
{
    sPeriod Period;
    cout << "\nEnter Start Date:\n\n";
    Period.StartDate = ReadFullDate();

    cout << "\nEnter End Date:\n\n";
    Period.EndDate = ReadFullDate();

    return Period;
}

int main()
{
    sDate Date1 = ReadFullDate();

    if(IsValidateDate(Date1))
        cout << "\nYes, Date is a validate date."  << endl;
    else
        cout << "\nNo, Date is NOT a validate date." << endl;

    system("pause>0");
    return 0;
}
