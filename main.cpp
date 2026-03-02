#include <iostream>
#include <vector>
#include <string>
#include <sqlite3.h> // SQLite kutubxonasi

using namespace std;

// Stomatolog classi
class Dentist {
public:
    int id;
    string name;
    string specialty;
    string work_days;

    Dentist(int i, string n, string s, string w) : id(i), name(n), specialty(s), work_days(w) {}
    
    void display() {
        cout << "[" << id << "] Dr. " << name << " | Mutaxassisligi: " << specialty 
             << " | Ish kunlari: " << work_days << endl;
    }
};

class ClinicManager {
private:
    sqlite3* db;
    vector<Dentist> dentists;

public:
    ClinicManager() {
        if (sqlite3_open("dentistry.db", &db)) {
            cerr << "Bazani ochib bo'lmadi!" << endl;
        }
        createTable();
    }

    ~ClinicManager() {
        sqlite3_close(db);
    }

    void createTable() {
        string sql = "CREATE TABLE IF NOT EXISTS dentists(ID INTEGER PRIMARY KEY AUTOINCREMENT, NAME TEXT, SPEC TEXT, DAYS TEXT);";
        sqlite3_exec(db, sql.c_str(), 0, 0, 0);
    }

    void addDentist(string name, string spec, string days) {
        string sql = "INSERT INTO dentists (NAME, SPEC, DAYS) VALUES ('" + name + "', '" + spec + "', '" + days + "');";
        sqlite3_exec(db, sql.c_str(), 0, 0, 0);
        cout << "Yangi stomotolog qo'shildi!\n";
    }

    void removeDentist(int id) {
        string sql = "DELETE FROM dentists WHERE ID = " + to_string(id) + ";";
        sqlite3_exec(db, sql.c_str(), 0, 0, 0);
        cout << "Stomotolog o'chirildi.\n";
    }

    void loadDentists() {
        dentists.clear();
        sqlite3_stmt* stmt;
        sqlite3_prepare_v2(db, "SELECT * FROM dentists", -1, &stmt, 0);

        while (sqlite3_step(stmt) == SQLITE_ROW) {
            int id = sqlite3_column_int(stmt, 0);
            string name = (const char*)sqlite3_column_text(stmt, 1);
            string spec = (const char*)sqlite3_column_text(stmt, 2);
            string days = (const char*)sqlite3_column_text(stmt, 3);
            dentists.push_back(Dentist(id, name, spec, days));
        }
        sqlite3_finalize(stmt);
    }

    void showAll() {
        loadDentists();
        cout << "\n--- KLINIKA ISH TARTIBI ---\n";
        for (auto &d : dentists) {
            d.display();
        }
        cout << "---------------------------\n";
    }
};

int main() {
    // Alohida oyna effektini berish (Windows uchun)
    #ifdef _WIN32
        system("start cmd /c \"echo KLINIKA TIZIMI ISHGA TUSHDI && pause\"");
    #endif

    ClinicManager manager;
    int choice;
    
    while (true) {
        cout << "\n1. Stomatolog qo'shish\n2. Ro'yxatni ko'rish\n3. O'chirish\n4. Chiqish\nTanlov: ";
        cin >> choice;

        if (choice == 1) {
            string n, s, d;
            cout << "Ism: "; cin.ignore(); getline(cin, n);
            cout << "Sohasi: "; getline(cin, s);
            cout << "Ish kunlari: "; getline(cin, d);
            manager.addDentist(n, s, d);
        } else if (choice == 2) {
            manager.showAll();
        } else if (choice == 3) {
            int id;
            cout << "O'chirish uchun ID kiriting: "; cin >> id;
            manager.removeDentist(id);
        } else if (choice == 4) {
            break;
        }
    }
    return 0;
}
