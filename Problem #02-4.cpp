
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
    if (Year % 400 == 0)
    {
        return true;
    }
    else if (Year % 100 == 0)
        return false;
    else if (Year % 4 == 0)
        return true;
    else
        return false;
}

int main()
{
    bool isLeapYear = false;
    
    short Year = ReadYear();

    if (IsLeapYear(Year))
    {
        cout << "Yes, Year [" << Year << "] is a Leap Year" << endl;
    }
    else
        cout << "No, Year [" << Year << "] is Not a Leap Year" << endl;
}
