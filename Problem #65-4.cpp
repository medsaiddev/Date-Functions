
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

string ReplaceWordInString(string S1, string StringToReplace, string sRepalceTo)
{
    short pos = S1.find(StringToReplace);
    while (pos != std::string::npos)
    {
        S1 = S1.replace(pos, StringToReplace.length(), sRepalceTo);       
        pos = S1.find(StringToReplace);
    }
    return S1;
}

string FormatData(sDate Date, string DateFormat = "dd/mm/yyyy")
{
    string FormattedDateString = "";
    FormattedDateString = ReplaceWordInString(DateFormat, "dd", to_string(Date.Day));
    FormattedDateString = ReplaceWordInString(FormattedDateString, "mm", to_string(Date.Month));
    FormattedDateString = ReplaceWordInString(FormattedDateString, "yyyy", to_string(Date.Year));

    return FormattedDateString;
}

int main()
{
    string DateString = ReadStringDate("\nPlease Enter Date dd/mm/yyyy? ");

    sDate Date = StringToDate(DateString);

    cout << "\n" << FormatData(Date) << endl;
    cout << "\n" << FormatData(Date, "koko: yyyy Hi: dd Bay: mm  day: dd") << endl;
    cout << "\n" << FormatData(Date, "mm/dd/yyyy") << endl;
    cout << "\n" << FormatData(Date, "ahmed deya : mm , hameni : dd , Mohamed : yyyy , day : dd") << endl;
    cout << "\n" << FormatData(Date, "dd-mm-yyyy") << endl;
    cout << "\n" << FormatData(Date, "Day:dd, Month:mm, Year:yyyy") << endl;
    cout << "\n" << FormatData(Date, "to is :dd in the mm Month int the Year: yyyy") << endl;

    system("pause>0");
    return 0;
}
