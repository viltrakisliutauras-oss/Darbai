#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <windows.h>
using namespace std;
struct menuItemType {
    string menuItem;
    double menuPrice;
};
void getData(vector<menuItemType>& menuList) {
    ifstream fin("meniu.txt");
    if (!fin.is_open()) {
        cout << "Nepavyko atidaryti meniu.txt" << endl;
        return;
    }
    string eilute;
    getline(fin, eilute);
    menuItemType item;
    while (getline(fin, item.menuItem, ',') && fin >> item.menuPrice) {
        menuList.push_back(item);
        getline(fin, eilute);
    }
    fin.close();
}
void showMenu(const vector<menuItemType>& menuList) {
    cout << "========== PUSRYCIU MENIU ==========" << endl;
    cout << endl;
    cout << fixed << setprecision(2);
    for (size_t i = 0; i < menuList.size(); i++) {
        cout << left << setw(4) << i + 1
     << setw(45) << menuList[i].menuItem
     << right << setw(5) << menuList[i].menuPrice
     << " EUR" << endl;
    }
    cout << "Iveskite patiekalo numeri ir porciju skaiciu (iki 1000 vienam patiekalui)." << endl;
    cout << "Iveskite 0, jei norite baigti uzsakyma." << endl;
}
int skaicius() {
    int n;
    string eilute;
    if (cin >> n) {
        getline(cin, eilute);
        if (eilute.empty()) return n;
    } else {
        if (cin.eof()) return -1;
        cin.clear();
        getline(cin, eilute);
    }
    return -1;
}
void printCheck(const vector<menuItemType>& menuList, const vector<int>& kiekiai) {
    ofstream fout("receipt.txt");
    if (!fout.is_open()) {
        cout << "Nepavyko sukurti receipt.txt" << endl;
    }
    cout << fixed << setprecision(2);
    fout << fixed << setprecision(2);
    cout << "Sveiki atvyke i restorana Pusryciai!" << endl;
    fout << "Sveiki atvyke i restorana Pusryciai!" << endl;
    double suma = 0;
    for (size_t i = 0; i < menuList.size(); i++) {
        if (kiekiai[i] > 0) {
            double eilutesSuma = kiekiai[i] * menuList[i].menuPrice;
            suma += eilutesSuma;
            cout << kiekiai[i] << " " << menuList[i].menuItem << " - " << eilutesSuma << " EUR" << endl;
            fout << kiekiai[i] << " " << menuList[i].menuItem << " - " << eilutesSuma << " EUR" << endl;
        }
    }
    double pvm = suma * 0.21;
    cout << "Tarpine suma: " << suma << " EUR" << endl;
    cout << "Mokesciai (21%): " << pvm << " EUR" << endl;
    cout << "Galutine suma: " << suma + pvm << " EUR" << endl;
    fout << "Tarpine suma: " << suma << " EUR" << endl;
    fout << "Mokesciai (21%): " << pvm << " EUR" << endl;
    fout << "Galutine suma: " << suma + pvm << " EUR" << endl;
    fout.close();
}
int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    vector<menuItemType> menuList;
    getData(menuList);
    if (menuList.empty()) return 1;
    vector<int> kiekiai(menuList.size(), 0);
    showMenu(menuList);
    while (true) {
        cout << "Patiekalo numeris: ";
        int pasirinkimas = skaicius();
        if (!cin) return 0;
        if (pasirinkimas == 0) break;
        if (pasirinkimas < 1 || pasirinkimas > (int)menuList.size()) {
            cout << "Iveskite numeri nuo 0 iki " << menuList.size() << endl;
            continue;
        }
        int liko = 1000 - kiekiai[pasirinkimas - 1];
        if (liko == 0) {
            cout << "Pasiektas porciju limitas. Pasirinkite kita patiekala." << endl;
            continue;
        }
        int kiekis;
        do {
            cout << "Porciju skaicius: ";
            kiekis = skaicius();
            if (!cin) return 0;
            if (kiekis < 1 || kiekis > liko) {
                cout << "Iveskite porciju skaiciu nuo 1 iki " << liko << endl;
            }
        } while (kiekis < 1 || kiekis > liko);
        kiekiai[pasirinkimas - 1] += kiekis;
    }
    cout << endl;
    printCheck(menuList, kiekiai);
    return 0;
}