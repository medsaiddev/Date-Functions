
#include <iostream>

using namespace std;

short ReadYear()
{
    int Year = 0;
    cout << "Please Enter a Year to check? ";
    cin >> Year;
    return Year;
}

short ReadMonth()
{
    int Year = 0;
    cout << "Please Enter a Month to check? ";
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

int main()
{
    short Year = ReadYear();

    short Month = ReadMonth();

    cout << "\nNumber of Days in Year [" << Year << "] is "
        << NumberOfDaysInAMonth(Year, Month);

    system("pause>0");
    return 0;
}
