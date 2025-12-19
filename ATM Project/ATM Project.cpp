#include <iostream> 
#include <vector>
#include <string>
#include <iomanip>
#include <fstream>
#include <array>
#include <ctype.h>
#include <stdlib.h>
using namespace std;
enum enTransaction { eQuickWithdraw = 1, eNormalWithdraw = 2, eDeposit = 3, eCheck_Balance = 4, eLogOut = 5 };
void ResetScreen()
{
    system("cls");
}
struct stClient
{
    string Account_Number = "";
    string PinCode = "";
    string Name = "";
    string Phone = "";
    double Account_Balance = 0;
    bool Delete = false;
};
vector<string> split(string s, string delimiter = "#//#")
{
    vector <string> vstring;
    string word = "";
    short pos = 0;
    while ((pos = s.find(delimiter)) != std::string::npos)
    {
        word = s.substr(0, pos);
        if (word != " ")
        {
            vstring.push_back(word);
        }
        s.erase(0, pos + delimiter.length());
    }
    if (s != " ")
    {
        vstring.push_back(s);
    }
    return vstring;
}
void PrintClientRecord(stClient Client)
{
    cout << "| " << setw(15) << left << Client.Account_Number;
    cout << "| " << setw(10) << left << Client.PinCode;
    cout << "| " << setw(40) << left << Client.Name;
    cout << "| " << setw(12) << left << Client.Phone;
    cout << "| " << setw(12) << left << Client.Account_Balance;
}
void PrintClientBalance(stClient Client)
{
    cout << "| " << setw(15) << left << Client.Account_Number;
    cout << "| " << setw(40) << left << Client.Name;
    cout << "| " << setw(12) << left << Client.Account_Balance;
}
stClient LineToRecord(string s)
{
    stClient Client;
    vector<string> container = split(s);
    Client.Account_Number = container[0];
    Client.PinCode = container[1];
    Client.Name = container[2];
    Client.Phone = container[3];
    Client.Account_Balance = stod(container[4]);
    return Client;
}
string RecordToLine(stClient Client, string delimiter = "#//#")
{
    string s = "";
    s = Client.Account_Number + delimiter + Client.PinCode + delimiter + Client.Name + delimiter + Client.Phone + delimiter + to_string(Client.Account_Balance);
    return s;
}
vector<stClient> LoadRecordsFromFile(string filename)
{
    fstream myfile;
    myfile.open(filename, ios::in);
    vector<stClient> vClient;

    if (myfile.is_open())
    {
        stClient Client;
        string line = "";
        while (getline(myfile, line))
        {
            Client = LineToRecord(line);
            vClient.push_back(Client);
        }
        myfile.close();
    }
    return vClient;
}
void LoadOneClientRecordToFile(string filename, stClient Client)
{
    fstream myfile;
    myfile.open(filename, ios::out | ios::app);

    if (myfile.is_open())
    {
        string line = RecordToLine(Client);
        myfile << line << endl;
        myfile.close();
    }
}
void LoadClientRecordToFile(string filename, vector<stClient> vClient)
{
    fstream myfile;
    myfile.open(filename, ios::out);

    if (myfile.is_open())
    {
        string line = "";
        for (stClient& Client : vClient)
        {
            if (Client.Delete == false)
            {
                line = RecordToLine(Client);
                myfile << line << endl;
            }
        }
        myfile.close();
    }
}
bool IsAccountNumber_PincodeExist(string AccountNumber, string pincode)
{
    vector<stClient> vclient = LoadRecordsFromFile("myfile.txt");
    for (stClient& C : vclient)
    {
        if (C.Account_Number == AccountNumber && C.PinCode == pincode)
        {
            return true;
        }
    }
    return false;
}
void showClientDetails(string AccountNumber)
{
    vector<stClient> vclient = LoadRecordsFromFile("myfile.txt");
    cout << "\n\nThe Following Are The Client Details : \n";
    cout << "--------------------------------------\n";
    for (stClient& C : vclient)
    {
        if (C.Account_Number == AccountNumber)
        {
            cout << "Account Number : " << C.Account_Number << endl;
            cout << "PinCode : " << C.PinCode << endl;
            cout << "Name : " << C.Name << endl;
            cout << "Phone : " << C.Phone << endl;
            cout << "Account Balance : " << C.Account_Balance << endl;
            cout << "--------------------------------------\n";
        }
    }
}
stClient UpdateRecord(string AccountNumber)
{
    stClient Client;
    Client.Account_Number = AccountNumber;
    cout << "\nEnter Pincode :";
    getline(cin >> ws, Client.PinCode);
    cout << "\nEnter Name :";
    getline(cin >> ws, Client.Name);
    cout << "\nEnter Phone :";
    getline(cin >> ws, Client.Phone);
    cout << "\nEnter Account Balance :";
    cin >> Client.Account_Balance;
    return Client;
}
short Choice_Num()
{
    short n;
    cout << "Choose What Do You Want To Do? [1 To 5]?";
    cin >> n;
    return n;
}
short Enter_Transaction_operations()
{
    short choice;
    cout << "Choose what do you want to do ? [ 1 To 4 ] ?";
    cin >> choice;
    return choice;
}
void Deposit_Screen()
{
    cout << "==================================================\n";
    cout << "           Deposite Screen\n";
    cout << "==================================================\n";
}
void WithDraw_Screen()
{
    cout << "==================================================\n";
    cout << "           Withdraw Screen\n";
    cout << "==================================================\n";
}
void DepositOperation(string AccountNumber, string filename)
{
    char c = 'y';
    double DepositAmount = 0;
    vector <stClient> vClients;
    cout << "Please Enter Deposit Amount ?";
    cin >> DepositAmount;
    cout << "are you want to perform this transaction ? Y/N ?";
    cin >> c;
    if (tolower(c) == 'y')
    {
        vClients = LoadRecordsFromFile(filename);
        for (stClient& c : vClients)
        {
            if (c.Account_Number == AccountNumber)
            {
                c.Account_Balance += DepositAmount;
                cout << "\n\nDone successfully new balance for account number[" << c.Account_Number << "] is : " << c.Account_Balance << " \n\n";
                break;
            }
        }
        LoadClientRecordToFile(filename, vClients);
        system("pause");
        ResetScreen();
    }
}
void WithdrawOperation(string AccountNumber, string filename)
{

    int withdrawAmount = 0;
    vector <stClient> vClients;
    do
    {
        cout << "Please Enter Withdraw Amount That Multiple of 5 :";
        cin >> withdrawAmount;
    } while (withdrawAmount % 5 !=0);

    vClients = LoadRecordsFromFile(filename);
    for (stClient& c : vClients)
    {
        if (c.Account_Number == AccountNumber)
        {

            while (withdrawAmount > c.Account_Balance)
            {
                cout << "amount exceeds the balance, you can withdraw up to : " << c.Account_Balance << endl;
                cout << "please enter another amount :  ";
                cin >> withdrawAmount;
            }
            if (withdrawAmount <= c.Account_Balance)
            {

                char ch = 'y';
                cout << "are you want to perform this transaction ? Y/N ?";
                cin >> ch;
                if (tolower(ch) == 'y')
                {
                    c.Account_Balance -= withdrawAmount;
                    cout << "\n\nDone successfully new balance for account number[" << c.Account_Number << "] is : " << c.Account_Balance << " \n\n";
                    LoadClientRecordToFile(filename, vClients);
                    break;
                }
            }

        }
    }
    system("pause");
    ResetScreen();
}
void Quick_WithdrawOperation(stClient& client, string filename, double withdrawAmount)
{

    vector <stClient> vClients;
    
    vClients = LoadRecordsFromFile(filename);
    for (stClient& c : vClients)
    {
        if (c.Account_Number == client.Account_Number)
        {

           if (withdrawAmount > c.Account_Balance)
            {
                cout << "amount exceeds the balance, you can withdraw up to : " << c.Account_Balance << endl;
                cout << "please Choose another Choice :  \n\n";
                system("pause");
                return;
         
            }
            if (withdrawAmount <= c.Account_Balance)
            {

                char ch = 'y';
                cout << "are you want to perform this transaction ? Y/N ?";
                cin >> ch;
                if (tolower(ch) == 'y')
                {
                    c.Account_Balance -= withdrawAmount;
                    cout << "\n\nDone successfully new balance for account number[" << c.Account_Number << "] is : " << c.Account_Balance << " \n\n";
                    LoadClientRecordToFile(filename, vClients);
                    break;
                }
            }

        }
    }
    system("pause");
    ResetScreen();
}
void Deposit(string filename, stClient& Client)
{
    ResetScreen();
    Deposit_Screen();
    showClientDetails(Client.Account_Number);
    DepositOperation(Client.Account_Number, filename);
}
void WithDraws(string filename, stClient& Client)
{
    ResetScreen();
    WithDraw_Screen();
    showClientDetails(Client.Account_Number);
    WithdrawOperation(Client.Account_Number, filename);
}
void ATM_Main_Menu_screen()
{
    cout << "==================================================\n";
    cout << "          ATM Main Menu Screen\n";
    cout << "==================================================\n";
    cout << "[1] Quick Withdraw.\n";
    cout << "[2] Normal Withdraw.\n";
    cout << "[3] Deposit.\n";
    cout << "[4] Check Balance.\n";
    cout << "[5] Log out.\n";
}
void Check_Balance_Screen()
{
    cout << "==================================================\n";
    cout << "         Check Balance Screen\n";
    cout << "==================================================\n";
}
void Check_Balance(stClient Client)
{
    ResetScreen();
    Check_Balance_Screen();
    cout << "Your balance is :  " << Client.Account_Balance;
    cout << "\n\n\nPress any key to go to main menu ...\n";
    system("pause>0");
}
void Quick_WithDraw_Menu_Screen()
{
    ResetScreen();
    cout << "==================================================\n";
    cout << "         Quick Withdraw Menu Screen\n";
    cout << "==================================================\n";
    cout << left << setw(15) << "[1] 20 " << "[2]  50 \n";
    cout << left << setw(15) << "[3] 100 " << "[4]  200 \n";
    cout << left << setw(15) << "[5] 400 " << "[6]  600 \n";
    cout << left << setw(15) << "[7] 800 " << "[8]  1000 \n";
    cout << left << setw(15) << "[9] Exit\n";
}
void QuicK_WithDraw(string filename, stClient& Client)
{
    short Choice;
    Quick_WithDraw_Menu_Screen();
    double arr_Amounts[8] = { 20,50,100,200,400,600,800,1000 };
    cout << "Your balance is :  " << Client.Account_Balance;
    cout << "\n\nEnter what to withdraw from [ 1 To 8 ]\n";
    cin >> Choice;
    while (Choice > 9 && Choice < 1)
    {
        cout << "Invalid Choice, Please enter Valid one !";
        cin >> Choice;
    }
    if (Choice != 9)
    {
        double amount = arr_Amounts[Choice - 1];
        Quick_WithdrawOperation(Client, filename, amount);
    }
}
void LoginScreen()
{
    ResetScreen();
    cout << "========================================================\n";
    cout << "             Login Screen\n";
    cout << "========================================================\n";
}
stClient LoginValidation()
{
    string AccountNumber = "";
    string Pincode = "";
    cout << "Enter Account Number :  ";
    cin >> AccountNumber;

    cout << "Enter Pincode :  ";
    cin >> Pincode;
    while (!IsAccountNumber_PincodeExist(AccountNumber, Pincode))
    {
        LoginScreen();
        cout << "InValid Account Number/Pincode\n";

        cout << "Enter Account Number :  ";
        cin >> AccountNumber;

        cout << "Enter Pincode :  ";
        cin >> Pincode;

    };
    vector<stClient> VClient = LoadRecordsFromFile("myfile.txt");
    stClient Client;
    for (stClient &C : VClient)
    {
        if (AccountNumber == C.Account_Number)
        {
            Client = C;
        }
    }
    return Client;
}
void ATM_Program(stClient& Client)
{
    short Choice = 0;
    string filename = "myfile.txt";

    ResetScreen();
    do {
        ResetScreen();
        ATM_Main_Menu_screen();
        Choice = Choice_Num();

        switch (enTransaction(Choice))
        {
        case enTransaction::eQuickWithdraw:

            QuicK_WithDraw(filename, Client);
            break;

        case enTransaction::eNormalWithdraw:

            WithDraws(filename, Client);
            break;

        case enTransaction::eDeposit:

            Deposit(filename, Client);
            break;

        case enTransaction::eCheck_Balance:

            Check_Balance(Client);
            break;
        }
        vector<stClient> Vclient = LoadRecordsFromFile(filename);
        for (stClient & C: Vclient)
        {
            if (C.Account_Number == Client.Account_Number)
            {
                Client = C;
            }
        }
    } while (enTransaction(Choice) != enTransaction::eLogOut);
}
void Login()
{
    while (true)
    {
        LoginScreen();
        stClient Client = LoginValidation();
        ATM_Program(Client);
    };
}


int main()
{
    Login();

    return 0;
}
