
#include <iostream>

using namespace std;

short ReadYear()
{
    int Year = 0;
    cout << "Please Enter The Year? ";
    cin >> Year;
    return Year;
}

bool IsLeapYear(short Year)
{
    return ((Year % 4 == 0 && Year % 100 != 0) || (Year % 400 == 0));
}

int main()
{
    short Year = ReadYear();

    if (IsLeapYear(Year))
    {
        cout << "Yes, Year [" << Year << "] is a Leap Year" << endl;
    }
    else
        cout << "No, Year [" << Year << "] is Not a Leap Year" << endl;
}
