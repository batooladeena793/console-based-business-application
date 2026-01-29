#include<iostream>
#include<fstream>
#include<conio.h>
#include<cstdio>
#include<cctype>
using namespace std;
// functions prototypes
void header();
void printMenuHeader(string mainMenu,string subMenu);
string SignIn(string uN, string uP,string userName[],string userPassword[],string userRoles[]);
bool Signup(string uN, string uP, string uR,string userNames[],string userPasswords[],string userRoles[]);
void signInUser(string userNames[],string userPasswords[],string userRoles[]);
void signupUser(string userNames[],string userPasswords[],string userRoles[]);
void bookappointment(string doctors[]);
void doctorsworking(string userNames[],string userPasswords[],string userRoles[]);
void doctorInterface(string userNames[],string userPasswords[],string userRoles[]);
void officerInterface(string userNames[],string userPasswords[],string userRoles[]);
void assistantInterface(string userNames[],string userPasswords[],string userRoles[]);
void officer(int ch,string userNames[],string userPasswords[],string userRoles[]);
void Assistant(int ch);
void doctor(int ch);
void createStock(string nm[],string stock[]);
void createHistory(string np[],string date[],string disease[],string medicine[]);
void viewHistory();
void viewStock();
void delHistory();
void delStock();
void searchMedicine(string nm[],string stock[]);
void sortStock(string nm[],string stock[]);
void searchHistory(string np[], string date[], string disease[], string medicine[]);
void sortHistory(string np[], string date[], string disease[], string medicine[]);
void loadUsers(string userNames[], string userPasswords[], string userRoles[]);
void clearScreen();
void working(string roles,string userNames[],string userPasswords[],string userRoles[],string doctors[]);

//global variables
     
string np[100],date[100],disease[100],medicine[100],nm[100],stock[100];
const int userSize = 100;
string monthname,day;
int userCount = 3;
int stockcount=0;
int historycount=0;
int main()
{   
    int op=0;
     string userNames[userSize]={"D","O","A"};
     string userPasswords[userSize]={"1","2","3"};
     string userRoles[userSize] = {"doctor","officer","assistant"};
     string doctors[userSize]={"Ayesha","Asma","Javeria","Eman","Junaid"};
     loadUsers(userNames,userPasswords,userRoles);
     while(op!=3)
     {
        header();
        string yourRole;
        cout<<"Enter your role(patient , doctor, officer, assistant): ";
        cin>>yourRole;
        {for(char &c :yourRole)
         c= tolower(c);
        }
        working(yourRole,userNames,userPasswords,userRoles,doctors);
        cout<<"Enter 1 to continue or 3 to exit";
        cin>>op;
    }
}
void working(string roles,string userNames[],string userPasswords[],string userRoles[],string doctors[])
{
    if(roles=="doctor")
    {   
        doctorsworking(userNames,userPasswords,userRoles);
    }
    else if(roles=="assistant")
    {
        assistantInterface(userNames,userPasswords,userRoles);
    }
    else if(roles=="officer")
    {
        officerInterface(userNames,userPasswords,userRoles);
    }
       else if(roles=="patient")
    {
        bookappointment(doctors);
    }
}
void header()
{
    cout<<endl<<"----------------------------------------------------"<<endl;
    cout<<"        'Pet and vet clinic system'"<<endl;
    cout<<"----------------------------------------------------"<<endl;
}
void printMenuHeader(string mainMenu, string subMenu)
{
    string msg = mainMenu + " > " + subMenu;
    cout <<endl<< msg << endl;
    cout << "------------------------------" << endl;
}
string SignIn(string uN, string uP, string userNames[],string userPasswords[],string userRoles[])
{  
    for(int i=0;i<userCount;i++)
    {
        if (userNames[i] == uN && userPasswords[i] == uP)
        {
           return userRoles[i];
        } 
    }
    fstream file;
    file.open("users.txt", ios::in);
    if(!file) 
        return "undefined"; 

    string fileUN, fileUP, fileRole;
    while(file >> fileUN >> fileUP >> fileRole)
    {
        if(fileUN == uN && fileUP == uP)
        {
            file.close();
            return fileRole;
        }
    }
    file.close();
    return "undefined"; 
}
void doctorInterface(string userNames[],string userPasswords[],string userRoles[])
{
    int choice=0;
    signInUser(userNames,userPasswords,userRoles);
    while(choice!=4)
    {
        cout<<"Enter 1 for adding new patient"<<endl;
        cout<<"Enter 2 for removing patient"<<endl;
        cout<<"Enter 3 for searching patient history"<<endl;
        cout<<"Enter 4 for exit"<<endl;
        cout<<"Enter your choice";
        cin>>choice;
    doctor(choice);
    }
}
void officerInterface(string userNames[],string userPasswords[],string userRoles[])
{
    int op=0;
    while(op!=5)
    {
    cout<<endl<<"Enter 1 for Records of patients"<<endl;
    cout<<"Enter 2 for checking stock of medicines"<<endl;
    cout << "Enter 3 for SignIn" << endl;
    cout << "Enter 4 for Signup" << endl;
    cout << "Enter 5 for Exit" << endl;
    cout<<"Enter your choice: ";
    cin>>op;  
    officer(op,userNames,userPasswords,userRoles);
    }
}
void assistantInterface(string userNames[],string userPasswords[],string userRoles[])
{
    int op=0;
    signInUser(userNames,userPasswords,userRoles);
    while(op!=4)
    {   
        cout<<"Enter 1. if you want to add medicine"<<endl;
        cout<<"Enter 2 if you want to remove medicine"<<endl;
        cout<<"Enter 3 if you want to search medicine"<<endl;
        cout<<"Enter 4 to exit"<<endl;
        cout<<"Enter your choice";
        cin>>op;
    Assistant(op);
    }
}
void officer(int ch,string userNames[],string userPasswords[],string userRoles[])
{   if(ch==1)
    { 
        viewHistory();
    }  
    if(ch==2)    
    {
        viewStock();
     } 
    if(ch==3)
      {
        signInUser(userNames,userPasswords,userRoles);
      }
    if (ch == 4)
    {
        signupUser(userNames,userPasswords,userRoles);
    }
    if(ch==5)
        {clearScreen();}
} 
void signupUser(string userNames[],string userPasswords[],string userRoles[])
{
     printMenuHeader("Login Menu", "SignUp");
     string uN, uP, uR;
     cout << "Enter USerName: ";
     cin >> uN;
     cout << "Enter USerPassword: ";
     cin >> uP;
     cout << "Enter USerRole: ";
     cin >> uR;
     bool check = Signup(uN, uP, uR,userNames,userPasswords,userRoles);
     if (check)
     cout << "Signup Successfully" << endl;
     else
      cout << "user already exists" << endl;     
} 
void signInUser(string userNames[],string userPasswords[],string userRoles[])
{
            printMenuHeader("Login Menu","SignIn");
            string uN, uP, uR;
            cout << "Enter USerName: ";
            cin >> uN;
            cout << "Enter USerPassword: ";
            cin >> uP;
            {
            uR = SignIn(uN, uP,userNames,userPasswords,userRoles);
            if (uR != "undefined")
            {
                if (uR == "doctor")
                {
                        printMenuHeader("doctor menu", "");
                        cout<<"doctor signIN successfully"<<endl;
                        return;
                }
                else if (uR == "officer")
                {
                        printMenuHeader("officer menu", "");
                        cout<<"officer signIN successfully"<<endl;   
                        return;     
                }
                else if(uR == "assistant")
                {
                        printMenuHeader("Assistant menu", "");
                        cout<<"assistant signIN successfully"<<endl;
                        return;
                }
            }
            else
                cout << "User Not Found" << endl;
        }

}
void Assistant(int ch)
{       if(ch==1)
        {
            int num;
            cout<<"Enter number of medicines you want to add now";
            cin>>num;
            for(int i=0;i<num;i++)
            {createStock(nm,stock);}
        }
        if(ch==2)
        {
            delStock();
        }
        if (ch == 3)
        {
            searchMedicine(nm, stock);
        }
        if(ch==4)
        {
            clearScreen();
        }
}               
void doctor(int ch)

{       if(ch==1) 
        {
            int num;
            cout<<"how many patients you want to add now";
            cin>>num;
            for(int i=0;i<num;i++)
            {createHistory(np,date,disease,medicine);}
        }
        if(ch==2)
        {
            delHistory();
        }
        if(ch==3)
        {
            searchHistory(np,date,disease,medicine);
        }
        if(ch==4)
        {
            clearScreen();
        }
}
void doctorsworking(string userNames[],string userPasswords[],string userRoles[])
{   string attendance;
    cout<<"Enter the name of doctor"<<endl;
    cin>>attendance;
        if(attendance=="Ayesha")
        {   cout<<"Welcome Dr.Ayesha";
            doctorInterface(userNames,userPasswords,userRoles);
        }
        else if(attendance=="Asma")
        {
            cout<<"Welcome Dr.Asma";
            doctorInterface(userNames,userPasswords,userRoles);
        }
        else if(attendance=="Javeria")
        {
            cout<<"Welcome Dr.Javeria";
            doctorInterface(userNames,userPasswords,userRoles);
        }
        else if(attendance=="Eman")
        {
            cout<<"Welcome Dr.Eman";
            doctorInterface(userNames,userPasswords,userRoles);
        }
        else if(attendance=="Junaid")
        {
            cout<<"Welcome Dr.Junaid";
            doctorInterface(userNames,userPasswords,userRoles);
        }
}
void bookappointment(string doctors[])
{
    string month, day, doctorName, more;
    int choice;
    cout << "Enter the name of the month: ";
    cin >> month;
    for (char &c : month) c = tolower(c);

    cout << "Enter the day: ";
    cin >> day;
    for (char &c : day) c = tolower(c);

    int slots[5] = {3, 2, 4, 1, 2};
    string timeSlots[5][5] = {{"10:00","11:00","12:00"},
                               {"10:30","11:30","12:30"},
                               {"09:00","10:00","11:00"},
                               {"09:30","10:30","11:30"},
                               {"08:00","09:00","10:00"}};

    while(true)
    {
        cout << "Doctors list: " << endl;
        cout << "1. Dr. Ayesha" << endl;
        cout << "2. Dr. Asma" << endl;
        cout << "3. Dr. Javeria" << endl;
        cout << "4. Dr. Eman" << endl;
        cout << "5. Dr. Junaid" << endl;
        cout << "Enter your choice (1-5): ";
        cin >> choice;

        if(choice < 1 || choice > 5)
        {
            cout << "Invalid choice! Try again." << endl;
            continue;
        }

        int index = choice - 1;
        doctorName = doctors[index];
        bool isAvailable = true;

        if(day == "sunday" && doctorName != "Junaid")
            isAvailable = false;
        else if((month=="january"||month=="may"||month=="september") && !(doctorName=="Ayesha" || doctorName=="Junaid"))
            isAvailable = false;
        else if((month=="february"||month=="june"||month=="october") && !(doctorName=="Asma" || doctorName=="Junaid"))
            isAvailable = false;
        else if((month=="march"||month=="july"||month=="november") && !(doctorName=="Javeria" || doctorName=="Junaid"))
            isAvailable = false;
        else if((month=="april"||month=="august"||month=="december") && !(doctorName=="Eman" || doctorName=="Junaid"))
            isAvailable = false;

        if(!isAvailable)
        {
            cout << "Dr." << doctorName << " is absent this day. Choose another doctor." << endl;
            continue;
        }
        if(slots[index] > 0)
        {
            slots[index]--;
            cout << "Appointment booked successfully with Dr." 
                 << doctorName << " at " << timeSlots[index][slots[index]] << endl;
            cout << "Remaining slots: " << slots[index] << endl;

            cout << "Do you want to book another slot with Dr." 
                 << doctorName << " (yes/no)? ";
            cin >> more;
            if(more == "yes")
                continue;
            else
                break;
        }
        else
        {
            cout << "Dr." << doctorName << " has no slots left. Choose another doctor." << endl;
        }
    }
}
void createStock(string nm[],string stock[])
{   ofstream file("stock.txt",ios::app);
    if(!file)
    {
        cout<<"file not created"<<endl;
        return;
    }
    cout<<"name\tStock"<<endl;
    cin>>nm[stockcount];
    cin>>stock[stockcount];
    cout<<endl;
    file<<nm[stockcount]<<"\t\t"<<stock[stockcount]<<endl;
    file.close();
    stockcount++;
    sortStock(nm,stock);
    cout<<"Medicine added and saved to file"<<endl;
} 
void createHistory(string np[],string date[],string disease[],string medicine[])
{   ofstream file("history.txt",ios::app);
    if(!file)
    {
        cout<<"file not created"<<endl;
        return;
    }
    cout<<"Patient name\tdate of checkup\t\tdisease\t\tmedicine"<<endl;
    cin>>np[historycount];
    cin.ignore();
    getline(cin,date[historycount]);
    getline(cin,disease[historycount]);
    getline(cin,medicine[historycount]);
    file<<np[historycount]<<"\t"<<date[historycount]<<"\t"<<disease[historycount]<<"\t"<<medicine[historycount]<<endl;
    file.close();
    historycount++;
    sortHistory(np,date,disease,medicine);
    cout<<"history added and saved to file"<<endl;
}
void viewHistory()
{   
    ifstream file("history.txt");
    string line;
    cout<<"Patient History:"<<endl;
    cout<<"Patient name\tdate of checkup\t\tdisease\t\tmedicine"<<endl;
    while(getline(file,line))
    {
        cout<<line<<endl;
    }
    file.close();
}
void viewStock()
{  
    ifstream file("stock.txt");
    string line;
    cout<<"pharmacy"<<endl;
    cout<<"name\tstock"<<endl;
    while(getline(file,line))
    {
        cout<<line<<endl;
    }
    file.close();
}
void delHistory()
{
    ifstream file("history.txt");
    ofstream temp("temp.txt");
    string line;
    string name;
    bool found = false;
    cout << "Enter patient name to delete: ";
    cin >> name;
    while (getline(file, line))
    {
        if (line.find(name) != string::npos)
        {
            found = true;
            continue;
        }
        temp << line << endl;
    }
    file.close();
    temp.close();
    remove("history.txt");
    rename("temp.txt", "history.txt");
    if (found)
        cout << "Patient history deleted successfully " << endl;
    else
        cout << "Patient not found " << endl;
}
void delStock()
{
    ifstream file("stock.txt");
    ofstream temp("temp.txt");
    string line;
    string name;
    bool found = false;
    cout << "Enter medicine name to delete: ";
    cin >> name;
    while (getline(file, line))
    {
        if (line.find(name) != string::npos)
        {
            found = true;
            continue;
        }
        temp << line << endl;
    }
    file.close();
    temp.close();
    remove("stock.txt");
    rename("temp.txt", "stock.txt");
    if (found)
        cout << "Medicine deleted successfully " << endl;
    else
        cout << "Medicine not found " << endl;
}
bool Signup(string uN, string uP, string uR, string userNames[],string userPasswords[],string userRoles[])
{
        for (int idx = 0; idx < userCount; idx++)
        {
            if (userNames[idx] == uN && userPasswords[idx] == uP)
            {
                return false;
            }
        }
        fstream file;
    file.open("users.txt", ios::in);
    if(file)
    {
        string fUN, fUP, fRole;
        while(file >> fUN >> fUP >> fRole)
        {
            if(fUN == uN)
            {
                file.close();
                return false; 
            }
        }
        file.close();
    }
         if (userCount < userSize)
    {
   
        userNames[userCount] = uN;
        userPasswords[userCount] = uP;
        userRoles[userCount] = uR;
        userCount++;
    fstream file;
    file.open("users.txt",ios::out);
    if(!file)
    {
        cout<<"Error in creating file!"<<endl;
        return false;
    }
    file.close();
    file.open("users.txt",ios::app);
    if(!file)
    {
        cout<<"Error opening users file!"<<endl;
        return false;
    }
    file<<uN<<" "<<uP<<" "<<uR<<endl;
    file.close();
    return true;
}
        return false;
}
void searchMedicine(string nm[], string stock[])
{
    string key;
    bool found = false;

    cout << "Enter medicine name to search: ";
    cin >> key;

    for (int i = 0; i < stockcount; i++)
    {
        if (nm[i] == key)
        {
            cout << "Medicine Found!" << endl;
            cout << "Name: " << nm[i] << endl;
            cout << "Stock: " << stock[i] << endl;
            found = true;
            break;
        }
    }

    if (!found)
        cout << "Medicine not found!" << endl;
}
void sortStock(string nm[], string stock[])
{
    string tempName, tempStock;

    for (int i = 0; i < stockcount - 1; i++)
    {
        for (int j = 0; j < stockcount - i - 1; j++)
        {
            if (nm[j] > nm[j + 1])
            {
                tempName = nm[j];
                nm[j] = nm[j + 1];
                nm[j + 1] = tempName;

                tempStock = stock[j];
                stock[j] = stock[j + 1];
                stock[j + 1] = tempStock;
            }
        }
    }

    cout <<endl<< "Stock sorted successfully!";
    cout<<endl<< "Name\t\tStock"<<endl;
    for (int i = 0; i < stockcount; i++)
    {
        cout << nm[i] << "\t\t" << stock[i] << endl;
    }
}
void searchHistory(string np[], string date[], string disease[], string medicine[])
{
    string key;
    bool found = false;

    cout << "Enter patient name to search: ";
    cin >> key;

    cout << "\nPatient name\tDate\t\tDisease\t\tMedicine\n";

    for (int i = 0; i < historycount; i++)
    {
        if (np[i] == key)
        {
            cout << np[i] << "\t\t"
                 << date[i] << "\t"
                 << disease[i] << "\t"
                 << medicine[i] << endl;
            found = true;
        }
    }

    if (!found)
        cout << "Patient record not found!" << endl;
}
void sortHistory(string np[], string date[], string disease[], string medicine[])
{
    string tempName, tempDate, tempDisease, tempMedicine;

    for (int i = 0; i < historycount - 1; i++)
    {
        for (int j = 0; j < historycount - i - 1; j++)
        {
            if (np[j] > np[j + 1])
            {
                tempName = np[j];
                np[j] = np[j + 1];
                np[j + 1] = tempName;

                tempDate = date[j];
                date[j] = date[j + 1];
                date[j + 1] = tempDate;

                tempDisease = disease[j];
                disease[j] = disease[j + 1];
                disease[j + 1] = tempDisease;

                tempMedicine = medicine[j];
                medicine[j] = medicine[j + 1];
                medicine[j + 1] = tempMedicine;
            }
        }
    }

    cout << "\nPatient history sorted successfully!\n";
    cout << "Patient name\tDate\t\tDisease\t\tMedicine\n";

    for (int i = 0; i < historycount; i++)
    {
        cout << np[i] << "\t\t"
             << date[i] << "\t"
             << disease[i] << "\t"
             << medicine[i] << endl;
    }
}
void loadUsers(string userNames[], string userPasswords[], string userRoles[])
{
    fstream file;
    file.open("users.txt", ios::in);  
    if (!file)
    {
        cout << "users.txt not found. Starting with default users." << endl;
        return;
    }

    string uN, uP, uR;
    userCount = 0; 
    while (file >> uN >> uP >> uR)
    {
        userNames[userCount] = uN;
        userPasswords[userCount] = uP;
        userRoles[userCount] = uR;
        userCount++;
        if(userCount >= userSize) 
        {break;} 
    }

    file.close();
}
void clearScreen()
{
    cout<<"Enter any key to continue";
    getche();
    system("cls");
}
