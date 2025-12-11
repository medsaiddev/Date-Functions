
#include <iostream>
#include <iomanip>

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

short NumberOfDaysFromTheBeginingOfTheYear(short Day, short Month, short Year)
{
    short NumberOfDays = 0;

    for (short i = 1; i <= Month - 1; i++)
    {
        NumberOfDays += NumberOfDaysInAMonth(Year, i);
    }

    NumberOfDays += Day;

    return NumberOfDays;
}

bool IsDate1BeforDate2(sDate Date1, sDate Date2)
{
    return (Date1.Year < Date2.Year) ? true : (Date1.Year == Date2.Year) ? ((Date1.Month < Date2.Month) ? true : (Date1.Month == Date2.Month) ? Date1.Day < Date2.Day : false) : false;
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

short ReadDaysToAdd()
{
    short Days = 0;
    cout << "\nHow Many Days To Add? ";
    cin >> Days;
    return Days;
}

sDate ReadFullDate()
{
    sDate Date;

    Date.Day = ReadDay();
    Date.Month = ReadMonth();
    Date.Year = ReadYear();

    return Date;
}

int main()
{
    sDate Date1 = ReadFullDate();
    cout << "\n";
    sDate Date2 = ReadFullDate();

    if (IsDate1BeforDate2(Date1,Date2))
    {
        cout << "\nYes, Date1 is Less than Date2." << endl;
    }
    else
    {
        cout << "\nNo, Date1 is not Less than Date2." << endl;
    }

    system("pause>0");
    return 0;
}
