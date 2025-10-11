#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include<iomanip>
using namespace std;

const string ClientsFileName = "Clients.txt";

void ShowMainMenue();


struct sClient
{
    string AccountNumber = "";
    string PinCode = "";
    string Name = "";
    string Phone = "";
    double AccountBalance = 0.0;
    bool MarkForDelete = false;
};
vector<string>SplitString(string S1, string Delim = "#//#")
{
    vector<string>vString;
    string sWord;
    short pos = 0;
    while ((pos = S1.find(Delim)) != std::string::npos)
    {
        sWord = S1.substr(0, pos);
        if (sWord != "")
        {
            vString.push_back(sWord);
        }
        S1.erase(0, pos + Delim.length());
    }
    if (S1 != "")
    {
        vString.push_back(S1);
    }

    return vString;
}
sClient ConvertLinetoRecord(string Line, string Seperator = "#//#")
{
    sClient Client;
    vector<string>vString;
    vString = SplitString(Line, Seperator);

    Client.AccountNumber = vString[0];
    Client.PinCode = vString[1];
    Client.Name = vString[2];
    Client.Phone = vString[3];
    Client.AccountBalance = stod(vString[4]);

    return Client;

}
string ConvertRecordToLine(sClient Client, string Seperator = "#//#")
{
    string stClientRecord = "";
    stClientRecord += Client.AccountNumber + Seperator;
    stClientRecord += Client.PinCode + Seperator;
    stClientRecord += Client.Name + Seperator;
    stClientRecord += Client.Phone + Seperator;
    stClientRecord += to_string(Client.AccountBalance);
    return stClientRecord;
}
bool ClientExistsByAccountNumber(string AccountNumber, string ClientFileName)
{
    vector<sClient>vClients;

    fstream MyFile;
    MyFile.open(ClientFileName, ios::in);
    if (MyFile.is_open())
    {
        string Line;
        sClient Client;
        while (getline(MyFile, Line))
        {
            Client = ConvertLinetoRecord(Line);
            if (Client.AccountNumber == AccountNumber)
            {
                MyFile.close();
                return true;
            }
            vClients.push_back(Client);
        }
        MyFile.close();
    }
    return false;
}
sClient ReadNewClient()
{

    sClient Client;

    cout << "Enter Account Number? ";
    getline(cin >> ws, Client.AccountNumber);

    while (ClientExistsByAccountNumber(Client.AccountNumber, ClientsFileName))
    {
        cout << "\nClient with [ " << Client.AccountNumber << "] already exists, Enter another Account Number? ";
        getline(cin >> ws, Client.AccountNumber);
    }
    cout << "Enter Pin Code? ";
    getline(cin, Client.PinCode);
    cout << "Enter Name? ";
    getline(cin, Client.Name);
    cout << "Enter Phone? ";
    getline(cin, Client.Phone);
    cout << "Enter Account Balance? ";
    cin >> Client.AccountBalance;

    return Client;
}

vector<sClient>LoadClientsDataFromFile(string ClientFileName)
{
    vector<sClient>vClients;

    fstream MyFile;
    MyFile.open(ClientFileName, ios::in);
    if (MyFile.is_open())
    {
        string Line;
        sClient Client;
        while (getline(MyFile, Line))
        {
            Client = ConvertLinetoRecord(Line);
            vClients.push_back(Client);
        }
        MyFile.close();
    }
    return vClients;
}
void PrintClientRecord(sClient Client)
{
    cout << "| " << left << setw(15) << Client.AccountNumber;
    cout << "| " << left << setw(10) << Client.PinCode;
    cout << "| " << left << setw(40) << Client.Name;
    cout << "| " << left << setw(12) << Client.Phone;
    cout << "| " << left << setw(12) << Client.AccountBalance;
}
void ShowAllClientsScreen()
{
    vector<sClient>vClients = LoadClientsDataFromFile(ClientsFileName);
    cout << "\n\t\t\t\t\t Client List (" << vClients.size() << ") Client(s).";
    cout << "\n_______________________________________________________________";
    cout << "_________________________________________\n" << endl;
    cout << "| " << left << setw(15) << " Account Number ";
    cout << "| " << left << setw(10) << " Pin Code ";
    cout << "| " << left << setw(40) << " Name ";
    cout << "| " << left << setw(12) << " Phone ";
    cout << "| " << left << setw(12) << " Account Balance ";
    cout << "\n_______________________________________________________________";
    cout << "_________________________________________\n";

    for (sClient& Client : vClients)
    {
        PrintClientRecord(Client);
        cout << endl;
    }
    cout << "\n_______________________________________________________________";
    cout << "_________________________________________\n";
}

void PrintClientCard(sClient Client)
{

    cout << "\nThe following are the client details:\n";
    cout << "-------------------------------------";
    cout << "\nAccout Number: " << Client.AccountNumber;
    cout << "\nPin Code     : " << Client.PinCode;
    cout << "\nName         : " << Client.Name;
    cout << "\nPhone        : " << Client.Phone;
    cout << "\nAccount Balance: " << Client.AccountBalance;
    cout << "\n-------------------------------------\n";
}

bool FindClientByAccountNumber(string AccountNumber, vector<sClient> vClients, sClient& Client)
{

    for (sClient C : vClients)
    {
        if (C.AccountNumber == AccountNumber)
        {
            Client = C;
            return true;
        }
    }
    return false;
}

sClient ChangeClientRecord(string AccountNumber)
{
    sClient Client;
    Client.AccountNumber = AccountNumber;

    cout << " Please enter Pin Code? ";
    getline(cin >> ws, Client.PinCode);
    cout << " Please enter Name? ";
    getline(cin, Client.Name);
    cout << " Please enter Phone? ";
    getline(cin, Client.Phone);
    cout << " Please enter AccountBalance? ";
    cin >> Client.AccountBalance;

    return Client;
}
bool MarkClientForDeleteByAccountNumber(string AccountNumber, vector <sClient>& vClients)
{
    for (sClient& C : vClients)
    {
        if (C.AccountNumber == AccountNumber)
        {
            C.MarkForDelete = true;
            return true;
        }
    }
    return false;
}

vector <sClient> SaveCleintsDataToFile(string FileName, vector<sClient> vClients)
{
    fstream MyFile;
    MyFile.open(FileName, ios::out);

    string DataLine;
    if (MyFile.is_open())
    {
        for (sClient C : vClients)
        {
            if (C.MarkForDelete == false)
            {
                DataLine = ConvertRecordToLine(C);
                MyFile << DataLine << endl;
            }
        }
        MyFile.close();
    }
    return vClients;
}

void AddDataLineToFile(string FileName, string stDataLine)
{
    fstream MyFile;
    MyFile.open(FileName, ios::out | ios::app);
    if (MyFile.is_open())
    {
        MyFile << stDataLine << endl;

    }
    MyFile.close();
}

void AddNewClient()
{
    sClient Client;
    Client = ReadNewClient();
    AddDataLineToFile(ClientsFileName, ConvertRecordToLine(Client));

}
void AddNewClients()
{

    char AddMore = 'Y';
    do {
        system("cls");
        cout << " Adding New Client:\n\n";
        AddNewClient();
        cout << "\n\nClient Added Successfully, do you want to add more clients? Y/N? ";
        cin >> AddMore;
    } while (toupper(AddMore) == 'Y');
}
bool DeleteClientByAccountNumber(string AccountNumber, vector<sClient>& vClients)
{


    sClient Client;
    char Answer = 'n';
    if (FindClientByAccountNumber(AccountNumber, vClients, Client))
    {
        PrintClientCard(Client);
        cout << "\n\nAre you sure you want delete this client? y/n ? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            MarkClientForDeleteByAccountNumber(AccountNumber, vClients);
            SaveCleintsDataToFile(ClientsFileName, vClients);
            vClients = LoadClientsDataFromFile(ClientsFileName);

            cout << "\n\nClient Deleted Successfully.";
            return true;
        }
    }
    else
    {
        cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!\n";

        return false;
    }
}
bool UpdateClientDatabyAccountNumber(string AccountNumber, vector<sClient>& vClients)
{


    sClient Client;
    char Answer = 'n';
    if (FindClientByAccountNumber(AccountNumber, vClients, Client))
    {
        PrintClientCard(Client);

        cout << "\n\nAre you sure you want to update this Client? y/n ?";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            for (sClient& C : vClients)
            {
                if (C.AccountNumber == AccountNumber)
                {
                    C = ChangeClientRecord(AccountNumber);
                    break;
                }
            }
            SaveCleintsDataToFile(ClientsFileName, vClients);
            cout << "\n\nClient Update Successfully. ";

            return true;
        }
    }
    else
    {
        cout << " Client with Account Number (" << AccountNumber << ") is Not Found!\n";
        return false;
    }

}
string ReadClientAccountNumber()
{
    string AccountNumber;
    cout << " \nPlease enter Account Number? ";
    cin >> AccountNumber;

    return AccountNumber;
}
void ShowDeleteClientScreen()
{
    cout << "\n----------------------------------\n";
    cout << "\tDelete Client Screen";
    cout << "\n----------------------------------\n";

    vector<sClient>vClients = LoadClientsDataFromFile(ClientsFileName);
    string AccountNumber = ReadClientAccountNumber();
    DeleteClientByAccountNumber(AccountNumber, vClients);

}
void ShowUpdateClientScreen()
{

    cout << "\n-----------------------------------\n";
    cout << " Update Client Info Screen \n";
    cout << "\n-----------------------------------\n";

    vector<sClient>vClients = LoadClientsDataFromFile(ClientsFileName);
    string AccountNumber = ReadClientAccountNumber();
    UpdateClientDatabyAccountNumber(AccountNumber, vClients);

}

void ShowAddNewClientsScreen()
{
    cout << "\n-----------------------------------\n";
    cout << " Add New Clients Screen \n";
    cout << "\n-----------------------------------\n";

    AddNewClients();
}
void ShowFindClientScreen()
{
    cout << "\n----------------------------------\n";
    cout << "\tFind Client Screen";
    cout << "\n----------------------------------\n";


    vector<sClient> vClients = LoadClientsDataFromFile(ClientsFileName);
    sClient Client;
    string AccountNumber = ReadClientAccountNumber();
    FindClientByAccountNumber(AccountNumber, vClients, Client);
    if (FindClientByAccountNumber(AccountNumber, vClients, Client))
        PrintClientCard(Client);
    else
        cout << "\nClient with Account Number [" << AccountNumber << "] is Not Found!";

}

void ShowEndScreen()
{
    cout << "\n----------------------------------\n";
    cout << "\tProgram Ends :-)";
    cout << "\n----------------------------------\n";

}
enum enMainMenueOptions
{
    eListClients = 1, eAddNewClient = 2,
    eDeleteClient = 3, eUpdateClient = 4,
    eFindClient = 5, eExit = 6
};

void GoBackToMainMenue()
{
    cout << "\n\nPress any key to go back to Main Menue...";
    system("pause>0");
    ShowMainMenue();

}

short ReadMainMenueOption()
{
    short Choice = 0;
    cout << "Choose what do you want to do? [1 to 6]? ";
    cin >> Choice;
    return Choice;
}

void PerformMainMenueOption(enMainMenueOptions MainMenueOption)
{
    switch (MainMenueOption)
    {
    case enMainMenueOptions::eListClients:
    {
        system("cls");
        ShowAllClientsScreen();
        GoBackToMainMenue();
        break;
    }
    case enMainMenueOptions::eAddNewClient:
        system("cls");
        ShowAddNewClientsScreen();
        GoBackToMainMenue();
        break;

    case enMainMenueOptions::eDeleteClient:
        system("cls");
        ShowDeleteClientScreen();
        GoBackToMainMenue();
        break;

    case enMainMenueOptions::eUpdateClient:
        system("cls");
        ShowUpdateClientScreen();
        GoBackToMainMenue();
        break;

    case enMainMenueOptions::eFindClient:
        system("cls");
        ShowFindClientScreen();
        GoBackToMainMenue();
        break;

 

    case enMainMenueOptions::eExit:
        system("cls");
        ShowEndScreen();
        break;
    }

}

void ShowMainMenue()
{

    system("cls");
    cout << "==========================================\n";
    cout << "\t\tMain Menue Screen\n";
    cout << "==========================================\n";
    cout << "\t[1] Show Client List.\n";
    cout << "\t[2] Add New Client.\n";
    cout << "\t[3] Delete Client.\n";
    cout << "\t[4] Update Client Info.\n";
    cout << "\t[5] Find Client.\n";
    cout << "\t[6] Exit.\n";
    cout << "===========================================\n";
    PerformMainMenueOption((enMainMenueOptions)ReadMainMenueOption());
}
int main()
{
    ShowMainMenue();
    system("pause>0");
    return 0;
}
