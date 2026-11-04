Project - Smart Expense and Budget Manager

1. Problem
    Many people find it difficult to manage their expenses and handle their monthly budget. 
    An application that handles , keeps track and also alerts about everything could help them.

2. Target User
    Targeted users are people who are not good at handeling their budgets espesially college going
    students or bachelors 

3. Proposed Idea
    C++ application that keeps a track of expenses and also give warnings and alert

4. Core Features
    - Set budget
    - View Expense
    - Add and Delete Expense
    - Sort Expense
    - Analysis
    - Monthly Report 
    - and etc        
_______________________________________________________________________________________________________________________________

Interphase and Analysis 
Step 1. Set Budget(Total)
Step 2. Define Budget into two different parts
        1. Fixed Expense (No Analysis needed) 
        2. Varrying Expense (further classified into 2)
                            1. Essential/Important Expense (Higher Priority but Lower Analysis)
                            2. Non Essential Expense (Lower Priority but Higher Analysis)

Understanding by Example
Total 25000/-
    1. Fixed - a. Rent - 8000/-
               b. Gym Fees - 2000/-

Remaning - 15000/-
    2. Varrying Expense (10500(Max limit))
        a. Essential - 1. Fuel - 3100/- (Max limit 3500) over normal Limit *REDLINE
                       2. Food - 5000/- (Max limit 6000)
                       3. SIP - 1000/- (No max limit)
    Remaining - 4500/-(Max limit)
        b. Non Essential - 1. Outing 
                           2. College Goods 
                           3. Saving 
                           4. Miscellaneos
                           5. Lend money and etc


Final Monthly Report 
1. Highest Expenditure 
2. Lowers Expenditure
3. Which Expenditure crossed the Red line
4. Which Expenditure was no point
5. Most Money saved 
_______________________________________________________________________________________________________________________________

User Setting the app
1. Enter the Budget 
    A. Fixed Expense
        1. Enter Expense name 
        2. Enter Planned Amount
    B. Varrying Expense
        1. Enter Category(Essential or Non Essential)
            a. Essential
                1. Enter Expense name 
                2. Enter Planned Amount 
                3. Enter Maximum Limit
            b. Non Essential
                1. Enter Expense name 
                2. Enter Planned Amount          



USER SETTING UP THE APP
│
├── 1. Enter Monthly Available Budget
│
├── 2. Add Fixed Expenses
│     │
│     ├── Expense Name
│     └── Planned Amount
│
└── 3. Add Variable Expenses
      │
      ├── Essential
      │     │
      │     ├── Expense Name
      │     ├── Planned Amount
      │     └── Maximum Limit
      │
      └── Non-Essential
            │
            ├── Expense Name
            └── Planned Amount


_______________________________________________________________________________________________________________________________

User Using the App Daily 
Example - User did a payment of 250/- on food

Add Expense 
        1. Select the type of Expense
                                        ===== ADD EXPENSE =====

                                        Select payment category:

                                        1. Food
                                        2. Fuel
                                        3. SIP
                                        4. Outing
                                        5. Shopping
                                        6. Miscellaneous
                                        7. + Create New Expense.  
                                        8. Cancel                       

                                        Choice: _
        2. Enter Amount 
        3. Date
        4. Comment 



After +Create New Expense
    1. Add name 
    2. Select type 
                1. Fixed
                2. Essential
                3. Non-Essential

______________________________________________________________________________________________________________________________

After a Transaction is done 
1. If user did a payment 
        for example food- 250/-
        1. Total amount left after this payment 
        2. Amount left for Food after this payment 
        3. Amount spent on the specific thing till now 

            ===== TRANSACTION SUMMARY =====

            Food

            This Payment          ₹250
            Total Food Spent      ₹1,750
            Food Planned Amount   ₹5,000
            Food Amount Remaining ₹3,250

            Total Budget Remaining ₹13,250




2. User near border line 
        For example user did a payment of 300/- for fuel and he is left with very less >200 for further expense(for planned)
        then the app should show an alert that user is reaching maximum limit of planned expense 

        ⚠ PLANNED LIMIT REACHED

        Fuel spending has exceeded your planned amount.

        Planned Amount : ₹3,000
        Spent          : ₹3,100
        Extra          : ₹100

        Maximum Limit  : ₹3,500
        Remaining      : ₹400




3. User above border line 
        If the user have crossed the planned limit and now is crossing the maximum limit(example left with only 200) then the app should alert again that the user has already reached the planned limit and is reaching the maximum limit 


        ⚠ MAXIMUM LIMIT APPROACHING

        You have already exceeded your planned Fuel budget.

        Planned Amount : ₹3,000
        Spent          : ₹3,300

        Maximum Limit  : ₹3,500
        Remaining      : ₹200

        Consider reducing further Fuel expenses.



4. User crossed the border line 
        if the user has also crossed the maximum limit we should check with the savings if there is enough savings we can tell the user about the savings 
        If the user wants we can add the amount in a particular type of expense from the savings 

        🔴 MAXIMUM LIMIT EXCEEDED

        Fuel spending has exceeded your maximum limit.

        Maximum Limit : ₹3,500
        Actual Spent  : ₹3,700
        Exceeded By   : ₹200


        You have ₹2,500 in savings.

        This expense has exceeded its maximum limit by ₹200.

        Would you like to allocate ₹200 from your savings?

        1. Yes
        2. No
        

    if yes 
    Savings Before = ₹2,500
    Transferred    = ₹200
    Savings After  = ₹2,300

    Fuel is now covered by the additional allocation.


    if savings are not enough 
    There's one more case we need

        What if:

        Maximum exceeded = ₹500
        Savings available = ₹200

        We shouldn't simply say "not enough savings."

        We could say:

        🔴 MAXIMUM LIMIT EXCEEDED

        Exceeded by: ₹500

        Available Savings: ₹200

        Your savings cannot fully cover this amount.

        Would you like to transfer ₹200 from savings?

        1. Yes
        2. No



        Simple Tree graph for this 

                 ACTUAL SPENDING
                       │
                       ▼
              Compare with Planned
                       │
          ┌────────────┴────────────┐
          ↓                         ↓
     Within Plan             Above Planned
          │                         │
       NORMAL              Compare Maximum
                                    │
                         ┌──────────┴──────────┐
                         ↓                     ↓
                 Below Maximum          Above Maximum
                         │                     │
                      WARNING               🔴 ALERT
                                               │
                                               ▼
                                      Check Savings
                                               │
                                    Ask User Before Transfer



______________________________________________________________________________________________________________________________

How the user sets these values during setup


    Expense Name:
    Planned Amount:
    Maximum Limit:


    ₹0 ───────────── ₹5,000 ───── ₹5,400 ───── ₹6,000 ─────→
                    ↑             ↑              ↑
                Planned       WARNING         MAXIMUM
                                90%           RED LINE



______________________________________________________________________________________________________________________________

Budget Setup Validation
1. After entering all the amounts in the application 
    the application should add all the values to check if total budget amount is equal to the amounts entered 
        If not equal 
            1. Over the budget - Tell the user Expenses are crossing the budget 
            2. Under the budget - Add the remaining amount to savings 

        Example 
        Monthly Available Budget = ₹25,000

        Fixed:
        Rent = ₹8,000

        Essential:
        Food = ₹6,000
        Fuel = ₹4,000

        Non-Essential:
        Outing = ₹5,000
        Shopping = ₹4,000
            Total here is 27000/- but the budget is 25000/-
            As soon as the user crosses the budget the application should warn it about that

                        Total Available Budget
                                ↓
                        Calculate all Planned Amounts
                                ↓
                        Compare
                                ↓
                        ┌─────────────────────┐
                        │ Planned ≤ Budget?   │
                        └──────────┬──────────┘
                                │
                            ┌────┴────┐
                            ↓         ↓
                            YES        NO
                            │         │
                            ↓         ↓
                        Continue     Warning
                        Setup        User
                                    must adjust



                    Savings = Available Budget - Total Planned Amount



         ===== BUDGET WARNING =====

        Available Budget: ₹25,000
        Total Planned:    ₹27,000

        ⚠ Your planned expenses exceed
        your available budget by ₹2,000.

        Please modify your planned expenses.

        1. Edit Expense
        2. Delete Expense
        3. Continue Editing       



______________________________________________________________________________________________________________________________

Budget Summary screen

===== BUDGET SUMMARY =====

Available Budget:
Fixed:
Essential:
Non-Essential:
Total Planned:
Savings:

______________________________________________________________________________________________________________________________

1. What happens when the month is over 
    Does the budget continues as the same or the user puts new budget everytime 
            Each month is an independent budget period. At the beginning of a new month, the user can either start a fresh setup or copy the previous month's expense configuration. Copying only copies expense definitions and their settings; transactions and previous financial data are never copied.

2. Deletion of transactions 
            ===== TRANSACTION MANAGEMENT =====

            1. Add Transaction
            2. View Transactions
            3. Edit Transaction
            4. Delete Transaction
            5. Sort Transactions
            6. Back

3. User input validation and error handling 
    What happens when a user puts a bad input (negative amounts or character or etc)
            done

4. Sort and Analysis Features 

______________________________________________________________________________________________________________________________

Sorting and Analysis

Sorting 
1. Transactions by Amount
    1. Highest to Lowest 
    2. Lowest to Highest
2. Transactions by Date
    1. Oldest to Newest 
3. Transactions by Expense Name
    Total expense via name 


Analysis
1. Overall budget Analysis
    1. Total planned budget 
    2. Total spent 
    3. % Budget used 

2. Expense Analysis (For each expense)
    1. Planned amount 
    2. Max limit 
    3. Warning Threshold>=90%
    4. Total spent 
    5. Remaining planned 
        Status  1. Normal 
                2. Warning 
                3. Planned Exceeded 
                4. Maximum Exceeded 

3. Planned vs Actual 
    1. Planned Amount
    2. Actual Amount
    3. Difference
    4. OVER / UNDER PLAN
______________________________________________________________________________________________________________________________


✅ Transaction
✅ Add Transaction
✅ Delete Transaction
✅ Total Spent
✅ Remaining Amount
✅ Warning basics
✅ Expense
✅ Budget basic connection
✅ Category rules design

⬜ Proper Fixed "no limit" implementation
⬜ Invalid input handling
⬜ Budget setup/user input
⬜ Expense creation through user input
⬜ Expense delete/update
⬜ Transaction input flow
⬜ Budget calculations
⬜ Analysis
⬜ Monthly report
⬜ Savings
⬜ Data persistence / SQLite
⬜ Testing
⬜ Console UI/menu