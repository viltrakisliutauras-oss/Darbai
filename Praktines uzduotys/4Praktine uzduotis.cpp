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