// Project1 _ Bank1.cpp : This file contains the 'main' function. Program execution begins and ends there.
//
#include<string>
#include<iomanip>
#include<vector>
#include<iostream>
#include<fstream>
using namespace std;

const string ClientFileName = "Clients.txt";



void ShowMainMenue();

enum enMinMenueOption{ShowClient=1,AddNewClient=2,DeleteClient=3,UpdateClient=4,FindClient=5,Exit=6};

struct sClient
{
    string AccontNumber;
    string PinCode;
    string Name;
    string Phone;
    double AccountBalance;
    bool MarkforDelete = false;
};








vector<string> SplitString(string S1, string Delim) {
    vector<string>vString;
    short pos = 0;
    string Word;
    while ((pos = S1.find(Delim)) != std::string::npos) {
        Word = S1.substr(0, pos);
        if (Word != "")
        {
            vString.push_back(Word);

        }

        S1.erase(0, pos + Delim.length());
    }

    if (S1 != "")
    {
        vString.push_back(S1);
    }
    return vString;

}

sClient ConvertLineToRecord(string Line, string Seperator = "#//#") {
    sClient Client;
    vector<string>vClientData;

    vClientData = SplitString(Line, Seperator);

    Client.AccontNumber = vClientData[0];
    Client.PinCode = vClientData[1];
    Client.Name = vClientData[2];
    Client.Phone = vClientData[3];
    Client.AccountBalance = stod(vClientData[4]); //Case String to double

    return Client;

}

vector<sClient> LoadClientDataFromFile(string FileName) {
    vector <sClient>vClients;
    fstream Myfile;
    Myfile.open(FileName, ios::in);
    if (Myfile.is_open())
    {
        string Line;
        sClient Client;

        while (getline(Myfile, Line)) {
            Client = ConvertLineToRecord(Line);
            vClients.push_back(Client);
        }
        Myfile.close();
    }
    return vClients;
}

bool FindClientByAccuntNumber(string AccountNumber, vector<sClient> vClient, sClient& Client) {



    for (sClient C : vClient)
    {
        if (C.AccontNumber == AccountNumber)
        {
            Client = C;
            return true;
        }
    }
    return false;
}




//    [1]    +++++++++++++++++++++++++++++   ShowAllClientSecreen ++++++++++++++++++++++++++++++

void PrintClientRecords(sClient Client)
{
    cout << "|  " << setw(15) << left << Client.AccontNumber;
    cout << "|  " << setw(10) << left << Client.PinCode;
    cout << "|  " << setw(40) << left << Client.Name;
    cout << "|  " << setw(12) << left << Client.Phone;
    cout << "|  " << setw(12) << left << Client.AccountBalance;

}
void ShowAllClientSecreen() {
    vector<sClient>vClient = LoadClientDataFromFile(ClientFileName);
    cout << "\n\t\t\t\t\tClient List (" << vClient.size() << ") Client(s).";

    cout << "\n___________________________________________________________________";
    cout << "____________________________________________\n";


    cout << "|  " << left << setw(15) << "Acount Number";
    cout << "|  " << left << setw(10) << "Pin Code";
    cout << "|  " << left << setw(40) << "Client Name";
    cout << "|  " << left << setw(12) << "Phone";
    cout << "|  " << left << setw(12) << "Balance";


    cout << "\n___________________________________________________________________";
    cout << "____________________________________________\n";
    if (vClient.size() == 0)
        cout << "\t\t\tNo Client Available In the System !";
    else

        for (sClient Client : vClient) {
            PrintClientRecords(Client);
            cout << endl;
        }



    cout << "\n___________________________________________________________________";
    cout << "____________________________________________\n";

}
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++







 //    [2]    +++++++++++++++++++++++++++++   ShowAddNewClientsSecreen ++++++++++++++++++++++++++++++


bool ClientExistByAccountNumber(string AccountNumber,string FileName)
{
    vector <sClient>vClients;
    fstream Myfile;
    Myfile.open(FileName, ios::in);//read Mode
    if (Myfile.is_open())
    {
        string Line;
        sClient Client;

        while (getline(Myfile, Line)) {
            Client = ConvertLineToRecord(Line);
            if (Client.AccontNumber == AccountNumber) {
                Myfile.close();
                return true;
            }
            vClients.push_back(Client);
        }
        Myfile.close();
    }
    return false;
}

sClient ReadNewClint() {

    sClient Client;


    cout << "\n Enter Account Number : ";
    //Usage of std::ws Will extract allthe whitespace character
    getline(cin >> ws, Client.AccontNumber);


    while (ClientExistByAccountNumber(Client.AccontNumber, ClientFileName)) {
        cout << "\n Client with [" << Client.AccontNumber << "] already exists , Enter another Account Number ?";
        getline(cin >> ws, Client.AccontNumber);

    }


    cout << "\n Enter PinCode : ";
    getline(cin, Client.PinCode);


    cout << "\n Enter Name : ";
    getline(cin, Client.Name);


    cout << "\n Enter Phone: ";
    cin >> Client.Phone;


    cout << "\n Enter Account Balance : ";
    cin >> Client.AccountBalance;


    return Client;
}

string ConvertRecordToLine(sClient Client, string Seperator = "#//#") {
    string StClientRecord = "";
    StClientRecord += Client.AccontNumber + Seperator;
    StClientRecord += Client.PinCode + Seperator;
    StClientRecord += Client.Name + Seperator;
    StClientRecord += Client.Phone + Seperator;
    StClientRecord += to_string(Client.AccountBalance);

    return StClientRecord;

}
void AddDataLineToFile(string FileName, string stDataLine) {

    fstream Myfile;


    Myfile.open(FileName, ios::out | ios::app);
    if (Myfile.is_open())
    {

        Myfile << stDataLine << endl;
        Myfile.close();

    }
}

void AddNewClients() {
    sClient Client;
    Client = ReadNewClint();
    AddDataLineToFile(ClientFileName, ConvertRecordToLine(Client));
}
void AddClients() {
    char AddMoer = 'Y';
    do
    {
       // system("cls");
        cout << "Adding New Client:\n\n";

        AddNewClients();
        cout << "\nClient Added Successfully , do you to add more Client ? ";
        cin >> AddMoer;


    } while (toupper(AddMoer) == 'Y');

}

void ShowAddNewClientsSecreen() {
    cout << " ____________________________________\n";
    cout << "\tAdd New Clients Screen .\n";
    cout << " ____________________________________\n";
    AddClients();
}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++















//    [3]    +++++++++++++++++++++++++++++   ShowDeleteClientScreem ++++++++++++++++++++++++++++++



string ReadClientAccountNuber() {
    string AccountNumber = "";
    cout << "Pleas Enter Account Number ?";

    cin >> AccountNumber;
    return AccountNumber;
}
void PrintClientCard(sClient Client) {
    cout << "\n The Flowing is The extracted Client Record : \n";

    cout << "\n\n AccontNumber   :" << Client.AccontNumber;
    cout << "\n\n PinCode        :" << Client.PinCode;
    cout << "\n\n Name           :" << Client.Name;
    cout << "\n\n Phone          :" << Client.Phone;
    cout << "\n\n AccountBalance:" << Client.AccountBalance;
}

bool MarkClientForDeleteByAccountNumber(string AccountNumber, vector <sClient>& vClient) {
    for (sClient& C : vClient) {
        if (C.AccontNumber == AccountNumber) {
            C.MarkforDelete = true;
            return true;
        }
    }
    return false;
}

vector<sClient> SaveClientsDataToFile(string FileName, vector<sClient> vClient) {
    fstream MyFile;
    MyFile.open(FileName, ios::out);
    string DataLine;
    if (MyFile.is_open())
    {
        for (sClient C : vClient)
        {
            if (C.MarkforDelete == false) {
                DataLine = ConvertRecordToLine(C);
                MyFile << DataLine << endl;
            }
        }
        MyFile.close();
    }
    return vClient;
}


bool DeleteClientByAccountNumber(string AccountNumber, vector<sClient>& vClient)
{

    sClient Client;
    char Answer = 'n';

    if (FindClientByAccuntNumber(AccountNumber, vClient, Client))
    {

        PrintClientCard(Client);
        cout << "\n\n Are You sure you Want Delete Thes Client ? Y/N :";
        cin >> Answer;
        if (Answer == 'Y' || Answer == 'y')
        {
            MarkClientForDeleteByAccountNumber(AccountNumber, vClient);
            SaveClientsDataToFile(ClientFileName, vClient);


            //Refrash Client
            vClient = LoadClientDataFromFile(ClientFileName);
            cout << "\n\nClient Deleted Successfully .";
            return true;
        }

    }
    else
    {
        cout << "\nClient With Account Number is Not Found !";
        return false;
    }
}


void ShowDeleteClientScreem() {
    cout << " ____________________________________\n";
    cout << "\tDelete Clients Screen .\n";
    cout << " ____________________________________\n";
    
    vector<sClient>vClient = LoadClientDataFromFile(ClientFileName);
    string AccountNumber = ReadClientAccountNuber();
    DeleteClientByAccountNumber(AccountNumber, vClient);


}

//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++











 //[4]    +++++++++++++++++++++++++++++   ShowAllClientSecreen ++++++++++++++++++++++++++++++
 

sClient ChangeClinentRecord(string AccountNumber) {


    sClient Client;


    Client.AccontNumber = AccountNumber;

    //Usage of std::ws Will extract allthe whitespace character

    cout << "\n Enter PinCode : ";
    getline(cin >> ws, Client.PinCode);


    cout << "\n Enter Name : ";
    getline(cin, Client.Name);


    cout << "\n Enter Phone: ";
    cin >> Client.Phone;


    cout << "\n Enter Account Balance : ";
    cin >> Client.AccountBalance;


    return Client;
}



bool UpdateClientByAccountNumber(string AccountNumber, vector<sClient>& vClient)
{

    sClient Client;
    char Answer = 'n';

    if (FindClientByAccuntNumber(AccountNumber, vClient, Client))
    {

        PrintClientCard(Client);
        cout << "\n\n Are You sure you Want Updataed  Thes Client ? Y/N :";
        cin >> Answer;
        if (Answer == 'Y' || Answer == 'y')
        {

            for (sClient& C : vClient)
            {
                if (C.AccontNumber == AccountNumber)
                {
                    C = ChangeClinentRecord(AccountNumber);
                    break;
                }
            }
            //Refrash Client
            SaveClientsDataToFile(ClientFileName, vClient);
            cout << "\n\nClient Updated Successfully .";
            return true;
        }

    }
    else
    {
        cout << "\nClient With Account Number(" << AccountNumber << ") is Not Found !";
        return false;
    }
}


void ShowShowClientScreem() {
    cout << " ____________________________________\n";
    cout << "\t Updata Clients Screen .\n";
    cout << " ____________________________________\n";
    vector<sClient>vClient = LoadClientDataFromFile(ClientFileName);
    string AccountNumber = ReadClientAccountNuber();
    UpdateClientByAccountNumber(AccountNumber, vClient);
}
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++









//    [5]    +++++++++++++++++++++++++++++   ShowFindClientSecreen ++++++++++++++++++++++++++++++




void ShowFindClientScreem() {
    cout << " ____________________________________\n";
    cout << "\t Find Clients Screen .\n";
    cout << " ____________________________________\n";
    vector<sClient>vClient = LoadClientDataFromFile(ClientFileName);
    sClient Client;
    string AccountNumber = ReadClientAccountNuber();
    if (FindClientByAccuntNumber(AccountNumber, vClient, Client))
        PrintClientCard(Client);
    else
        cout << "\n Client With Account Number [ " << AccountNumber << " ] is Not found !";

}
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++







//    [6]    +++++++++++++++++++++++++++++   ShowEndScreem ++++++++++++++++++++++++++++++




void ShowEndScreem() {
    cout << " ____________________________________\n";
    cout << "\t Program Ends :-) .\n";
    cout << " ____________________________________\n";

}
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++







void GoBackToMinMenue() {
    cout << "\n\nPress any Key to go Back to Menue ...";
    system("pause>0");
    ShowMainMenue();
}



void PerfromMainMenueOptron(enMinMenueOption MinMenueOption) {

    switch (MinMenueOption)
    {
    case enMinMenueOption::ShowClient:
        system("cls");
        ShowAllClientSecreen();
        GoBackToMinMenue();

        break;
    case enMinMenueOption::AddNewClient:
        system("cls");
        ShowAddNewClientsSecreen();
        GoBackToMinMenue();
        break;
    case enMinMenueOption::DeleteClient:
        system("cls");
        ShowDeleteClientScreem();
        GoBackToMinMenue();
        break;
    case enMinMenueOption:: UpdateClient:
        system("cls");
        ShowShowClientScreem();
        GoBackToMinMenue();
        break;
    case enMinMenueOption::FindClient:
        system("cls");
        ShowFindClientScreem();
        GoBackToMinMenue();
        break;
    case enMinMenueOption::Exit:
        system("cls");
        ShowEndScreem();
        GoBackToMinMenue();
        break;
    default:
        break;
    }

}




short ReadManiMenueOption() {


    cout << "Choose What do you Want to do ?[1 to 6] ? ";

    short Choise = 0;

    cin >> Choise;
    return Choise;

}


void ShowMainMenue() {

    system("scl");
    cout << "==================================================\n";
    cout << "\t\tMain Menue Screen\n";
    cout << "==================================================\n";
    cout << "\t[1] Show Client List.\n";
    cout << "\t[2] Add New Client.\n";
    cout << "\t[3] Delete Client.\n";
    cout << "\t[4] Update Client.\n";
    cout << "\t[5] Find Client.\n";
    cout << "\t[6] Exit.\n";
    cout << "==================================================\n";
    PerfromMainMenueOptron((enMinMenueOption)ReadManiMenueOption());


}














int main()
{
    ShowMainMenue();
    system("pause>0");
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
