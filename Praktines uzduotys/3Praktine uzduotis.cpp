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
                { string eilute;
                    getline(in, eilute);
                    int a = eilute.find(';');
                    int b = eilute.find(';', a + 1);
                    int c = eilute.find(';', b + 1);
                    if (a == -1 || b == -1 || c == -1)
                    { klaida = 1;
                        break;
                    }
                    kategorijos[i] = eilute.substr(0, a);
                    pavadinimai[i] = eilute.substr(a + 1, b - a - 1);
                    kainos[i] = stod(eilute.substr(b + 1, c - b - 1));
                    kiekiai[i] = stoi(eilute.substr(c + 1));
                    if (kainos[i] <= 0 || kiekiai[i] <= 0)
                    { klaida = 1;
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
            case 2: {
                if (nuskaityta == 0)
                {cout << "Pirmiausia nuskaitykite duomenis!" << endl;
                    break;
                }
                cout << fixed << setprecision(2);
                for (int i = 0; i < n; i++)
                {double suma = kainos[i] * kiekiai[i];
                    double nuolaida = 0;
                    if (kiekiai[i] >= 10)
                        nuolaida = suma * 0.10;
                    cout << "\nKategorija: " << kategorijos[i] << endl;
                    cout << "Preke: " << pavadinimai[i] << endl;
                    cout << "Kaina: " << kainos[i] << " Eur" << endl;
                    cout << "Kiekis: " << kiekiai[i] << endl;
                    cout << "Suma: " << suma << " Eur" << endl;
                    cout << "Nuolaida: " << nuolaida << " Eur" << endl;
                    cout << "Galutine suma: " << suma - nuolaida << " Eur" << endl;
                }
                break;
            }
            case 3: {
                if (nuskaityta == 0)
                {cout << "Pirmiausia nuskaitykite duomenis!" << endl;
                    break;
                }
                string kategorija;
                cout << "Iveskite kategorija: ";
                cin.ignore(10000, '\n');
                getline(cin, kategorija);
                int rasta = 0;
                for (int i = 0; i < n; i++)
                {if (kategorijos[i] == kategorija)
                    {cout << pavadinimai[i] << " - "
                             << kainos[i] << " Eur, kiekis: "
                             << kiekiai[i] << endl;
                        rasta = 1;
                    }
                }
                if (rasta == 0)
                    cout << "Tokios kategorijos nera!" << endl;
                break;
            }
            case 4: {
                if (nuskaityta == 0)
                {cout << "Pirmiausia nuskaitykite duomenis!" << endl;
                    break;
                }
                double suma = 0;
                for (int i = 0; i < n; i++)
                {double eilutesSuma = kainos[i] * kiekiai[i];
                    if (kiekiai[i] >= 10)
                        eilutesSuma *= 0.90;
                    suma += eilutesSuma;
                }
                cout << fixed << setprecision(2);
                cout << "Visa uzsakymo suma: " << suma << " Eur" << endl;
                break;
            }
            case 5: {
                if (nuskaityta == 0)
                {cout << "Pirmiausia nuskaitykite duomenis!" << endl;
                    break;
                }
                cout << fixed << setprecision(2);
                for (int i = 0; i < n; i++)
                {int jauBuvo = 0;
                    for (int j = 0; j < i; j++)
                    {if (kategorijos[i] == kategorijos[j])
                            jauBuvo = 1;
                    }
                    if (jauBuvo == 0)
                    {double suma = 0;
                        for (int j = 0; j < n; j++)
                        {if (kategorijos[i] == kategorijos[j])
                            {double eilutesSuma = kainos[j] * kiekiai[j];
                                if (kiekiai[j] >= 10)
                                    eilutesSuma *= 0.90;
                                suma += eilutesSuma;
                            }
                        }
                        cout << kategorijos[i] << ": " << suma << " Eur" << endl;
                    }
                }
                break;
            }
            case 6: {
                if (nuskaityta == 0)
                {cout << "Pirmiausia nuskaitykite duomenis!" << endl;
                    break;
                }
                ofstream out("ataskaita.txt");
                if (!out)
                {cout << "Nepavyko sukurti ataskaitos!" << endl;
                    break;
                }
                out << fixed << setprecision(2);
                double bendraSuma = 0;
                out << "DVIRACIU PARDUOTUVES ATASKAITA\n\n";
                for (int i = 0; i < n; i++)
                {double suma = kainos[i] * kiekiai[i];
                    double nuolaida = 0;
                    if (kiekiai[i] >= 10)
                        nuolaida = suma * 0.10;
                    out << "Kategorija: " << kategorijos[i] << endl;
                    out << "Preke: " << pavadinimai[i] << endl;
                    out << "Kaina: " << kainos[i] << " Eur" << endl;
                    out << "Kiekis: " << kiekiai[i] << endl;
                    out << "Suma: " << suma << " Eur" << endl;
                    out << "Nuolaida: " << nuolaida << " Eur" << endl;
                    out << "Galutine suma: " << suma - nuolaida << " Eur\n\n";
                    bendraSuma += suma - nuolaida;
                } out << "Visa uzsakymo suma: " << bendraSuma << " Eur" << endl;
                out.close();
                cout << "Ataskaita issaugota!" << endl;
                break;
            }
            case 7: {
                cout << "Programa baigta." << endl;
                break;
            }
            default:
            {cout << "Tokio pasirinkimo nera!" << endl;}
        }
    } while (choice != 7);
        return 0;
    }