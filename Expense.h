#pragma once
#include<string>
using namespace std;
#include "Transaction.h"
#include"Input.h"
#include<vector>
#include<iostream>
#include<exception>
#include <stdexcept>

class Expense
{
    private:
    string name;
    string category;
    double plannedAmount;
    double maximumLimit;
    bool hasMaximumLimit;
    vector<Transaction>transactions;

    public:

    Expense(string n, string c, double p, double m) //Essential and Non-Essential
    {
        if(c == "Fixed")
        {
            throw invalid_argument("Fixed expense cannot have a maximum limit");
        }
        if(p<=0)
        {
            throw invalid_argument("Planned amount must be greater than 0");
        }
        this->name=n;
        this->category=c;
        this->plannedAmount=p;
        this->maximumLimit=m;
        this->hasMaximumLimit=true;

        if(maximumLimit<=plannedAmount)
        {
            throw invalid_argument("Maximum limit must be greater than planned amount");
        }
    }

    Expense(string n, string c, double p) //Fixed
    {
        name = n;
        category = c;
        plannedAmount = p;

        if(p<=0)
        {
            throw invalid_argument("Maximum limit must be greater than planned amount");
        }
        hasMaximumLimit=false;
        maximumLimit=0;
    }

    void addTransaction(Transaction t)
    {
        transactions.push_back(t);
        warning();
    }

    double getTotalSpent() const
    {
        double total=0;
        for(const auto& x:transactions)
        {
            total=total+x.getAmount();
        }
        return total;
    }

    double getRemainingAmount() const
    {
        return plannedAmount-getTotalSpent();
    }

    double getRemainingLimit()
    {
        if(hasMaximumLimit)
        {
            return maximumLimit-getTotalSpent();
        }
        throw logic_error("Fixed expenses do not have a maximum limit");

    }

    void warning() const
    {
        if(hasMaximumLimit && getTotalSpent()>=maximumLimit)
        {
            cout<<"Maximum Limit Reached"<<endl;
        }
        else if(getTotalSpent() == plannedAmount)
        {
            cout << "Planned amount fully used." << endl;
        }
        else if(getTotalSpent()>plannedAmount)
        {
            cout<<"Planned Exceeded"<<endl;
        }
        else if(getTotalSpent()>=plannedAmount*0.9)
        {
            cout<<"Warning: You have used 90% of your Planned Amount." << endl;
        }
        else
        {
            cout<<"Status = Normal"<<endl;
        }
    }

    public:
    string getName() const
    {
        return name;
    }

    string getCategory() const
    {
        return category;
    }

    double getPlannedAmount() const
    {
        return plannedAmount;
    }

    double getMaximumLimit() const
    {
        return maximumLimit;
    }
    
    
    
    vector<Transaction> getTransactions() const
    {
        return transactions;
    }



    void displayTransactions() const
    {
        int number=1;
        for(const auto& x: transactions)
        {
            cout<<number<<"."<<endl;
            cout<<"Amount:  "<<x.getAmount()<<endl;
            cout<<"Date:    "<<x.getDate()<<endl;
            cout<<"Comment: "<<x.getComment()<<endl;
            cout<< "------------------" << endl;
            number++;
        }
    }

    void displayExpense() const
    {
        cout<<"Expense Name: " << name << endl;
        cout<<"Category: " << category << endl;
        cout<<"Planned Amount: " << plannedAmount << endl;
        if(hasMaximumLimit)
        {
            cout<<"Maximum Limit: " << maximumLimit << endl;
            cout<<"Remaining Maximum Limit: "<< maximumLimit - getTotalSpent() << endl;

        }

        cout<<"Total Spent: " << getTotalSpent() << endl;
        cout<<"Remaining Planned Amount: " << getRemainingAmount() << endl;
        cout<<endl;
        cout<<"Transactions: "<<endl;
        displayTransactions();
    }

    void displayExpenseDetails()
    {
        displayTransactions();
        displayExpense();
    }

    void deleteTransaction()
    {

        if(transactions.empty())
        {
            cout<<"No transactions found."<<endl;
            return;
        }

        int choice=0;
        choice = readInt("Enter the Transaction number you want to delete: ");

        if(choice>=1&&choice<=transactions.size())
        {
            transactions.erase(transactions.begin()+(choice-1)); //indexing 0 se hotti hai isliye begin +choice - 1
        }
        else
        {
            cout<<"Invalid choice of transaction"<<endl;
        }

    }

    void editName(string newName)
    {
        if(newName.empty())
        {
            throw invalid_argument("Expense name cannot be empty");
        }

        name = newName;
    }

    void editPlannedAmount(double newPlannedAmount)
    {
        if(newPlannedAmount <= 0)
        {
            throw invalid_argument("Planned amount must be greater than 0");
        }

        if(hasMaximumLimit && maximumLimit <= newPlannedAmount)
        {
            throw invalid_argument("Maximum limit must be greater than planned amount");
        }

        plannedAmount = newPlannedAmount;
    }

    
    
    
    
    void editTransaction()
    {
        
        if(transactions.empty())
        {
            cout<<"No transactions found."<<endl;
            return;
        }

        int choice=0;
        displayTransactions();
        choice = readInt("Enter the Transaction number you want to edit : ");

        if(choice>=1&&choice<=transactions.size())
        {
            double newAmount;
            string newDate;
            string newComment;

            newAmount = readNumber("\nEnter new Transaction Amount: ");
            newDate = readText("\nEnter new Transaction Date: ");
            newComment = readText("\nEnter new Transaction Comment: ");    

            transactions[choice - 1] = Transaction(newAmount, newDate, newComment);//indexing 0 se hotti hai isliye begin +choice - 1
        }
        else
        {
            cout<<"Invalid choice of transaction"<<endl;
        }

    }

};
