#pragma once
#include"Expense.h"
#include"Input.h"
#include<iostream>
#include<vector>
#include<string>
#include <stdexcept>
#include<exception>
#include<algorithm>
#include<fstream>



inline bool compareByName(const Expense& a, const Expense& b)
{
    return a.getName()<b.getName();
}

inline bool compareByPlannedAmount(const Expense& a, const Expense& b)
{
    return a.getPlannedAmount() > b.getPlannedAmount();
}


using namespace std;

class Budget
{
    private:
    double totalBudget;
    vector<Expense>expense;

    public:
    Budget(double budget)
    {

        if(budget<=0)
        {
            throw invalid_argument("Budget Amount should be greater than 0 ");
        }
        totalBudget=budget;
    }

    double getTotalbudget() const
    {
        return totalBudget;
    }

    void addExpense(const Expense& e)
    {
        if(getTotalPlannedAmount()+e.getPlannedAmount()>totalBudget)
        {
            throw invalid_argument("Total planned expenses cannot exceed the budget");
        }
        expense.push_back(e);
    }

    void displayExpenses()
    {
        for(const auto& e : expense)
        {
            e.displayExpense();
        }
    }

    
    void sortByName()
    {
        sort(expense.begin(), expense.end(), compareByName);
    }

    void sortByPlannedAmount()
    {
        sort(expense.begin(), expense.end(), compareByPlannedAmount);
    }

    void deleteExpense()
    {
        if(expense.empty())
        {
            cout<<"No Expense found. "<<endl;
            return;
        }
        int num=1;

        for(const auto& e: expense)
        {
            cout<<num<<"."<<e.getName()<<endl;
            num++;
        }

        int choice;
        choice = readInt("Enter the Expense number you want to delete: ");

        if(choice>=1&&choice<=expense.size())
        {
            expense.erase(expense.begin() + (choice - 1)); //indexing 0 se hotti hai isliye begin +choice - 1
        }
        else
        {
            cout<<"Invalid choice of Expense "<<endl;
        }
    }


    double getTotalPlannedAmount() const
    {
        double total=0;
        for(const auto& e: expense)
        {
            total=total+e.getPlannedAmount();

        }
        return total;
    }


    double getAvailableBudget() const
    {
        return totalBudget-getTotalPlannedAmount();
    }


    double getTotalSpent() const
    {
        double total = 0;

        for(const auto& e : expense)
        {
            total = total + e.getTotalSpent();
        }

        return total;
    }

    double getActualAvailableBudget() const
    {
        return totalBudget - getTotalSpent();
    }

    void displayBudgetSummary() const
    {
        cout << "\n========== BUDGET SUMMARY ==========" << endl;

        cout << "Total Budget:       " << totalBudget << endl;
        cout << "Fixed:              " << getFixedPlannedAmount() << endl;
        cout << "Essential:          " << getEssentialPlannedAmount() << endl;
        cout << "Non-Essential:      " << getNonEssentialPlannedAmount() << endl;
        cout << "Total Planned:      " << getTotalPlannedAmount() << endl;
        cout << "Available Budget:   " << getAvailableBudget() << endl;
        cout << "Total Spent:            " << getTotalSpent() << endl;
        cout << "Actual Budget Left:     " << getActualAvailableBudget() << endl;


        cout << "====================================" << endl;
    }


    double getFixedPlannedAmount() const
    {
        double total = 0;

        for(const auto& e : expense)
        {
            if(e.getCategory() == "Fixed")
            {
                total = total + e.getPlannedAmount();
            }
        }

        return total;
    }


    double getEssentialPlannedAmount() const
    {
        double total = 0;

        for(const auto& e : expense)
        {
            if(e.getCategory() == "Essential")
            {
                total = total + e.getPlannedAmount();
            }
        }

        return total;
    }


    double getNonEssentialPlannedAmount() const
    {
        double total = 0;

        for(const auto& e : expense)
        {
            if(e.getCategory() == "Non-Essential")
            {
                total = total + e.getPlannedAmount();
            }
        }

        return total;
    }


    void editExpense()
    {
        if(expense.empty())
        {
            cout << "No expenses found." << endl;
            return;
        }

        int number = 1;

        for(const auto& e : expense)
        {
            cout << number << ". " << e.getName() << endl;
            number++;
        }

        int choice;

        choice = readInt("Enter expense number to edit: ");

        if(choice < 1 || choice > expense.size())
        {
            cout << "Invalid choice." << endl;
            return;
        }

        Expense& selectedExpense = expense[choice - 1];

        string newName;
        double newPlannedAmount;
        newName = readText("Enter new expense name: ");
        newPlannedAmount = readNumber("Enter new planned amount: ");
        double otherPlanned = getTotalPlannedAmount() - selectedExpense.getPlannedAmount();

        if(otherPlanned+newPlannedAmount>totalBudget)
        {
            throw invalid_argument("Total planned expenses cannot exceed the budget");
        }

        

        selectedExpense.editPlannedAmount(newPlannedAmount);
        selectedExpense.editName(newName);
        
        cout << "Expense updated successfully." << endl;
    

    
    }


    void displayReport() const
    {
        cout << "\n================== FINAL REPORT ==================" << endl;
        if(expense.empty())
        {
            cout << "No expenses found." << endl;
            return;
        }

        for(const auto& e : expense)
        {
            double difference = e.getPlannedAmount() - e.getTotalSpent();
            cout << e.getName() << endl;
            cout << "   Planned: " << e.getPlannedAmount()
                 << " | Spent: " << e.getTotalSpent()
                 << " | Difference: " << difference << "  -> ";

            if(e.getTotalSpent()==e.getPlannedAmount())
            {
                cout<<"ON PLAN"<<endl;
            }
            else if(e.getTotalSpent()>=e.getPlannedAmount())
            {
                cout<<"OVER PLAN"<<endl;
            }
            else if(e.getTotalSpent()<=e.getPlannedAmount())
            {
                cout<<"UNDER PLAN"<<endl;
            }
        }
        cout << "--------------------------------------------------" << endl;


        int most = 0;
        int least = 0;

        for(int i = 1; i < expense.size(); i++)
        {
            if(expense[i].getTotalSpent() > expense[most].getTotalSpent())
            {
                most = i;
            }
            if(expense[i].getTotalSpent() < expense[least].getTotalSpent())
            {
                least=i;
            }
        }
        cout << "Most spent:   " << expense[most].getName()
             << " (" << expense[most].getTotalSpent() << ", "
             << expense[most].getTotalSpent() / expense[most].getPlannedAmount() * 100
             << "% of planned)" << endl;

        cout << "Least spent:   " << expense[least].getName()
             << " (" << expense[least].getTotalSpent() << ", "
             << expense[least].getTotalSpent() / expense[least].getPlannedAmount() * 100
             << "% of planned)" << endl;

        cout << "==================================================" << endl;


    }



        void saveToFile(string filename) const
    {
        ofstream file(filename);
        if(!file)
        {
            cout << "Could not open file for saving." << endl;
            return;
        }
        file.precision(15);

        file << totalBudget << endl;
        file << expense.size() << endl;

        for(const auto& e : expense)
        {
            file << e.getName() << endl;
            file << e.getCategory() << endl;
            file << e.getPlannedAmount() << endl;
            file << e.getMaximumLimit() << endl;

            vector<Transaction> list = e.getTransactions();
            file << list.size() << endl;

            for(const auto& t : list)
            {
                file << t.getAmount() << endl;
                file<<t.getDate()<<endl;
                file<<t.getComment()<<endl;
            }
        }

        cout << "Data saved to " << filename << endl;
    }




        void loadFromFile(string filename)
    {
        ifstream file(filename);
        if(!file)
        {
            cout << "No saved data found." << endl;
            return;
        }

        string line;

        getline(file, line);
        totalBudget = stod(line);

        getline(file, line);
        int expenseCount = stoi(line);

        for(int i = 0; i < expenseCount; i++)
        {
            string name, category;
            getline(file, name);
            getline(file, category);

            getline(file, line);
            double planned = stod(line);

            getline(file, line);
            double maxLimit = stod(line);

            getline(file, line);
            int transactionCount = stoi(line);

            Expense e = (category == "Fixed") ? Expense(name, category, planned)
                                              : Expense(name, category, planned, maxLimit);

            for(int j = 0; j < transactionCount; j++)
            {
                getline(file, line);
                double amount = stod(line);

                string date, comment;
                getline(file, date);
                getline(file, comment);

                e.addTransaction(Transaction(amount, date, comment));
            }

            expense.push_back(e);
        }

        cout << "Loaded " << expense.size() << " expense(s)." << endl;
    }


};