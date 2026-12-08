#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;
struct menuItemType {
    string menuItem;
    double menuPrice;
};
void getData(vector<menuItemType>& menuList) {
    ifstream fin("menu.txt");
    if (!fin.is_open()) {
        cout << "Nepavyko atidaryti menu.txt" << endl;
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
    cout << "Pusryciu meniu" << endl;
    cout << fixed << setprecision(2);
    for (size_t i = 0; i < menuList.size(); i++) {
        cout << i + 1 << ". " << menuList[i].menuItem << " - " << menuList[i].menuPrice << " EUR" << endl;
    }
    cout << "Iveskite patiekalo numeri ir porciju skaiciu (iki 1000 vienam patiekalui)." << endl;
    cout << "Iveskite 0, jei norite baigti uzsakyma." << endl;
}