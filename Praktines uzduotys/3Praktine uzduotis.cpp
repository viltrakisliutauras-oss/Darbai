#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;
int main()
{
    string kategorijos[100], pavadinimai[100];
    do
    {
        cout << "\n===== DVIRACIU PARDUOTUVE =====" << endl;
        cout << "1. Nuskaityti duomenis" << endl;
        cout << "2. Parodyti visas prekes" << endl;
        cout << "3. Parodyti kategorija" << endl;
        cout << "4. Uzsakymo suma" << endl;
        cout << "5. Kategoriju sumos" << endl;
        cout << "6. Issaugoti ataskaita" << endl;
        cout << "7. Baigti darba" << endl;
        cout << "Pasirinkimas: ";
        cin >> choice;
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Iveskite skaiciu!" << endl;
            continue;
        }
        switch (choice)
        {
            case 1: