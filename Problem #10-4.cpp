
#include <iostream>
#include <iomanip>

using namespace std;
short ReadDay()
{
    short Year = 0;
    cout << "Please Enter a Day? ";
    cin >> Year;
    return Year;
}

short ReadMonth()
{
    short Year = 0;
    cout << "Please Enter a Month? ";
    cin >> Year;
    return Year;
}

short ReadYear()
{
    short Year = 0;
    cout << "Please Enter a Year? ";
    cin >> Year;
    return Year;
}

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

    for (short i = 1; i <= Month -1; i++)
    {
        NumberOfDays += NumberOfDaysInAMonth(Year, i);
    }

    NumberOfDays += Day;

    return NumberOfDays;
}

int main()
{
    short Day = ReadDay();

    short Month = ReadMonth();

    short Year = ReadYear();

    printf("Number of Days from the begining of the year is %d\n", NumberOfDaysFromTheBeginingOfTheYear (Day, Month, Year));

    system("pause>0");
    return 0;
}
