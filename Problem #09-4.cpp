
#include <iostream>
#include <iomanip>

using namespace std;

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

short DayOfWeekOrder(short Day, short Month, short Year)
{
    short a, y, m;
    a = (14 - Month) / 12;
    y = Year - a;
    m = Month + (12 * a) - 2;

    return (Day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m) / 12)) % 7;
}

string MonthShortName(short Month)
{
    string arrMonthsofYear[] = { "Jan","Feb","Mar","Apr","May","Jun","Jul","Aug","Sep","Oct","Nov","Dec" };
    return arrMonthsofYear[Month - 1];
}

void PrintMonthCalander(short Year, short Month)
{

    printf("\n _______________%s________________\n\n", MonthShortName(Month).c_str());

    cout << "  Sun  Mon  Tue  Wed  Thu  Fri  Sat" << endl;

    short NumberOfDays = NumberOfDaysInAMonth(Year, Month);
    short DayOrder = DayOfWeekOrder(1, Month, Year);
    short i = 0;

    for (i = 0; i < DayOrder; i++)
        printf("     ");

    for (short j = 1; j <= NumberOfDays; j++)
    {
        cout << setw(5) << j;
        if (++i == 7)

        {
            cout << "\n";
            i = 0;
        }
    }
    cout << "\n __________________________________" << endl;
}

void PrintYearCalander(short Year)
{
    printf("\n __________________________________\n");
    printf("\n           Calendar - %d", Year);
    printf("\n __________________________________\n");
    
    for (short i = 1; i <= 12; i++)
    {
        PrintMonthCalander(Year, i);
    }
}

int main()
{
    PrintYearCalander(ReadYear());

    system("pause>0");
    return 0;
}
