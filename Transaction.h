#pragma once
#include<string>
#include <stdexcept>
using namespace std;


class Transaction
{
    private:
    double amount;
    string date;
    string comment;


    public:
    Transaction(double a, string d, string c)
    {
        if(a<=0)
        {
            throw invalid_argument("Transaction amount should be greater than 0");
        }
        this->amount=a;
        this->date=d;
        this->comment=c;
    }
    double getAmount() const
    {
        return amount;
    }

    string getDate() const
    {
        return date;
    }

    string getComment() const
    {
        return comment;
    }
};