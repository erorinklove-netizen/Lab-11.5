#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <cstring>

using namespace std;

enum CarType { TRUCK, PASSENGER };

union Specs {
    double capacity;
    char color[20];
};

struct Car {
    char brand[30];
    CarType type;
    char plate[15];
    int serviceLife;
    Specs specs;
};

// --- ДОПОМІЖНІ ФУНКЦІЇ ---

// Функція для очищення рядка від зайвих символів (пробілів, \r, \n)
void cleanString(char* str) {
    int len = strlen(str);
    while (len > 0 && (str[len - 1] == ' ' || str[len - 1] == '\r' || str[len - 1] == '\n')) {
        str[len - 1] = '\0';
        len--;
    }
}

void showMenu() {
    cout << "\n================ MAIN MENU ================" << endl;
    cout << "1. Create new file (overwrite)" << endl;
    cout << "2. Display file contents (Table)" << endl;
    cout << "3. Append to file" << endl;
    cout << "4. Replace data in file" << endl;
    cout << "5. Delete record by index" << endl;
    cout << "6. Query 1: Plates by capacity (Trucks)" << endl;
    cout << "7. Query 2: Brands by type and color" << endl;
    cout << "8. Query 3: Delete cars older than 5 years" << endl;
    cout << "0. Exit" << endl;
    cout << "===========================================" << endl;
}

Car inputCar() {
    Car c;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Brand: "; cin.getline(c.brand, 30);
    cleanString(c.brand);

    cout << "Type (0 - Truck, 1 - Passenger): ";
    int t; cin >> t;
    c.type = (t == 0) ? TRUCK : PASSENGER;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "License Plate: "; cin.getline(c.plate, 15);
    cleanString(c.plate);

    cout << "Service Life (years): "; cin >> c.serviceLife;

    if (c.type == TRUCK) {
        cout << "Load Capacity (tons): "; cin >> c.specs.capacity;
    }
    else {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Color: "; cin.getline(c.specs.color, 20);
        cleanString(c.specs.color);
    }
    return c;
}

void printCar(const Car& c, int index) {
    cout << "| " << setw(3) << left << index << " | "
        << setw(15) << left << c.brand << " | "
        << setw(10) << left << (c.type == TRUCK ? "Truck" : "Passenger") << " | "
        << setw(10) << left << c.plate << " | "
        << setw(5) << left << c.serviceLife << " | ";

    if (c.type == TRUCK) {
        cout << "Cap: " << setw(7) << left << fixed << setprecision(1) << c.specs.capacity << " t  |";
    }
    else {
        cout << "Col: " << setw(10) << left << c.specs.color << " |";
    }
    cout << endl;
}

// --- ОСНОВНІ ФУНКЦІЇ ---

void createFile(const string& filename) {
    ofstream fout(filename, ios::binary | ios::out);
    int n;
    cout << "How many cars? "; cin >> n;
    for (int i = 0; i < n; i++) {
        fout.write((char*)&(inputCar()), sizeof(Car));
    }
    fout.close();
}

void displayFile(const string& filename) {
    ifstream fin(filename, ios::binary);
    if (!fin) { cout << "[!] File not found." << endl; return; }
    Car c;
    int i = 0;
    string sep = "+-----+-----------------+------------+------------+-------+-----------------+";
    cout << "\n" << sep << endl;
    cout << "| Idx | Brand           | Type       | Plate      | Life  | Extra Info      |" << endl;
    cout << sep << endl;
    while (fin.read((char*)&c, sizeof(Car))) { printCar(c, i++); }
    cout << sep << endl;
    fin.close();
}

void findBrandsByTypeAndColor(const string& filename) {
    int t;
    char searchColor[20];
    cout << "Type (0-Truck, 1-Passenger): "; cin >> t;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Color to find: "; cin.getline(searchColor, 20);
    cleanString(searchColor);

    ifstream fin(filename, ios::binary);
    Car c;
    bool found = false;
    cout << "\nResults:" << endl;
    while (fin.read((char*)&c, sizeof(Car))) {
        if (c.type == (CarType)t && c.type == PASSENGER) {
            // _stricmp порівнює рядки без урахування регістру (Windows/VS)
            if (_stricmp(c.specs.color, searchColor) == 0) {
                cout << "- Found Brand: " << c.brand << endl;
                found = true;
            }
        }
    }
    if (!found) cout << "No matches found." << endl;
    fin.close();
}

// Решта функцій (append, delete, findPlates) залишаються без змін з попереднього варіанту...
// Додайте їх сюди для повної працездатності програми.

int main() {
    string fname;
    cout << "Filename: "; cin >> fname;
    int ch;
    do {
        showMenu();
        cout << "Choice: "; cin >> ch;
        if (ch == 1) createFile(fname);
        else if (ch == 2) displayFile(fname);
        else if (ch == 7) findBrandsByTypeAndColor(fname);
        // Додай інші else if для решти пунктів
    } while (ch != 0);
    return 0;
}