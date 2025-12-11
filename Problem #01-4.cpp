
#include <iostream>

using namespace std;

int ReadNumber()
{
    int Number = 0;
    cout << "Enter a Number? ";
    cin >> Number;
    return Number;
}

string NumberToText(int Number)
{
    if (Number== 0)
    {
        return "";
    }
    if (Number >0 && Number <=19)
    {
        string arr[] = {
    "", "One", "Two", "Three", "Four", "Five",
    "Six", "Seven", "Eight", "Nine", "Ten",
    "Eleven", "Twelve", "Thirteen", "Fourteen", "Fifteen",
    "Sixteen", "Seventeen", "Eighteen", "Nineteen"
        };
        return arr[Number];
    }
    if (Number > 19 && Number < 100)
    {
        string arr[] = {
    "", "", "Twenty", "Thirty", "Forty", "Fifty",
    "Sixty", "Seventy", "Eighty", "Ninety"
        };
        return arr[Number / 10] + " " + NumberToText(Number % 10);
    }
    if (Number >= 100 && Number <= 199)
    {
        return "One Hundred " + NumberToText(Number % 100);
    }
    if (Number >= 200 && Number <1000)
    {
        return NumberToText(Number / 100) + " Hundreds " + NumberToText(Number % 100);
    }
    if (Number >= 1000 && Number <= 1999)
    {
        return "One Thousand " + NumberToText(Number % 1000);
    }
    if (Number >= 2000 && Number < 1000000)
    {
        return NumberToText(Number / 1000) + " Thousands " + NumberToText(Number % 1000);
    }
    if (Number >= 1000000 && Number <= 1999999)
    {
        return "One Million " + NumberToText(Number % 1000000);
    }
    if (Number >= 2000000 && Number < 1000000000)
    {
        return NumberToText(Number / 1000000) + " Millions " + NumberToText(Number % 1000000);
    }
    if (Number >= 1000000000 && Number <= 1999999999)
    {
        return "One Billion " + NumberToText(Number % 1000000000);
    }
    else
    {
        return NumberToText(Number / 1000000000) + " Billions " + NumberToText(Number % 1000000000);
    }
}

int main()
{
    int Number = ReadNumber();

    cout << NumberToText(Number) << endl;

    system("pause>0");
}
