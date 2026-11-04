#include<iostream>
#include "../include/Transaction.h"
#include "../include/Expense.h"
#include "../include/Budget.h"
#include"../include/Input.h"
#include <limits>
#include <fstream>

using namespace std;

int main()
{
    
        double budgetAmount;
    string answer = "n";

    ifstream savedFile("budget_data.txt");
    if(savedFile)
    {
        answer = readText("Saved data found. Load it? (y/n): ");
    }
    savedFile.close();

    if(answer == "y")
    {
        budgetAmount = 1;   // temporary, loadFromFile replaces it
    }
    else
    {
        budgetAmount = readNumber("Enter Your Monthly Budget: ");
        while(budgetAmount <= 0)
        {
            budgetAmount = readNumber("Budget must be greater than 0: ");
        }
    }

    Budget B1(budgetAmount);

    if(answer == "y")
    {
        B1.loadFromFile("budget_data.txt");
    }

    int expenseChoice;
    
    do
    {
        cout << "1. ADD EXPENSE" << endl;
        cout << "2. DELETE EXPENSE" << endl;
        cout << "3. EDIT EXPENSE" << endl;
        cout << "4. SORT EXPENSE" <<endl;
        cout << "5. FINISH" << endl;

        cout<<endl;
        expenseChoice = readInt("Enter your choice: ");


        if(expenseChoice == 1)
        {
            string expenseName;
            string category;
            double plannedAmount;
            double maximumLimit;

            cout<<"\nEnter Expense name: ";
            cin >> ws;
            getline(cin, expenseName);

            cout<<"\nEnter Category: "<<endl;
            cin>>category;

            //for fixed expense
            
            try{
            if(category=="Fixed")
            {
                plannedAmount = readNumber("\nEnter Planned Amount: ");

                Expense E1(expenseName,category,plannedAmount);

                //adding one transaction (for fixed)
                double transactionAmount;
                string transactionDate;
                string transactionComment;


                transactionAmount = readNumber("\nEnter Transaction Amount: ");
                transactionDate = readText("\nEnter Transaction Date: ");
                transactionComment = readText("\nEnter Transaction Comment: ");

                Transaction T1(transactionAmount,transactionDate,transactionComment);

                E1.addTransaction(T1);
                B1.addExpense(E1);

            }//for essential or non essential expense
            else if(category=="Essential"||category=="Non-Essential")
            {
                plannedAmount = readNumber("\nEnter Planned Amount: ");
                maximumLimit = readNumber("\nEnter Maximum Limit: ");

                Expense E1(expenseName,category,plannedAmount,maximumLimit);

                //adding multiple transactions

                int transactionChoice;
                do
                {
                
                    cout << "\n1. Add Transaction" << endl;
                    cout<<"2. Delete Transaction"<<endl;
                    cout<<"3. Edit Transaction"<<endl;
                    cout << "4. Finish" << endl;
                    
                    transactionChoice = readInt("Enter your choice: ");

                    try{
                        if(transactionChoice==1)
                    {
                        double transactionAmount;
                        string transactionDate;
                        string transactionComment;

                        transactionAmount = readNumber("\nEnter Transaction Amount: ");
                        transactionDate = readText("\nEnter Transaction Date: ");
                        transactionComment = readText("\nEnter Transaction Comment: ");     
                        Transaction T1(transactionAmount,transactionDate,transactionComment);

                        E1.addTransaction(T1);
                    }
                    
                    
                    
                    else if(transactionChoice==2)
                    {
                        E1.deleteTransaction();

                    }
                    else if(transactionChoice==3)
                    {
                        try
                        {
                            E1.editTransaction();
                        }
                        catch(const exception &e) 
                        {
                            cout<<"Error: "<<e.what()<<endl;
                        }
                    }
                    
                }catch(const exception &e)
                    {
                        cout<<"Error: "<<e.what()<<endl;
                    }

                }while(transactionChoice!=4);
                B1.addExpense(E1);
        
            }
            else
            {
                cout<<"Invalid Category"<<endl;
            }
            }
            catch(const exception &e)
            {
                cout<<"Error: "<<e.what()<<endl;
            }
            
            
        }
        else if(expenseChoice == 2)
        {
            B1.deleteExpense();
        }
        else if(expenseChoice == 3)
        {
        try
            {
                B1.editExpense();
            }
            catch(const exception& e)
            {
                cout << "Error: " << e.what() << endl;
            }
        }
        else if(expenseChoice == 4)
        {
            cout<<"1. Sort by name"<<endl;
            cout<<"2. Sort by Planned Amount"<<endl;

            int sortChoice = readInt("Enter your choice: ");
            if(sortChoice==1)
            {
                B1.sortByName();
                B1.displayExpenses();
            }
            else if(sortChoice==2)
            {
                B1.sortByPlannedAmount();
                B1.displayExpenses();
            }
            else
            {
                cout<<"Invalid Number"<<endl;
            }
        }
        else if(expenseChoice != 5)
        {
            cout << "Invalid Choice" << endl;
        }
            

        
    }while(expenseChoice != 5);

        cout<<"   \t        Expense Summary\t          "<<endl;
        B1.displayExpenses();


        B1.displayBudgetSummary();

        B1.displayReport();
        B1.saveToFile("budget_data.txt");

    

}