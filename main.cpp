/*1
    Project: Telephone Diary
    --------------------------------
    Stores contact info (ID, Name, Address, Phone, Mobile, Email) of persons
    in a binary file "phone.dat".

    Menu:
      1 => Add a new contact
      2 => Search contact information from name
      3 => Search contact information from mobile
      4 => Display all contact information (sorted alphabetically by name)
      5 => Update a particular contact (by ID)
      6 => Delete a particular contact (by ID)
      7 => Exit
*/

#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
#include <cstdlib>

using namespace std;

const char* fileName = "phone.dat";

class Person
{
private:
    int ID;
    char Name[20];
    char Address[50];
    char Phone[10];
    char Mobile[10];
    char Email[30];

public:
    void ReadData();
    void DisplayRecord();
    void DisplayHeader();

    int GetID()         { return ID; }
    char* GetName()     { return Name; }
    char* GetAddress()  { return Address; }
    char* GetPhone()    { return Phone; }
    char* GetMobile()   { return Mobile; }
    char* GetEmail()    { return Email; }
};

void Person::ReadData()
{
    cout << endl << "ID: ";
    cin >> ID;
    cout << "Name: ";
    cin >> Name;
    cout << "Address: ";
    cin >> Address;
    cout << "Phone: ";
    cin >> Phone;
    cout << "Mobile: ";
    cin >> Mobile;
    cout << "Email: ";
    cin >> Email;
}

void Person::DisplayHeader()
{
    cout << endl
         << setw(4)  << "ID"
         << setw(10) << "Name"
         << setw(10) << "Address"
         << setw(10) << "Phone"
         << setw(10) << "Mobile"
         << setw(15) << "Email" << endl;
}

void Person::DisplayRecord()
{
    cout << setw(4)  << ID
         << setw(10) << Name
         << setw(10) << Address
         << setw(10) << Phone
         << setw(10) << Mobile
         << setw(15) << Email << endl;
}

// ---------- helper to bubble-sort an array of Person by Name ----------
void sortByName(Person prs[], int counter)
{
    Person temp;
    for (int i = 0; i < counter; i++)
        for (int j = i + 1; j < counter; j++)
            if (strcmp(prs[i].GetName(), prs[j].GetName()) > 0)
            {
                temp   = prs[i];
                prs[i] = prs[j];
                prs[j] = temp;
            }
}

int main()
{
    Person p, p1;
    char option;
    char ch;
    int ID;
    char NameBuf[20];
    char MobileBuf[10];
    bool isFound;

    fstream file;
    // open for read/write, create the file if it doesn't exist yet
    file.open(fileName, ios::in | ios::out | ios::binary);
    if (!file)
    {
        // file doesn't exist -> create it
        file.open(fileName, ios::out | ios::binary);
        file.close();
        file.open(fileName, ios::in | ios::out | ios::binary);
    }

    do
    {
        cout << endl << "*************************************************" << endl;
        cout << "********* Welcome to Telephone Diary System ********" << endl;
        cout << "*************************************************" << endl;
        cout << "1 => Add a new contact" << endl;
        cout << "2 => Search contact information from name" << endl;
        cout << "3 => Search contact information from mobile" << endl;
        cout << "4 => Display all contact information" << endl;
        cout << "5 => Update a particular contact" << endl;
        cout << "6 => Delete a particular contact (by ID)" << endl;
        cout << "7 => Exit from the program" << endl;
        cout << "*************************************************" << endl;
        cout << "Enter your option: ";
        cin >> option;

        switch (option)
        {
        case '1':
        {
            p.ReadData();

            // check if mobile number already exists
            isFound = false;
            file.clear();
            file.seekg(0, ios::beg);
            while (file.read((char*)&p1, sizeof(p1)))
            {
                if (strcmp(p1.GetMobile(), p.GetMobile()) == 0)
                {
                    isFound = true;
                    break;
                }
            }

            if (isFound)
            {
                cout << endl << "The contact having this mobile no. already exists.";
                break;
            }

            file.clear();
            file.seekp(0, ios::end);
            file.write((char*)&p, sizeof(p));
            file.flush();
            cout << endl << "New contact has been added successfully...";
            break;
        }

        case '2':
        {
            isFound = false;
            cout << endl << "Enter name to be searched: ";
            cin >> NameBuf;

            file.clear();
            file.seekg(0, ios::beg);
            while (file.read((char*)&p1, sizeof(p1)))
            {
                if (strcmp(p1.GetName(), NameBuf) == 0)
                {
                    p1.DisplayHeader();
                    p1.DisplayRecord();
                    isFound = true;
                    break;
                }
            }
            if (!isFound)
                cout << endl << "Contact Not Found for name " << NameBuf;
            break;
        }

        case '3':
        {
            isFound = false;
            cout << endl << "Enter mobile number to search: ";
            cin >> MobileBuf;

            file.clear();
            file.seekg(0, ios::beg);
            while (file.read((char*)&p1, sizeof(p1)))
            {
                if (strcmp(p1.GetMobile(), MobileBuf) == 0)
                {
                    p1.DisplayHeader();
                    p1.DisplayRecord();
                    isFound = true;
                    break;
                }
            }
            if (!isFound)
                cout << endl << "Contact Not Found for mobile number " << MobileBuf;
            break;
        }

        case '4':
        {
            cout << endl << "********** All Contacts **********";
            Person prs[100];
            int counter = 0;

            file.clear();
            file.seekg(0, ios::beg);
            while (file.read((char*)&p1, sizeof(p1)) && counter < 100)
            {
                prs[counter] = p1;
                counter++;
            }

            if (counter == 0)
            {
                cout << endl << "No contacts found.";
                break;
            }

            sortByName(prs, counter);

            prs[0].DisplayHeader();
            for (int i = 0; i < counter; i++)
                prs[i].DisplayRecord();
            break;
        }

        case '5':
        {
            isFound = false;
            int recordNo = 0;
            cout << endl << "Enter ID of person to be updated: ";
            cin >> ID;

            file.clear();
            file.seekg(0, ios::beg);
            while (file.read((char*)&p1, sizeof(p1)))
            {
                if (p1.GetID() == ID)
                {
                    isFound = true;
                    break;
                }
                recordNo++;
            }

            if (!isFound)
            {
                cout << endl << "Contact Not Found for ID# " << ID;
                break;
            }

            cout << endl << "The old record of person having ID " << ID << " is: ";
            p1.DisplayHeader();
            p1.DisplayRecord();

            cout << endl << "Enter new record for person having ID " << ID;
            p1.ReadData();

            int location = recordNo * sizeof(p1);
            file.clear();
            file.seekp(location, ios::beg);
            file.write((char*)&p1, sizeof(p1));
            file.flush();
            cout << endl << "Contact updated successfully...";
            break;
        }

        case '6':
        {
            isFound = false;
            cout << endl << "Enter Person ID to be deleted: ";
            cin >> ID;

            file.clear();
            file.seekg(0, ios::beg);

            ofstream temp("temp.dat", ios::out | ios::binary);
            while (file.read((char*)&p1, sizeof(p1)))
            {
                if (p1.GetID() == ID)
                {
                    isFound = true;   // skip writing this record = deleted
                    continue;
                }
                temp.write((char*)&p1, sizeof(p1));
            }
            temp.close();
            file.close();

            remove(fileName);
            rename("temp.dat", fileName);

            file.clear();
            file.open(fileName, ios::in | ios::out | ios::binary);

            if (isFound)
                cout << endl << "Contact deleted successfully...";
            else
                cout << endl << "Contact Not Found for person having ID " << ID;
            break;
        }

        case '7':
            file.close();
            exit(0);

        default:
            cout << endl << "Invalid option";
            break;
        }

        cout << endl << endl << "Do you want to continue...? y/n: ";
        cin >> ch;

    } while (ch != 'n' && ch != 'N');

    file.close();
    return 0;
}
