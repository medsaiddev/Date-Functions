
#include <iostream>
#include <iomanip>
#include <vector>
#include <string>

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

short NumberOfDaysInAMonth(short Month, short Year)
{
    if (Month < 1 || Month > 12)
        return 0;

    short NumberOfDays[] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
    return (Month == 2) ? (IsLeapYear(Year)) ? 29 : 28 : NumberOfDays[Month - 1];
}

vector <string> SplitString(string S1, string delim)
{
    vector <string> vString;
    short pos = 0;
    string sWord = "";
    while ((pos = S1.find(delim)) != std::string::npos)
    {
        sWord = S1.substr(0, pos);
        if (sWord != "")
        {
            vString.push_back(sWord);
        }
        S1.erase(0, pos + delim.length());
    }
    if (S1 != "")
        vString.push_back(S1);
    return vString;
}

string ReadStringDate(string Message)
{
    string DateString = "";
    cout << Message;
    getline(cin >> ws, DateString);
    
    return DateString;
}

sDate StringToDate(string StringDate)
{
    sDate Date;
    vector <string> vDate;
    
    vDate = SplitString(StringDate, "/");
    Date.Day = stoi(vDate[0]);
    Date.Month = stoi(vDate[1]);
    Date.Year = stoi(vDate[2]);
    
    return Date;
}

string DateToString(sDate Date)
{
    return to_string(Date.Day) + "/" + to_string(Date.Month) + "/" + to_string(Date.Year);
}

int main()
{
    string DateString = ReadStringDate("\nPlease Enter Date dd/mm/yyyy? ");

    sDate Date = StringToDate(DateString);

    cout << "\nDay:" << Date.Day << endl;
    cout << "Month:" << Date.Month << endl;
    cout << "Year:" << Date.Year << endl;

    cout << "\nYou Entered: " << DateToString(Date) << endl;

    system("pause>0");
    return 0;
}
