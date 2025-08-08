#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
using namespace std;

const string ClientFile = "client.text";
void GoBackToMainMenue();

struct stClient
{
    string accountNumber;
    string pinCode;
    string name;
    string phone;
    double balance;
    bool MarkForDelete = false;
};

enum enChooseFromMainMeun
{
    ShowClientsList = 1,
    AddNewClient,
    DeleteClient,
    UpdateClientInfo,
    FindClient,
    Exit
};
vector<string> SpiltString(string Line, string Delim)
{
    vector<string> vString;
    int pos = 0;
    string Word;
    while ((pos = Line.find(Delim)) != string::npos)
    {
        Word = Line.substr(0, pos);
        if (Word != "")
        {
            vString.push_back(Word);
        }
        Line.erase(0, pos + Delim.length());
    }
    if (Line != "")
    {
        vString.push_back(Line);
        Line = "";
    }
    return vString;
};

string ConvertRecordToLine(stClient Client, string Delim = "#//#")
{
    string Record = "";
    Record += Client.accountNumber + Delim;
    Record += Client.pinCode + Delim;
    Record += Client.name + Delim;
    Record += Client.phone + Delim;
    Record += to_string(Client.balance);
    return Record;
};

stClient ConvertLinetoRecord(string Line, string Delim = "#//#")
{
    stClient Client;
    vector<string> vClinet = SpiltString(Line, Delim);
    Client.accountNumber = vClinet[0];
    Client.pinCode = vClinet[1];
    Client.name = vClinet[2];
    Client.phone = vClinet[3];
    Client.balance = stod(vClinet[4]);
    return Client;
}

vector<stClient> LoadCleintsDataFromFile(string ClientFile)
{
    vector<stClient> vClients;
    fstream myFile;
    myFile.open(ClientFile, ios::in);
    if (myFile.is_open())
    {
        string Line;
        stClient Client;
        while (getline(myFile, Line))
        {
            Client = ConvertLinetoRecord(Line);
            vClients.push_back(Client);
        }
        myFile.close();
    }
    return vClients;
}

bool MarkClientForDeleteByAccountNumber(string AccountNumber, vector<stClient> &vClient)
{
    for (stClient &C : vClient)
    {
        if (C.accountNumber == AccountNumber)
        {
            C.MarkForDelete = true;
            return true;
        }
    }
    return false;
}

vector<stClient> SaveCleintsDataToFile(string FileName, vector<stClient> vClient)
{
    fstream MyFile;
    MyFile.open(FileName, ios::out);
    string Line;
    if (MyFile.is_open())
    {
        for (stClient C : vClient)
        {
            if (C.MarkForDelete == false)
            {
                Line = ConvertRecordToLine(C);
                MyFile << Line << endl;
            }
        }
        MyFile.close();
    }
    return vClient;
}
void AddDataLineToFile(string FileName, string stDataLine)
{
    fstream myFile;
    myFile.open(FileName, ios::out | ios::app);
    if (myFile.is_open())
    {
        myFile << stDataLine << endl;
        myFile.close();
    }
}

stClient ReadNewClient(string accountNumber)
{
    stClient Client;
    Client.accountNumber = accountNumber;

    cout << "Enter PinCode? ";
    cin.ignore(1, '\n');
    getline(cin, Client.pinCode);
    cout << "Enter Name? ";
    getline(cin, Client.name);
    cout << "Enter Phone? ";
    getline(cin, Client.phone);
    cout << "Enter AccountBalance? ";
    cin >> Client.balance;
    return Client;
};

void PrintClientRecord(stClient Client)
{
    cout << "\n\nThe following are the  client details :\n";
    cout << "\nAccout Number: " << Client.accountNumber;
    cout << "\nPin Code : " << Client.pinCode;
    cout << "\nName : " << Client.name;
    cout << "\nPhone : " << Client.phone;
    cout << "\nAccount Balance: " << Client.balance;
}

void TableClientRecord(stClient Client)
{
    cout << "| " << setw(15) << left << Client.accountNumber;
    cout << "| " << setw(10) << left << Client.pinCode;
    cout << "| " << setw(40) << left << Client.name;
    cout << "| " << setw(12) << left << Client.phone;
    cout << "| " << setw(12) << left << Client.balance;
}

void PrintAllClientsData()
{
    system("cls");

    vector<stClient> vClients = LoadCleintsDataFromFile(ClientFile);
    cout
        << "\n\t\t\t\t\tClient List (" << vClients.size() << ") Client(s).";
    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n"
         << endl;
    cout << "| " << left << setw(15) << "Accout Number";
    cout << "| " << left << setw(10) << "Pin Code";
    cout << "| " << left << setw(40) << "Client Name";
    cout << "| " << left << setw(12) << "Phone";
    cout << "| " << left << setw(12) << "Balance";
    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n"
         << endl;
    for (stClient Client : vClients)
    {
        TableClientRecord(Client);
        cout << endl;
    }
    cout << "\n_______________________________________________________";
    cout << "_________________________________________\n"
         << endl;
}

bool FindClientByAccountNumber(string AccountNumber, vector<stClient> vClinet)
{
    for (int i = 0; i < vClinet.size(); i++)
    {
        if (AccountNumber == vClinet[i].accountNumber)
        {
            return true;
            break;
        }
    }
    return false;
}

stClient ReturnFindClientByAccountNumber(string AccountNumber, vector<stClient> vClinet)
{
    stClient Client;
    for (int i = 0; i < vClinet.size(); i++)
    {
        if (AccountNumber == vClinet[i].accountNumber)
        {
            Client = vClinet[i];
            break;
        }
    }
    return Client;
}

string ReadAccountNumber()
{
    string AccountNumber = "";
    cout << "Please Enter Account Number ? " << endl;
    cin.ignore(1, '\n');
    getline(cin, AccountNumber);
    return AccountNumber;
}

void AddNewClientScreen()
{
    system("cls");
    vector<stClient> vClients = LoadCleintsDataFromFile(ClientFile);
    char AddMore = 'N';
    cout << "========================================\n";
    cout << "          Add New Client Screen         \n";
    cout << "========================================\n";
    do
    {
        string AccountNumber = "";
        cout << "Please Enter Account Number ? \n";
        cin >> AccountNumber;
        while (FindClientByAccountNumber(AccountNumber, vClients))
        {
            cout << "Client with {" << AccountNumber << "} already Exists, Enter Another Account Number ?";
            cin >> AccountNumber;
        }
        stClient Client = ReadNewClient(AccountNumber);
        AddDataLineToFile(ClientFile, ConvertRecordToLine(Client));
        vClients = LoadCleintsDataFromFile(ClientFile);
        cout << "Client Add Succssfully, Do you want to Add More Client (Y,N)?" << endl;
        cin >> AddMore;
    } while (AddMore == 'Y' || AddMore == 'y');
    GoBackToMainMenue();
}

void DeleteClientScreen()
{
    system("cls");
    vector<stClient> vClients = LoadCleintsDataFromFile(ClientFile);
    char Answer = 'n';
    cout << "========================================\n";
    cout << "               Delete Client            \n";
    cout << "========================================\n";
    string AccountNumber = ReadAccountNumber();
    stClient Client = ReturnFindClientByAccountNumber(AccountNumber, vClients);
    PrintClientRecord(Client);
    cout << "\nAre you sure you want delete this client? y/n ? ";
    cin >> Answer;
    if (Answer == 'y' || Answer == 'Y')
    {
        MarkClientForDeleteByAccountNumber(AccountNumber, vClients);
        SaveCleintsDataToFile(ClientFile, vClients);
        // Refresh Clients
        vClients = LoadCleintsDataFromFile(ClientFile);
        cout << "\nClient Deleted Successfully.\n";
    }
    GoBackToMainMenue();
}

void UpdateClientScreen()
{
    system("cls");
    vector<stClient> vClients = LoadCleintsDataFromFile(ClientFile);
    char Answer = 'n';
    cout << "========================================\n";
    cout << "               Update Client            \n";
    cout << "========================================\n";
    string AccountNumber = ReadAccountNumber();
    stClient Client = ReturnFindClientByAccountNumber(AccountNumber, vClients);
    PrintClientRecord(Client);
    cout << "\nAre you sure you want update this client? y/n ? ";
    cin >> Answer;
    if (Answer == 'y' || Answer == 'Y')
    {
        for (stClient &C : vClients)
        {
            if (C.accountNumber == AccountNumber)
            {
                C = ReadNewClient(AccountNumber);
            }
        }
        SaveCleintsDataToFile(ClientFile, vClients);
        // Refresh Clients
        vClients = LoadCleintsDataFromFile(ClientFile);
        cout << "\nClient Updated Successfully.\n";
    }
    GoBackToMainMenue();
}

void FindClientScreen()
{
    system("cls");
    vector<stClient> vClients = LoadCleintsDataFromFile(ClientFile);
    cout << "========================================\n";
    cout << "               Find Client              \n";
    cout << "========================================\n";
    string AccountNumber = "";
    cout << "Please Enter Account Number ? \n";
    cin >> AccountNumber;
    while (!FindClientByAccountNumber(AccountNumber, vClients))
    {
        cout << "Client with {" << AccountNumber << "} Not Found, Enter Another Account Number ?";
        cin >> AccountNumber;
    };
    stClient Client = ReturnFindClientByAccountNumber(AccountNumber, vClients);
    PrintClientRecord(Client);
    cout << endl;
    GoBackToMainMenue();
}

void EndProgaram()
{
    system("cls");
    cout << "========================================\n";
    cout << "              Program Ends ):         \n";
    cout << "========================================\n";
}

void DoChooseNumber(int num)
{
    switch ((enChooseFromMainMeun)num)
    {
    case enChooseFromMainMeun::ShowClientsList:
        PrintAllClientsData();
        GoBackToMainMenue();
        break;
    case enChooseFromMainMeun::AddNewClient:
        AddNewClientScreen();
        break;
    case enChooseFromMainMeun::DeleteClient:
        DeleteClientScreen();
        break;
    case enChooseFromMainMeun::UpdateClientInfo:
        UpdateClientScreen();
        break;
    case enChooseFromMainMeun::FindClient:
        FindClientScreen();
        break;
    case enChooseFromMainMeun::Exit:
        EndProgaram();
    }
}

void ShowMainMenueScreen()
{
    system("cls");
    cout << "========================================\n";
    cout << "              Main Menue Screen         \n";
    cout << "========================================\n";
    cout << "[1] Show All Clients List\n";
    cout << "[2] Add New Client\n";
    cout << "[3] Delete Client\n";
    cout << "[4] Update Client Info\n";
    cout << "[5] Find Client\n";
    cout << "[6] Exit\n";
    cout << "========================================\n";
    cout << "Choose What do you want to do ? 1 to 6 ?\n";
    int Num;
    cin >> Num;
    DoChooseNumber(Num);
}

void GoBackToMainMenue()
{
    cout << "Press any Key to go back to Main Menue .....";
    system("pause");
    ShowMainMenueScreen();
}

int main()
{
    ShowMainMenueScreen();
    return 0;
}