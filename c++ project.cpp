#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
using namespace std;

class ServiceCenter {
private:
    string name, phone, vehicleNo, model, date;
    int serviceCount;
    int services[10];
    float totalCost;

public:
    void addRecord() {
        cin.ignore();

        cout << "\nEnter Customer Name: ";
        getline(cin, name);

        cout << "Enter Phone: ";
        getline(cin, phone);

        cout << "Enter Vehicle Number: ";
        getline(cin, vehicleNo);

        cout << "Enter Model: ";
        getline(cin, model);

        cout << "Enter Service Date: ";
        getline(cin, date);

        cout << "\nHow many services (max 5): ";
        cin >> serviceCount;

        totalCost = 0;

        for(int i = 0; i < serviceCount; i++) {
            cout << "\nSelect Service " << i+1;
            cout << "\n1. Oil Change (500)";
            cout << "\n2. Washing (300)";
            cout << "\n3. Full Service (1500)";
            cout << "\nChoice: ";
            cin >> services[i];

            if(services[i] == 1) totalCost += 500;
            else if(services[i] == 2) totalCost += 300;
            else if(services[i] == 3) totalCost += 1500;
        }
    }

    void displayRecord() {
        cout << "\nName: " << name;
        cout << "\nPhone: " << phone;
        cout << "\nVehicle No: " << vehicleNo;
        cout << "\nModel: " << model;
        cout << "\nDate: " << date;

        cout << "\nServices: ";
        for(int i = 0; i < serviceCount; i++) {
            if(services[i] == 1) cout << "Oil ";
            else if(services[i] == 2) cout << "Wash ";
            else if(services[i] == 3) cout << "Full ";
        }

        cout << "\nTotal Cost: Rs." << totalCost << endl;
    }

    void generateBill() {
        float gst = totalCost * 0.18;
        float finalAmount = totalCost + gst;

        cout << "\n------ BILL ------";
        cout << "\nCustomer: " << name;
        cout << "\nVehicle: " << vehicleNo;
        cout << "\nBase Cost: Rs." << totalCost;
        cout << "\nGST (18%): Rs." << gst;
        cout << "\nTotal Amount: Rs." << finalAmount;
        cout << "\n------------------\n";
    }

    void saveToFile() {
        ofstream file("records.txt", ios::app);
        file << name << "|" << phone << "|" << vehicleNo << "|" << model << "|" << date << "|";

        for(int i = 0; i < serviceCount; i++) {
            file << services[i];
            if(i < serviceCount - 1) file << ",";
        }

        file << "|" << totalCost << endl;
        file.close();
    }

    string getVehicleNo() {
        return vehicleNo;
    }

    void loadFromLine(string line) {
        stringstream ss(line);
        string temp;

        getline(ss, name, '|');
        getline(ss, phone, '|');
        getline(ss, vehicleNo, '|');
        getline(ss, model, '|');
        getline(ss, date, '|');

        getline(ss, temp, '|');
        stringstream s2(temp);
        string val;
        serviceCount = 0;

        while(getline(s2, val, ',')) {
            services[serviceCount++] = stoi(val);
        }

        ss >> totalCost;
    }
};

// GLOBAL ARRAY (Feature 1)
ServiceCenter records[100];
int countRec = 0;

// SEARCH (Feature 2)
void searchRecord() {
    string vno;
    cout << "\nEnter Vehicle Number to Search: ";
    cin >> vno;

    for(int i = 0; i < countRec; i++) {
        if(records[i].getVehicleNo() == vno) {
            records[i].displayRecord();
            return;
        }
    }
    cout << "Record not found!\n";
}

// DELETE (Feature 4)
void deleteRecord() {
    string vno;
    cout << "\nEnter Vehicle Number to Delete: ";
    cin >> vno;

    for(int i = 0; i < countRec; i++) {
        if(records[i].getVehicleNo() == vno) {
            for(int j = i; j < countRec-1; j++) {
                records[j] = records[j+1];
            }
            countRec--;
            cout << "Record deleted!\n";
            return;
        }
    }
    cout << "Record not found!\n";
}

// VIEW FILE + HISTORY (Feature 8,13,14)
void viewFile() {
    ifstream file("records.txt");
    string line;

    cout << "\n--- All Records ---\n";
    while(getline(file, line)) {
        cout << line << endl;
    }
    file.close();
}

int main() {
    int choice;

    do {
        cout << "\n\n==== SMART SERVICE CENTER ====";
        cout << "\n1. Add Record";
        cout << "\n2. Display All (Memory)";
        cout << "\n3. Search";
        cout << "\n4. Delete";
        cout << "\n5. Generate Bill";
        cout << "\n6. Save All to File";
        cout << "\n7. View File Records";
        cout << "\n8. Exit";
        cout << "\nEnter choice: ";
        cin >> choice;

        switch(choice) {
            case 1:
                records[countRec].addRecord();
                countRec++;
                break;

            case 2:
                for(int i = 0; i < countRec; i++) {
                    records[i].displayRecord();
                }
                break;

            case 3:
                searchRecord();
                break;

            case 4:
                deleteRecord();
                break;

            case 5:
                if(countRec > 0)
                    records[countRec-1].generateBill();
                else
                    cout << "No record!\n";
                break;

            case 6:
                for(int i = 0; i < countRec; i++) {
                    records[i].saveToFile();
                }
                cout << "Saved to file!\n";
                break;

            case 7:
                viewFile();
                break;

            case 8:
                cout << "Thank you!\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while(choice != 8);

    return 0;
}
