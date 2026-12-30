#include <iostream>
#include <fstream>
#include <string>
using namespace std;

bool valid_username(string username){
    bool uppercase = false;
    bool lowercase = false;
    bool digit = false;
    if(username.length()<8){
        return false;
    }
    for(int i =0;i<username.length();i++){
        if(username[i]>= 'A' && username[i] <= 'Z'){
            uppercase = true;
        }
        else if(username[i]>='a' && username[i] <= 'z'){
            lowercase = true;
        }
        else if(username[i]>= '0'&& username[i] <= '9'){
            digit = true;
        }
        else{
            return false;
        }
        
    }
    if(uppercase && lowercase && digit){
        return true;
    }
    return false;
}

bool valid_password(string password){
    if(password.length() != 6){
        return false;
    }
    for(int i =0;i< password.length();i++){
        if(password[i] < '0' || password[i] > '9'){
            return false;
        }

    }
    return true;
}


void registration()
{
    string username, password;
    string u, p;

    cout << "\nEnter username: ";
    cin >> username;

    if(!valid_username(username)){
        cout<<"\n INVALID USERNAME!";
        cout<<"\n Username must contain at least 8 characters";
        cout<<"\n Including uppercase,lowercase,digits";
        return;
    }

    cout << "Enter password: ";
    cin >> password;

    if(!valid_password(password)){
        cout<<"\n INVALID PASSWORD";
        cout<<"\n password must contain exactly 6 digits";
        return;
    }


    ifstream read("users.txt");

    while (read >> u >> p)
    {
        if (u == username)
        {
            cout << "\nUsername already exists!";
            read.close();
            return;
        }
    }

    read.close();

    // Store username and password
    ofstream write("users.txt", ios::app);

    write << username << " " << password << endl;

    write.close();

    cout << "\nRegistration successful!";
}

// Login function
void login()
{
    string username, password;
    string u, p;
    bool found = false;

    cout << "\nEnter username: ";
    cin >> username;

    if(!valid_username(username)){
        cout<<"\n INVALID USERNAME!";
        cout<<"\n Please enter a valid username";
        return;
    }

    cout << "Enter password: ";
    cin >> password;
    if(!valid_password(password)){
        cout<<"\n INVALID PASSWORD!";
        cout<<"\n please enter the valid password";
        cout<<"\n password must contain only 6 digits";
        return;
    }

    ifstream read("users.txt");

    while (read >> u >> p)
    {
        if (u == username && p == password)
        {
            found = true;
            break;
        }
    }

    read.close();

    if (found)
    {
        cout << "\nLOGIN SUCCESEFULL!"<<endl;
        cout<<"WELCOME"<<" "<<username;
    }
    else
    {
        cout << "\nINVALID USERNAME OR PASSWORD!";
    }
}

int main()
{
    int choice;

    do
    {
        cout << "\n\n========== LOGIN AND REGESTRATION SYSTEM ===========";
        cout << "\n1. Register";
        cout << "\n2. Login";
        cout << "\n3. Exit";

        cout << "\nEnter your choice(choices must be in digits): ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                registration();
                break;

            case 2:
                login();
                break;

            case 3:
                cout << "==================== THANK YOU! ====================";
                break;

            default:
                cout << "\nINVALID CHOICE!";
        }

    } while (choice != 3);

    return 0;
}