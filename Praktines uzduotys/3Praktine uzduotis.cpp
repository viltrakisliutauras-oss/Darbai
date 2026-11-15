#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;
int nuskaityti(string kategorijos[], string pavadinimai[], double kainos[], int kiekiai[], int &n)
{
    ifstream in("uzsakymas.txt");
    if (!in)
        return 0;
    if (!(in >> n))
        return 0;
    in.ignore(10000, '\n');
    if (n < 1 || n > 100)
        return 0;
    for (int i = 0; i < n; i++)
    {string eilute;
        if (!getline(in, eilute))
            return 0;
        int a = eilute.find(';');
        int b = eilute.find(';', a + 1);
        int c = eilute.find(';', b + 1);
        if (a == -1 || b == -1 || c == -1)
            return 0;
        kategorijos[i] = eilute.substr(0, a);
        pavadinimai[i] = eilute.substr(a + 1, b - a - 1);
        try
        {string kaina = eilute.substr(b + 1, c - b - 1);
            string kiekis = eilute.substr(c + 1);
            size_t p1, p2;
            kainos[i] = stod(kaina, &p1);
            kiekiai[i] = stoi(kiekis, &p2);
            if (p1 != kaina.length() || p2 != kiekis.length())
                return 0;
        }
        catch (...)
        {return 0;
        }
        if (kainos[i] <= 0 || kiekiai[i] <= 0)
            return 0;
        if (kategorijos[i] != "Dviraciai" && kategorijos[i] != "Dalys" && kategorijos[i] != "Aksesuarai")
            return 0;
    }
    in.close();
    return 1;
}
double eilutesSuma(double kaina, int kiekis)
{
    return kaina * kiekis;
}
double skaiciuotiNuolaida(double suma, int kiekis)
{if (kiekis >= 10)
        return suma * 0.10;
    return 0;
}
double kategorijosSuma(string kategorijos[], double kainos[], int kiekiai[], int n, string kategorija)
{double suma = 0;
    for (int i = 0; i < n; i++)
    {if (kategorijos[i] == kategorija)
        {double prekesSuma = eilutesSuma(kainos[i], kiekiai[i]);
            double nuolaida = skaiciuotiNuolaida(prekesSuma, kiekiai[i]);
            suma += prekesSuma - nuolaida;
        }
    }
    return suma;
}
void ataskaita(ostream &out, string kategorijos[], string pavadinimai[], double kainos[], int kiekiai[], int n)
{double sumaPries = 0, nuolaidos = 0, galutine = 0;
    out << fixed << setprecision(2);
    out << "DVIRACIU PARDUOTUVES ATASKAITA\n\n";
    out << "Kategorija | Preke | Kaina | Kiekis | Suma | Nuolaida | Moketi\n";
    for (int i = 0; i < n; i++)
    {double suma = eilutesSuma(kainos[i], kiekiai[i]);
        double nuolaida = skaiciuotiNuolaida(suma, kiekiai[i]);
        out << kategorijos[i] << " | " << pavadinimai[i] << " | "
            << kainos[i] << " | " << kiekiai[i] << " | "
            << suma << " | " << nuolaida << " | " << suma - nuolaida << endl;
        sumaPries += suma;
        nuolaidos += nuolaida;
        galutine += suma - nuolaida;
    }
    out << "\nSuma pries nuolaidas: " << sumaPries << " Eur" << endl;
    out << "Bendra nuolaida: " << nuolaidos << " Eur" << endl;
    out << "Galutine uzsakymo suma: " << galutine << " Eur" << endl;

    out << "\nKategoriju sumos:\n";
    out << "Dviraciai: " << kategorijosSuma(kategorijos, kainos, kiekiai, n, "Dviraciai") << " Eur" << endl;
    out << "Dalys: " << kategorijosSuma(kategorijos, kainos, kiekiai, n, "Dalys") << " Eur" << endl;
    out << "Aksesuarai: " << kategorijosSuma(kategorijos, kainos, kiekiai, n, "Aksesuarai") << " Eur" << endl;
}
int main()
{
    string kategorijos[100], pavadinimai[100];
    double kainos[100];
    int kiekiai[100];
    int n = 0, choice = 0, nuskaityta = 0;
    nuskaityta = nuskaityti(kategorijos, pavadinimai, kainos, kiekiai, n);
    if (nuskaityta == 0)
    {cout << "Nepavyko nuskaityti duomenu!" << endl;
        return 0;
    }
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
                nuskaityta = nuskaityti(kategorijos, pavadinimai, kainos, kiekiai, n);
                if (nuskaityta == 1)
                    cout << "Duomenys nuskaityti!" << endl;
                else
                    cout << "Neteisingi duomenys faile!" << endl;
                break;
            }
            case 2: {
                if (nuskaityta == 0)
                {cout << "Pirmiausia nuskaitykite duomenis!" << endl;
                    break;
                }
                cout << fixed << setprecision(2);
                for (int i = 0; i < n; i++) {
                    double suma = eilutesSuma(kainos[i], kiekiai[i]);
                double nuolaida = skaiciuotiNuolaida(suma, kiekiai[i]);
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
                cin.ignore(10000, '\n');
                do {cout << "Iveskite kategorija (Dviraciai, Dalys, Aksesuarai): ";
                    getline(cin, kategorija);
                    if (kategorija != "Dviraciai" && kategorija != "Dalys" && kategorija != "Aksesuarai")
                        cout << "Neteisinga kategorija! Bandykite dar karta." << endl;
                }
                while (kategorija != "Dviraciai" && kategorija != "Dalys" && kategorija != "Aksesuarai");
                cout << fixed << setprecision(2);
                int rasta = 0;
                for (int i = 0; i < n; i++)
                {
                    if (kategorijos[i] == kategorija)
                    {double suma = eilutesSuma(kainos[i], kiekiai[i]);
                        double nuolaida = skaiciuotiNuolaida(suma, kiekiai[i]);
                        cout << "\nPreke: " << pavadinimai[i] << endl;
                        cout << "Kaina: " << kainos[i] << " Eur" << endl;
                        cout << "Kiekis: " << kiekiai[i] << endl;
                        cout << "Suma: " << suma << " Eur" << endl;
                        cout << "Nuolaida: " << nuolaida << " Eur" << endl;
                        cout << "Moketi: " << suma - nuolaida << " Eur" << endl;
                        rasta = 1;
                    }
                }
                if (rasta == 0)
                    cout << "Sioje kategorijoje prekiu nera!" << endl;
                else
                    cout << "Kategorijos bendra suma: " << kategorijosSuma(kategorijos, kainos, kiekiai, n, kategorija) << " Eur" << endl;
                break;
            }
            case 4: {
                if (nuskaityta == 0)
                {cout << "Pirmiausia nuskaitykite duomenis!" << endl;
                    break;
                }
                double suma = 0, sumaPriesNuolaidas = 0, bendraNuolaida = 0;
                for (int i = 0; i < n; i++)
                {double prekesSuma = eilutesSuma(kainos[i], kiekiai[i]);
                    double nuolaida = skaiciuotiNuolaida(prekesSuma, kiekiai[i]);
                    sumaPriesNuolaidas += prekesSuma;
                    bendraNuolaida += nuolaida;
                    suma += prekesSuma - nuolaida;
                }
                cout << fixed << setprecision(2);
                cout << "Suma pries nuolaidas: " << sumaPriesNuolaidas << " Eur" << endl;
                cout << "Bendra nuolaida: " << bendraNuolaida << " Eur" << endl;
                cout << "Galutine uzsakymo suma: " << suma << " Eur" << endl;
                break;
            }
            case 5: {
                if (nuskaityta == 0)
                {cout << "Pirmiausia nuskaitykite duomenis!" << endl;
                    break;
                }
                cout << fixed << setprecision(2);
                cout << "Dviraciai: " << kategorijosSuma(kategorijos, kainos, kiekiai, n, "Dviraciai") << " Eur" << endl;
                cout << "Dalys: " << kategorijosSuma(kategorijos, kainos, kiekiai, n, "Dalys") << " Eur" << endl;
                cout << "Aksesuarai: " << kategorijosSuma(kategorijos, kainos, kiekiai, n, "Aksesuarai") << " Eur" << endl;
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
                ataskaita(cout, kategorijos, pavadinimai, kainos, kiekiai, n);
                ataskaita(out, kategorijos, pavadinimai, kainos, kiekiai, n);
                out.close();
                if (!out)
                    cout << "Nepavyko irasyti ataskaitos!" << endl;
                else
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