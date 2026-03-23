#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

struct Crop {
    int id;
    string name;
    string season;
    string fertilizer;
    int quantity;
};

// ========================= ADD CROP =========================
void addCrop() {
    Crop c;
    ofstream fout("crops.txt", ios::app);

    cout << "\nEnter Crop ID: ";
    cin >> c.id;
    cin.ignore();
    
    cout << "Enter Crop Name: ";
    getline(cin, c.name);

    cout << "Enter Season: ";
    getline(cin, c.season);

    cout << "Enter Fertilizer: ";
    getline(cin, c.fertilizer);

    cout << "Enter Quantity (kg): ";
    cin >> c.quantity;

    fout << c.id << "|" << c.name << "|" << c.season << "|" 
         << c.fertilizer << "|" << c.quantity << "\n";

    fout.close();
    cout << "\nCrop added successfully!\n";
}

// ========================= VIEW ALL CROPS =========================
void viewCrops() {
    ifstream fin("crops.txt");
    if (!fin) {
        cout << "\nNo crop records found!\n";
        return;
    }

    Crop c;
    string line;

    cout << "\n-------------------------------------------------------------\n";
    cout << left << setw(10) << "ID" << setw(15) << "Name" 
         << setw(15) << "Season" << setw(15) << "Fertilizer" 
         << setw(10) << "Qty(kg)" << "\n";
    cout << "-------------------------------------------------------------\n";

    while (getline(fin, line)) {
        int pos1 = line.find("|");
        int pos2 = line.find("|", pos1+1);
        int pos3 = line.find("|", pos2+1);
        int pos4 = line.find("|", pos3+1);

        c.id = stoi(line.substr(0, pos1));
        c.name = line.substr(pos1+1, pos2-pos1-1);
        c.season = line.substr(pos2+1, pos3-pos2-1);
        c.fertilizer = line.substr(pos3+1, pos4-pos3-1);
        c.quantity = stoi(line.substr(pos4+1));

        cout << left << setw(10) << c.id 
             << setw(15) << c.name 
             << setw(15) << c.season 
             << setw(15) << c.fertilizer 
             << setw(10) << c.quantity << "\n";
    }

    fin.close();
}

// ========================= SEARCH CROP =========================
void searchCrop() {
    ifstream fin("crops.txt");
    int searchID;
    bool found = false;

    cout << "\nEnter Crop ID to search: ";
    cin >> searchID;

    string line;
    Crop c;

    while (getline(fin, line)) {
        int pos1 = line.find("|");
        int pos2 = line.find("|", pos1+1);
        int pos3 = line.find("|", pos2+1);
        int pos4 = line.find("|", pos3+1);

        c.id = stoi(line.substr(0, pos1));

        if (c.id == searchID) {
            found = true;
            c.name = line.substr(pos1+1, pos2-pos1-1);
            c.season = line.substr(pos2+1, pos3-pos2-1);
            c.fertilizer = line.substr(pos3+1, pos4-pos3-1);
            c.quantity = stoi(line.substr(pos4+1));

            cout << "\nCrop Found:\n";
            cout << "ID: " << c.id << "\n";
            cout << "Name: " << c.name << "\n";
            cout << "Season: " << c.season << "\n";
            cout << "Fertilizer: " << c.fertilizer << "\n";
            cout << "Quantity: " << c.quantity << " kg\n";
            break;
        }
    }

    if (!found) cout << "\nCrop not found!\n";
    fin.close();
}

// ========================= DELETE CROP =========================
void deleteCrop() {
    ifstream fin("crops.txt");
    ofstream temp("temp.txt");

    int deleteID;
    bool deleted = false;

    cout << "\nEnter Crop ID to delete: ";
    cin >> deleteID;

    string line;
    Crop c;

    while (getline(fin, line)) {
        int pos1 = line.find("|");
        c.id = stoi(line.substr(0, pos1));

        if (c.id == deleteID) {
            deleted = true;
            continue;
        }
        temp << line << "\n";
    }

    fin.close();
    temp.close();

    remove("crops.txt");
    rename("temp.txt", "crops.txt");

    if (deleted)
        cout << "\nCrop deleted successfully!\n";
    else
        cout << "\nCrop ID not found!\n";
}

// ========================= UPDATE CROP =========================
void updateCrop() {
    ifstream fin("crops.txt");
    ofstream temp("temp.txt");

    int updateID;
    bool updated = false;

    cout << "\nEnter Crop ID to update: ";
    cin >> updateID;
    cin.ignore();

    string line;
    Crop c;

    while (getline(fin, line)) {
        int pos1 = line.find("|");
        int pos2 = line.find("|", pos1+1);
        int pos3 = line.find("|", pos2+1);
        int pos4 = line.find("|", pos3+1);

        c.id = stoi(line.substr(0, pos1));
        c.name = line.substr(pos1+1, pos2-pos1-1);
        c.season = line.substr(pos2+1, pos3-pos2-1);
        c.fertilizer = line.substr(pos3+1, pos4-pos3-1);
        c.quantity = stoi(line.substr(pos4+1));

        if (c.id == updateID) {
            updated = true;

            cout << "\nEnter New Name: ";
            getline(cin, c.name);
            cout << "Enter New Season: ";
            getline(cin, c.season);
            cout << "Enter New Fertilizer: ";
            getline(cin, c.fertilizer);
            cout << "Enter New Quantity: ";
            cin >> c.quantity;

            temp << c.id << "|" << c.name << "|" 
                 << c.season << "|" << c.fertilizer << "|" 
                 << c.quantity << "\n";
        }
        else {
            temp << line << "\n";
        }
    }

    fin.close();
    temp.close();

    remove("crops.txt");
    rename("temp.txt", "crops.txt");

    if (updated)
        cout << "\nCrop updated successfully!\n";
    else
        cout << "\nCrop ID not found!\n";
}



// ========================= MAIN MENU =========================
int main() {
    int choice;

    do {
        cout << "\n========== Crop Management System ==========\n";
        cout << "1. Add Crop\n";
        cout << "2. View Crops\n";
        cout << "3. Search Crop\n";
        cout << "4. Update Crop\n";
        cout << "5. Delete Crop\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addCrop(); break;
            case 2: viewCrops(); break;
            case 3: searchCrop(); break;
            case 4: updateCrop(); break;
            case 5: deleteCrop(); break;
            case 6: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 6);

    return 0;
}
