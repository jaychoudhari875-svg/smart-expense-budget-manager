#pragma once
#include<iostream>
#include<string>
using namespace std;

inline double readNumber(string message)
{
    double value;
    while(true)
    {
        cout << message;
        if(cin >> value)
        {
            return value;
        }
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input. Please enter a number." << endl;
    }
}

inline int readInt(string message)
{
    return (int)readNumber(message);
}

inline string readText(string message)
{
    string text;
    cout << message;
    cin >> ws;
    getline(cin, text);
    return text;
}