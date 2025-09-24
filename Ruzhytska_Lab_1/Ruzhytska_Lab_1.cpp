#include <iostream>
#include <fstream>
#include <vector>
#include <string>
using namespace std;

struct Person {
    char surname[50];   // Прізвище власника
    char carBrand[50];  // Марка автомобіля
    char carNumber[20]; // Повний номер авто
};

// Функція запису у файл INFO.DAT
void writeToFile(const string& filename, int N) {
    ofstream fout(filename, ios::binary);
    if (!fout) {
        cerr << "Error opening file for writing!" << endl;
        return;
    }

    for (int i = 0; i < N; i++) {
        Person p;
        cout << "Enter the owner's last name: ";
        cin >> ws; // очистка буфера
        cin.getline(p.surname, 50);

        cout << "Enter the car brand: ";
        cin.getline(p.carBrand, 50);

        cout << "Enter the full vehicle number (for example, V34-61XM): ";
        cin.getline(p.carNumber, 20);

        fout.write((char*)&p, sizeof(Person));
    }
    fout.close();
    cout << "Data successfully written to file " << filename << endl;
}

// Функція читання з файлу INFO.DAT і пошуку власників
void readFromFile(const string& filename) {
    ifstream fin(filename, ios::binary);
    if (!fin) {
        cerr << "Error opening file for reading!" << endl;
        return;
    }

    bool found = false;
    Person p;
    cout << "\nOwners of cars with license plates containing '72-15':" << endl;
    while (fin.read((char*)&p, sizeof(Person))) {
        string number = p.carNumber;
        if (number.find("72-15") != string::npos) {
            cout << p.surname << endl;
            found = true;
        }
    }

    if (!found) {
        cout << "There are no owners with a number containing '72-15'." << endl;
    }

    fin.close();
}

int main() {
    string filename = "INFO.DAT";
    int N;

    cout << "Enter the number of people: ";
    cin >> N;

    // Запис у файл
    writeToFile(filename, N);

    readFromFile(filename);

    return 0;
}
