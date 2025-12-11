
#pragma warning(disable : 4996)

#include <iostream>
#include <ctime>

using namespace std;

struct sDate
{
    short Day = 0;
    short Month = 0;
    short Year = 0;
};

bool IsLeapYear(short Year)
{
    return ((Year % 4 == 0 && Year % 100 != 0) || (Year % 400 == 0));
}

short NumberOfDaysInAMonth(short Year, short Month)
{
    if (Month < 1 || Month > 12)
        return 0;

    short NumberOfDays[] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
    return (Month == 2) ? (IsLeapYear(Year)) ? 29 : 28 : NumberOfDays[Month - 1];
}

bool IsLastDayInMonth(sDate Date)
{
    return (Date.Day == NumberOfDaysInAMonth(Date.Year, Date.Month));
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
    return Date;
}

bool IsDate1BeforDate2(sDate Date1, sDate Date2)
{
    return (Date1.Year < Date2.Year) ? true : (Date1.Year == Date2.Year) ? ((Date1.Month < Date2.Month) ? true : (Date1.Month == Date2.Month) ? Date1.Day < Date2.Day : false) : false;
}

int GetDiffrenceInDays(sDate Date1, sDate Date2, bool IncludingEndDay = false)
{
    int Days = 0;

    while (IsDate1BeforDate2(Date1, Date2))
    {
        Date1 = IncreaseDateByOneDay(Date1);
        Days++;
    }

    return (IncludingEndDay) ? ++Days : Days;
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

sDate GetSystemDate()
{
    sDate Date;

    time_t t = time(0);
    tm* tm = localtime(&t);

    Date.Day = tm->tm_mday;
    Date.Month = tm->tm_mon + 1;
    Date.Year = tm->tm_year + 1900;

    return Date;
}

int main()
{
    cout << "\nPlease Enter Your Date Of Birth:\n\n";

    sDate Date1 = ReadFullDate();

    sDate Date2 = GetSystemDate();

    cout << "\n\nYour Age is: " << GetDiffrenceInDays(Date1, Date2, true) << " Day(s)." << endl;

    system("pause>0");
    return 0;
}