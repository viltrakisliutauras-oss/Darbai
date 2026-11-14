#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;
int main()
{
    string kategorijos[100], pavadinimai[100];
    double kainos[100];
    int kiekiai[100];
    int n = 0, choice, nuskaityta = 0;
    do {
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
        switch (choice) {
            case 1: {
                ifstream in("uzsakymas.txt");
                if (!in)
                {cout << "Nepavyko atidaryti failo!" << endl;
                    break;
                }
                in >> n;
                in.ignore(10000, '\n');
                if (n < 1 || n > 100)
                {cout << "Neteisingas prekiu kiekis!" << endl;
                    break;
                }
                int klaida = 0;
                for (int i = 0; i < n; i++)
                {
                    string eilute;
                    getline(in, eilute);
                    int a = eilute.find(';');
                    int b = eilute.find(';', a + 1);
                    int c = eilute.find(';', b + 1);
                    if (a == -1 || b == -1 || c == -1)
                    {
                        klaida = 1;
                        break;
                    }
                    kategorijos[i] = eilute.substr(0, a);
                    pavadinimai[i] = eilute.substr(a + 1, b - a - 1);
                    kainos[i] = stod(eilute.substr(b + 1, c - b - 1));
                    kiekiai[i] = stoi(eilute.substr(c + 1));
                    if (kainos[i] <= 0 || kiekiai[i] <= 0)
                    {
                        klaida = 1;
                        break;
                    }
                }
                in.close();
                if (klaida == 1)
                {cout << "Neteisingi duomenys faile!" << endl;
                    nuskaityta = 0;
                }
                else
                {cout << "Duomenys nuskaityti!" << endl;
                    nuskaityta = 1;
                }
                break;
            }
            case 7:
            {cout << "Programa baigta." << endl;
                break;
            }
            default:
            {cout << "Tokio pasirinkimo nera!" << endl;}
        }
    } while (choice != 7);
        return 0;
    }