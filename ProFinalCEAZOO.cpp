#include <iostream>
#include <fstream>
#include <string>
using namespace std;
const int MAX = 100;
void Error() {
    cin.clear();
    string dummy;
    getline(cin, dummy); 
}
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}
void pauseScreen() {
    cout << "\nPress Enter to continue...";
    cin.get();
}
// Caretaker Class 
class Caretaker {
private:
    string name, contact, shift;
public:
    Caretaker(string n = "Unassigned", string c = "Unavailable", string s = "None")
        : name(n), contact(c), shift(s) {}
    void display() const {
        cout << "Caretaker : " << name    << endl;
        cout << "Contact   : " << contact << endl;
        cout << "Shift     : " << shift   << endl;
    }
    string getName()    const { return name;    }
    string getContact() const { return contact; }
    string getShift()   const { return shift;   }
};
//Staff Class 
class Staff {
private:
    int staffID;
    string name, role, contact;
public:
    Staff() : staffID(0) {}
    Staff(int id, string n, string r, string c) : staffID(id), name(n), role(r), contact(c) {}

    void display() const {
        cout << "\n---------------------------" << endl;
        cout << "Staff ID   : " << staffID    << endl;
        cout << "Name       : " << name       << endl;
        cout << "Role       : " << role       << endl;
        cout << "Contact    : " << contact    << endl;
    }
    int getID()         const { return staffID; }
    string getName()    const { return name;    }
    string getRole()    const { return role;    }
    string getContact() const { return contact; }
};
// HealthRecord Class
class HealthRecord {
private:
    string recordID, date, diagnosis, treatment, vetName, nextCheckup;
public:
    HealthRecord(string rid = "N/A", string d = "N/A", string diag = "N/A",
                 string tr = "N/A", string vet = "N/A", string nc = "N/A")
        : recordID(rid), date(d), diagnosis(diag), treatment(tr), vetName(vet), nextCheckup(nc) {}
    void display() const {
        cout << "Record ID    : " << recordID    << endl;
        cout << "Date         : " << date        << endl;
        cout << "Diagnosis    : " << diagnosis   << endl;
        cout << "Treatment    : " << treatment   << endl;
        cout << "Vet Name     : " << vetName     << endl;
        cout << "Next Checkup : " << nextCheckup << endl;
    }
    string getRecordID()    const { return recordID;    }
    string getDate()        const { return date;        }
    string getDiagnosis()   const { return diagnosis;   }
    string getTreatment()   const { return treatment;   }
    string getVetName()     const { return vetName;     }
    string getNextCheckup() const { return nextCheckup; }
};
//  FoodSchedule Class 
class FoodSchedule {
private:
    string foodType, feedingTime, frequency;
    double quantity;
public:
    FoodSchedule(string ft = "N/A", double q = 0.0, string time = "N/A", string freq = "N/A")
        : foodType(ft), quantity(q), feedingTime(time), frequency(freq) {}
    void display() const {
        cout << "Food Type    : " << foodType << endl;
        cout << "Quantity     : " << quantity << " kg" << endl;
        cout << "Feeding Time : " << feedingTime << endl;
        cout << "Frequency    : " << frequency << endl;
    }
    string getFoodType()    const { return foodType;}
    double getQuantity()    const { return quantity;}
    string getFeedingTime() const { return feedingTime;}
    string getFrequency()   const { return frequency;}
};
//BASE CLASS: Animal
class Animal {
protected:
    string animalID, name, gender;
    int age;
    double weight;
    Caretaker staff;
    HealthRecord health;
    FoodSchedule food;
public:
    Animal() : age(0), weight(0.0) {}
    Animal(string id, string n, int a, double w, string g, Caretaker s, HealthRecord h, FoodSchedule f)
        : animalID(id), name(n), age(a), weight(w), gender(g), staff(s), health(h), food(f) {}
    virtual ~Animal() {}
    virtual void displayBase() const {
        cout << "Animal ID : " << animalID        << endl;
        cout << "Name      : " << name            << endl;
        cout << "Age       : " << age             << endl;
        cout << "Weight    : " << weight << " kg" << endl;
        cout << "Gender    : " << gender          << endl;
    }
    virtual void display() const = 0;
    string getID()     const { return animalID; }
    string getName()   const { return name;     }
    int    getAge()    const { return age;       }
    double getWeight() const { return weight;   }
    string getGender() const { return gender;   }
};
// DERIVED CLASS: Mammal 
class Mammal : public Animal {
private:
    string mammalType; 
public:
    Mammal() {}
    Mammal(string id, string n, int a, double w, string g, string type, Caretaker s, HealthRecord h, FoodSchedule f)
        : Animal(id, n, a, w, g, s, h, f), mammalType(type) {}
    void display() const override {
        cout << "\n---------------------------" << endl;
        displayBase();
        cout << "Mammal Type : " << mammalType    << endl;
        cout << "--- Assigned Staff ---"          << endl;
        staff.display();
        cout << "--- Health Record ---"           << endl;
        health.display();
        cout << "--- Food Schedule ---"           << endl;
        food.display();
    }
    string getMammalType() const { return mammalType; }
};
// DERIVED CLASS: Bird 
class Bird : public Animal {
private:
    string birdType;
public:
    Bird() {}
    Bird(string id, string n, int a, double w, string g, string type, Caretaker s, HealthRecord h, FoodSchedule f)
        : Animal(id, n, a, w, g, s, h, f), birdType(type) {}
    void display() const override {
        cout << "\n---------------------------" << endl;
        displayBase();
        cout << "Bird Type : " << birdType        << endl;
        cout << "--- Assigned Staff ---"          << endl;
        staff.display();
        cout << "--- Health Record ---"           << endl;
        health.display();
        cout << "--- Food Schedule ---"           << endl;
        food.display();
    }
    string getBirdType() const { return birdType; }
};
// DERIVED CLASS: Reptile
class Reptile : public Animal {
private:
    string scaleType;
    bool   isVenomous;
public:
    Reptile() : isVenomous(false) {}
    Reptile(string id, string n, int a, double w, string g, string st, bool iv, Caretaker s, HealthRecord h, FoodSchedule f)
        : Animal(id, n, a, w, g, s, h, f), scaleType(st), isVenomous(iv) {}

    void display() const override {
        cout << "\n---------------------------"<< endl;
        displayBase();
        cout << "Scale Type : " << scaleType << endl;
        cout << "Venomous   : " << (isVenomous ? "Yes" : "No") << endl;
        cout << "--- Assigned Staff ---" << endl;
        staff.display();
        cout << "--- Health Record ---" << endl;
        health.display();
        cout << "--- Food Schedule ---" << endl;
        food.display();
    }
    string getScaleType()  const { return scaleType;  }
    bool   getIsVenomous() const { return isVenomous; }
};
// Derived Class: SeaAnimal
class SeaAnimal : public Animal {
private:
    string waterType;   
    string feedingType; 
    bool   hasGills;
public:
    SeaAnimal() : hasGills(false) {}
    SeaAnimal(string id, string n, int a, double w, string g, string wt, bool hg, string ft, Caretaker s, HealthRecord h, FoodSchedule f)
        : Animal(id, n, a, w, g, s, h, f), waterType(wt), hasGills(hg), feedingType(ft) {}

    void display() const override {
        cout << "\n---------------------------"<< endl;
        displayBase();
        cout << "Water Type   : " << waterType << endl;
        cout << "Has Gills    : " << (hasGills ? "Yes" : "No") << endl;
        cout << "Feeding Type : " << feedingType << endl;
        cout << "--- Assigned Staff ---" << endl;
        staff.display();
        cout << "--- Health Record ---" << endl;
        health.display();
        cout << "--- Food Schedule ---" << endl;
        food.display();
    }
    string getWaterType()   const { return waterType;   }
    bool   getHasGills()    const { return hasGills;    }
    string getFeedingType() const { return feedingType; }
};

// VisitorPass Class
class VisitorPass {
private:
    int    visitorID, age;
    string visitorName, visitDate, visitTime, ticketType;
public:
    VisitorPass() : visitorID(0), age(0) {}
    VisitorPass(int id, int a, string name, string date, string time, string type)
        : visitorID(id), age(a), visitorName(name), visitDate(date), visitTime(time), ticketType(type) {}

    void display() const {
        cout << "\n---------------------------" << endl;
        cout << "Visitor ID   : " << visitorID << endl;
        cout << "Name         : " << visitorName << endl;
        cout << "Age          : " << age << endl;
        cout << "Visit Date   : " << visitDate << endl;
        cout << "Visit Time   : " << visitTime << endl;
        cout << "Ticket Type  : " << ticketType << endl;
    }
    int getID() const { return visitorID; }
    string getName() const { return visitorName; }
    int getAge() const { return age; }
    string getVisitDate() const { return visitDate; }
    string getVisitTime() const { return visitTime; }
    string getTicketType() const { return ticketType; }
};
//Global Arrays & Variables
Mammal mammals[MAX];     
int mammalCount     = 0;
Bird birds[MAX];       
int birdCount       = 0;
Reptile reptiles[MAX];    
int reptileCount = 0;
SeaAnimal seaAnimals[MAX];  
int seaAnimalCount = 0;
VisitorPass visitors[MAX];    
int visitorCount = 0;
Staff staffMembers[MAX];
int staffCount = 0;
// Save Functions
void saveMammals() {
    ofstream f("mammals.txt");
    for (int i = 0; i < mammalCount; i++)
        f << mammals[i].getID() << "," << mammals[i].getName() << "," << mammals[i].getAge() << ","
          << mammals[i].getWeight() << "," << mammals[i].getGender() << "," << mammals[i].getMammalType() << "\n";
    f.close();
    cout << "Mammals saved to mammals.txt!" << endl;
}
void saveBirds() {
    ofstream f("birds.txt");
    for (int i = 0; i < birdCount; i++)
        f << birds[i].getID() << "," << birds[i].getName() << "," << birds[i].getAge() << ","
          << birds[i].getWeight() << "," << birds[i].getGender() << "," << birds[i].getBirdType() << "\n";
    f.close();
    cout << "Birds saved to birds.txt!" << endl;
}
void saveReptiles() {
    ofstream f("reptiles.txt");
    for (int i = 0; i < reptileCount; i++)
        f << reptiles[i].getID() << "," << reptiles[i].getName() << "," << reptiles[i].getAge() << ","
          << reptiles[i].getWeight() << "," << reptiles[i].getGender() << "," << reptiles[i].getScaleType() << ","
          << reptiles[i].getIsVenomous() << "\n";
    f.close();
    cout << "Reptiles saved to reptiles.txt!" << endl;
}
void saveSeaAnimals() {
    ofstream f("sea_animals.txt");
    for (int i = 0; i < seaAnimalCount; i++)
        f << seaAnimals[i].getID() << "," << seaAnimals[i].getName() << "," << seaAnimals[i].getAge() << ","
          << seaAnimals[i].getWeight() << "," << seaAnimals[i].getGender() << "," << seaAnimals[i].getWaterType() << ","
          << seaAnimals[i].getHasGills() << "," << seaAnimals[i].getFeedingType() << "\n";
    f.close();
    cout << "Sea Animals saved to sea_animals.txt!" << endl;
}
void saveVisitors() {
    ofstream f("visitors.txt");
    for (int i = 0; i < visitorCount; i++)
        f << visitors[i].getID() << "," << visitors[i].getName() << "," << visitors[i].getAge() << ","
          << visitors[i].getVisitDate() << "," << visitors[i].getVisitTime() << "," << visitors[i].getTicketType() << "\n";
    f.close();
    cout << "Visitors saved to visitors.txt!" << endl;
}
void saveStaff() {
    ofstream f("staff.txt");
    for (int i = 0; i < staffCount; i++)
        f << staffMembers[i].getID() << "," << staffMembers[i].getName() << ","
          << staffMembers[i].getRole() << "," << staffMembers[i].getContact() << "\n";
    f.close();
    cout << "Staff saved to staff.txt!" << endl;
}
// Display Functions
void displayAllMammals() {
    clearScreen();
    cout << "\n===== All Mammals =====" << endl;
    if (mammalCount == 0) cout << "No records found." << endl;
    else for (int i = 0; i < mammalCount; i++) { cout << "\n[" << i+1 << "]"; mammals[i].display(); }
    Error(); pauseScreen();
}
void displayAllBirds() {
    clearScreen();
    cout << "\n===== All Birds =====" << endl;
    if (birdCount == 0) cout << "No records found." << endl;
    else for (int i = 0; i < birdCount; i++) { cout << "\n[" << i+1 << "]"; birds[i].display(); }
    Error(); pauseScreen();
}
void displayAllReptiles() {
    clearScreen();
    cout << "\n===== All Reptiles =====" << endl;
    if (reptileCount == 0) cout << "No records found." << endl;
    else for (int i = 0; i < reptileCount; i++) { cout << "\n[" << i+1 << "]"; reptiles[i].display(); }
    Error(); pauseScreen();
}
void displayAllSeaAnimals() {
    clearScreen();
    cout << "\n===== All Sea Animals =====" << endl;
    if (seaAnimalCount == 0) cout << "No records found." << endl;
    else for (int i = 0; i < seaAnimalCount; i++) { cout << "\n[" << i+1 << "]"; seaAnimals[i].display(); }
    Error(); pauseScreen();
}
void displayAllVisitors() {
    clearScreen();
    cout << "\n===== All Visitors =====" << endl;
    if (visitorCount == 0) cout << "No records found." << endl;
    else for (int i = 0; i < visitorCount; i++) { cout << "\n[" << i+1 << "]"; visitors[i].display(); }
    Error(); pauseScreen();
}
void displayAllStaff() {
    clearScreen();
    cout << "\n===== All Staff Members =====" << endl;
    if (staffCount == 0) cout << "No staff records found." << endl;
    else for (int i = 0; i < staffCount; i++) { cout << "\n[" << i+1 << "]"; staffMembers[i].display(); }
    Error(); pauseScreen();
}

// Show One Functions
void showOneMammal() {
    clearScreen();
    if (mammalCount == 0) { cout << "No records found." << endl; Error(); pauseScreen(); return; }
    for (int i = 0; i < mammalCount; i++) cout << i+1 << ". " << mammals[i].getName() << " [" << mammals[i].getID() << "]" << endl;
    int n; cout << "Select Number: "; cin >> n;
    if (cin.fail() || n < 1 || n > mammalCount) { cout << "Invalid Choice!" << endl; Error(); }
    else { clearScreen(); mammals[n-1].display(); Error(); }
    pauseScreen();
}
void showOneBird() {
    clearScreen();
    if (birdCount == 0) { cout << "No records found." << endl; Error(); pauseScreen(); return; }
    for (int i = 0; i < birdCount; i++) cout << i+1 << ". " << birds[i].getName() << " [" << birds[i].getID() << "]" << endl;
    int n; cout << "Select Number: "; cin >> n;
    if (cin.fail() || n < 1 || n > birdCount) { cout << "Invalid Choice!" << endl; Error(); }
    else { clearScreen(); birds[n-1].display(); Error(); }
    pauseScreen();
}
void showOneReptile() {
    clearScreen();
    if (reptileCount == 0) { cout << "No records found." << endl; Error(); pauseScreen(); return; }
    for (int i = 0; i < reptileCount; i++) cout << i+1 << ". " << reptiles[i].getName() << " [" << reptiles[i].getID() << "]" << endl;
    int n; cout << "Select Number: "; cin >> n;
    if (cin.fail() || n < 1 || n > reptileCount) { cout << "Invalid Choice!" << endl; Error(); }
    else { clearScreen(); reptiles[n-1].display(); Error(); }
    pauseScreen();
}
void showOneSeaAnimal() {
    clearScreen();
    if (seaAnimalCount == 0) { cout << "No records found." << endl; Error(); pauseScreen(); return; }
    for (int i = 0; i < seaAnimalCount; i++) cout << i+1 << ". " << seaAnimals[i].getName() << " [" << seaAnimals[i].getID() << "]" << endl;
    int n; cout << "Select Number: "; cin >> n;
    if (cin.fail() || n < 1 || n > seaAnimalCount) { cout << "Invalid Choice!" << endl; Error(); }
    else { clearScreen(); seaAnimals[n-1].display(); Error(); }
    pauseScreen();
}
void showOneVisitor() {
    clearScreen();
    if (visitorCount == 0) { cout << "No records found." << endl; Error(); pauseScreen(); return; }
    for (int i = 0; i < visitorCount; i++) cout << i+1 << ". " << visitors[i].getName() << " [ID: " << visitors[i].getID() << "]" << endl;
    int n; cout << "Select Number: "; cin >> n;
    if (cin.fail() || n < 1 || n > visitorCount) { cout << "Invalid Choice!" << endl; Error(); }
    else { clearScreen(); visitors[n-1].display(); Error(); }
    pauseScreen();
}
void showOneStaff() {
    clearScreen();
    if (staffCount == 0) { cout << "No records found." << endl; Error(); pauseScreen(); return; }
    for (int i = 0; i < staffCount; i++) cout << i+1 << ". " << staffMembers[i].getName() << " [ID: " << staffMembers[i].getID() << "]" << endl;
    int n; cout << "Select Number: "; cin >> n;
    if (cin.fail() || n < 1 || n > staffCount) { cout << "Invalid Choice!" << endl; Error(); }
    else { clearScreen(); staffMembers[n-1].display(); Error(); }
    pauseScreen();
}

// Add Functions 
void addMammal() {
    if (mammalCount >= MAX) { cout << "Space full!" << endl; Error(); pauseScreen(); return; }
    clearScreen();
    string id, name, gender, type, cn, cc, cs, rid, rd, diag, tr, vet, nc, ft, ftime, freq;
    int age; double weight, qty;

    cout << "\n--- Add New Mammal ---" << endl;
    cout << "Enter ID     : "; cin >> id;
    cout << "Enter Name   : "; cin >> name;
    cout << "Enter Age    : "; cin >> age;
    if (cin.fail()) { cout << "Error: Numbers only!" << endl; Error(); pauseScreen(); return; }
    cout << "Enter Weight : "; cin >> weight;
    if (cin.fail()) { cout << "Error: Numbers only!" << endl; Error(); pauseScreen(); return; }
    cout << "Enter Gender : "; cin >> gender;
    cout << "Enter Type   : "; cin >> type;

    Error(); 
    cout << "\n-- Caretaker Info --\nName    : "; getline(cin, cn);
    cout << "Contact : "; getline(cin, cc);
    cout << "Shift   : "; getline(cin, cs);

    cout << "\n-- Health Record --\nRecord ID: "; getline(cin, rid);
    cout << "Date     : "; getline(cin, rd);
    cout << "Diagnosis: "; getline(cin, diag);
    cout << "Treatment: "; getline(cin, tr);
    cout << "Vet Name : "; getline(cin, vet);
    cout << "Next Chk : "; getline(cin, nc);

    cout << "\n-- Food Schedule --\nFood Type: "; getline(cin, ft);
    cout << "Qty (kg) : "; cin >> qty; Error();
    cout << "Time     : "; getline(cin, ftime);
    cout << "Frequency: "; getline(cin, freq);

    mammals[mammalCount++] = Mammal(id, name, age, weight, gender, type, Caretaker(cn, cc, cs), HealthRecord(rid, rd, diag, tr, vet, nc), FoodSchedule(ft, qty, ftime, freq));
    cout << "\nMammal added successfully!" << endl;
    pauseScreen();
}
void addBird() {
    if (birdCount >= MAX) { cout << "Space full!" << endl; Error(); pauseScreen(); return; }
    clearScreen();
    string id, name, gender, type, cn, cc, cs, rid, rd, diag, tr, vet, nc, ft, ftime, freq;
    int age; double weight, qty;

    cout << "\n--- Add New Bird ---" << endl;
    cout << "Enter ID     : "; cin >> id;
    cout << "Enter Name   : "; cin >> name;
    cout << "Enter Age    : "; cin >> age;
    cout << "Enter Weight : "; cin >> weight;
    cout << "Enter Gender : "; cin >> gender; Error();
    cout << "Bird Type    : "; getline(cin, type);

    cout << "\n-- Caretaker Info --\nName    : "; getline(cin, cn);
    cout << "Contact : "; getline(cin, cc);
    cout << "Shift   : "; getline(cin, cs);
    cout << "\n-- Health Record --\nRecord ID: "; getline(cin, rid);
    cout << "Date     : "; getline(cin, rd);
    cout << "Diagnosis: "; getline(cin, diag);
    cout << "Treatment: "; getline(cin, tr);
    cout << "Vet Name : "; getline(cin, vet);
    cout << "Next Chk : "; getline(cin, nc);
    cout << "\n-- Food Schedule --\nFood Type: "; getline(cin, ft);
    cout << "Qty (kg) : "; cin >> qty; Error();
    cout << "Time     : "; getline(cin, ftime);
    cout << "Frequency: "; getline(cin, freq);
    birds[birdCount++] = Bird(id, name, age, weight, gender, type, Caretaker(cn, cc, cs), HealthRecord(rid, rd, diag, tr, vet, nc), FoodSchedule(ft, qty, ftime, freq));
    cout << "\nBird added successfully!" << endl;
    pauseScreen();
}
void addReptile() {
    if (reptileCount >= MAX) { cout << "Array full!" << endl; Error(); pauseScreen(); return; }
    clearScreen();
    string id, name, gender, st, cn, cc, cs, rid, rd, diag, tr, vet, nc, ft, ftime, freq;
    int age, ven; double weight, qty;
    cout << "\n--- Add New Reptile ---" << endl;
    cout << "Enter ID     : "; 
    cin >> id;
    cout << "Enter Name   : ";
     cin >> name;
    cout << "Enter Age    : ";
     cin >> age;
    cout << "Enter Weight : ";
     cin >> weight;
    cout << "Enter Gender : "; 
    cin >> gender; Error();
    cout << "Scale Type   : ";
     getline(cin, st);
    cout << "Venomous? (1=Yes, 0=No): "; 
    cin >> ven; 
    Error();
    cout << "\n-- Caretaker Info --\nName    : "; 
    getline(cin, cn);
    cout << "Contact : "; 
    getline(cin, cc);
    cout << "Shift   : ";
    getline(cin, cs);
    cout << "\n-- Health Record --\nRecord ID: "; 
    getline(cin, rid);
    cout << "Date     : ";
     getline(cin, rd);
    cout << "Diagnosis: "; 
    getline(cin, diag);
    cout << "Treatment: "; 
    getline(cin, tr);
    cout << "Vet Name : ";
     getline(cin, vet);
    cout << "Next Chk : ";
     getline(cin, nc);
    cout << "\n-- Food Schedule --\nFood Type: "; 
    getline(cin, ft);
    cout << "Qty (kg) : "; 
    cin >> qty; 
    Error();
    cout << "Time     : "; 
    getline(cin, ftime);
    cout << "Frequency: "; 
    getline(cin, freq);
    reptiles[reptileCount++] = Reptile(id, name, age, weight, gender, st, ven==1, Caretaker(cn, cc, cs), HealthRecord(rid, rd, diag, tr, vet, nc), FoodSchedule(ft, qty, ftime, freq));
    cout << "\nReptile added successfully!" << endl;
    pauseScreen();
}
void addSeaAnimal() {
    if (seaAnimalCount >= MAX) { cout << "Space full!" << endl; Error(); pauseScreen(); return; }
    clearScreen();
    string id, name, gender, wt, ftype, cn, cc, cs, rid, rd, diag, tr, vet, nc, ft, ftime, freq;
    int age, gills; double weight, qty;

    cout << "\n--- Add New Sea Animal ---" << endl;
    cout << "Enter ID     : "; 
    cin >> id;
    cout << "Enter Name   : "; 
    cin >> name;
    cout << "Enter Age    : "; 
    cin >> age;
    cout << "Enter Weight : ";
     cin >> weight;
    cout << "Enter Gender : ";
     cin >> gender; 
	 Error();
    cout << "Water Type   : ";
     getline(cin, wt);
    cout << "Has Gills? (1=Yes, 0=No): ";
    cin >> gills; Error();
    cout << "Feeding Type : ";
    getline(cin, ftype);
    cout << "\n-- Caretaker Info --\nName    : ";
    getline(cin, cn);
    cout << "Contact : "; 
    getline(cin, cc);
    cout << "Shift   : "; 
    getline(cin, cs);
    cout << "\n-- Health Record --\nRecord ID: ";
    getline(cin, rid);
    cout << "Date     : "; 
    getline(cin, rd);
    cout << "Diagnosis: "; 
    getline(cin, diag);
    cout << "Treatment: "; 
    getline(cin, tr);
    cout << "Vet Name : "; 
    getline(cin, vet);
    cout << "Next Chk : ";
    getline(cin, nc);
    cout << "\n-- Food Schedule --\nFood Type: "; 
    getline(cin, ft);
    cout << "Qty (kg) : "; 
    cin >> qty; Error();
    cout << "Time     : ";
    getline(cin, ftime);
    cout << "Frequency: "; 
    getline(cin, freq);
    seaAnimals[seaAnimalCount++] = SeaAnimal(id, name, age, weight, gender, wt, gills==1, ftype, Caretaker(cn, cc, cs), HealthRecord(rid, rd, diag, tr, vet, nc), FoodSchedule(ft, qty, ftime, freq));
    cout << "\nSea Animal added successfully!" << endl;
    pauseScreen();
}

void addVisitor() {
    if (visitorCount >= MAX) {
        cout << "Capacity full!" << endl;
        Error();
        pauseScreen();
        return;
    }
    clearScreen();
    int id, age;
    string name, date, time, type;
    int ticketPrice = 0;
    cout << "\n--- Add New Visitor ---" << endl;
    cout << "Enter Visitor ID   : ";
    cin >> id;
    if (cin.fail()) {
        cout << "Error: Numbers only!" << endl;
        Error();
        pauseScreen();
        return;
    }
    cin.ignore();
    cout << "Enter Name         : ";
    getline(cin, name);
    cout << "Enter Age          : ";
    cin >> age;
    if (cin.fail()) {
        cout << "Error: Numbers only!" << endl;
        Error();
        pauseScreen();
        return;
    }
    cin.ignore();
    if (age <= 12) {
        type        = "Child";
        ticketPrice = 250;
    } else if (age >= 60) {
        type        = "Senior";
        ticketPrice = 300;
    } else {
        type        = "Adult";
        ticketPrice = 500;
    }
    cout << "Ticket Type        : " << type << endl;
    cout << "Ticket Price       : Rs. " << ticketPrice << endl;
    cout << "Enter Visit Date   : ";
    getline(cin, date);
    cout << "Enter Visit Time   : ";
    getline(cin, time);
    visitors[visitorCount++] = VisitorPass(id, age, name, date, time, type);
    cout << "\nVisitor added successfully!" << endl;
    pauseScreen();
}
void addStaff() {
    if (staffCount >= MAX) { 
        cout << "Staff records full!" << endl; Error(); 
        pauseScreen(); 
        return; }
    clearScreen();
    int id; 
	string name, role, contact;
    cout << "\n--- Add New Staff Member ---" << endl;
    cout << "Enter Staff ID   : "; 
	cin >> id;
    if (cin.fail()) { 
		cout << "Error: Numbers only!" << endl; 
		Error(); 
		pauseScreen(); 
		return; }
    Error();
    cout << "Enter Full Name  : ";
    getline(cin, name);
    cout << "Enter Job Role   : ";
    getline(cin, role);
    cout << "Enter Contact No : "; 
    getline(cin, contact);
    staffMembers[staffCount++] = Staff(id, name, role, contact);
    cout << "\nStaff member added successfully!" << endl;
    pauseScreen();
}

// Delete Functions
void deleteMammal() {
    clearScreen();
    if (mammalCount == 0) { cout << "No records to delete." << endl; Error(); pauseScreen(); return; }
    string id; cout << "Enter Mammal ID to delete: "; cin >> id;
    for (int i = 0; i < mammalCount; i++) {
        if (mammals[i].getID() == id) {
            for (int j = i; j < mammalCount - 1; j++) mammals[j] = mammals[j+1];
            mammalCount--; cout << "Deleted successfully!" << endl; Error(); pauseScreen(); return;
        }
    }
    cout << "ID not found!" << endl; 
    Error(); 
    pauseScreen();
}
void deleteBird() {
    clearScreen();
    if (birdCount == 0) { cout << "No records to delete." << endl; Error(); pauseScreen(); return; }
    string id; cout << "Enter Bird ID to delete: "; cin >> id;
    for (int i = 0; i < birdCount; i++) {
        if (birds[i].getID() == id) {
            for (int j = i; j < birdCount - 1; j++) birds[j] = birds[j+1];
            birdCount--; cout << "Deleted successfully!" << endl; Error(); pauseScreen(); return;
        }
    }
    cout << "ID not found!" << endl; 
    Error(); 
    pauseScreen();
}
void deleteReptile() {
    clearScreen();
    if (reptileCount == 0) { cout << "No records to delete." << endl; Error(); pauseScreen(); return; }
    string id; cout << "Enter Reptile ID to delete: "; cin >> id;
    for (int i = 0; i < reptileCount; i++) {
        if (reptiles[i].getID() == id) {
            for (int j = i; j < reptileCount - 1; j++) reptiles[j] = reptiles[j+1];
            reptileCount--; cout << "Deleted successfully!" << endl; Error(); pauseScreen(); return;
        }
    }
    cout << "ID not found!" << endl; Error(); pauseScreen();
}
void deleteSeaAnimal() {
    clearScreen();
    if (seaAnimalCount == 0) { cout << "No records to delete." << endl; 
        Error(); 
        pauseScreen();
         return; }
    string id; 
	cout << "Enter ID to delete: "; 
	cin >> id;
    for (int i = 0; i < seaAnimalCount; i++) {
        if (seaAnimals[i].getID() == id) {
            for (int j = i; j < seaAnimalCount - 1; j++) 
				seaAnimals[j] = seaAnimals[j+1];
            seaAnimalCount--;
            cout << "Deleted successfully!" << endl; 
            Error(); 
            pauseScreen();
        	return;
        }
    }
    cout << "ID not found!" << endl; 
    Error(); 
    pauseScreen();
}
void deleteVisitor() {
    clearScreen();
    if (visitorCount == 0) {
         cout << "No records to delete." << endl; 
         Error(); 
         pauseScreen(); 
         return; }
    int id; 
	cout << "Enter Visitor ID to delete: "; 
    cin >> id; 
    Error();
    for (int i = 0; i < visitorCount; i++) {
        if (visitors[i].getID() == id) {
            for (int j = i; j < visitorCount - 1; j++) visitors[j] = visitors[j+1];
            visitorCount--; 
            cout << "Deleted successfully!" << endl;
             pauseScreen(); 
             return;
        }
    }
    cout << "ID not found!" << endl; pauseScreen();
}
void deleteStaff() {
    clearScreen();
    if (staffCount == 0) { 
		cout << "No staff records to delete." << endl; 
        Error(); 
        pauseScreen(); 
        return; }
    int id; 
	cout << "Enter Staff ID to delete: "; 
    cin >> id;
    Error();
    for (int i = 0; i < staffCount; i++) {
        if (staffMembers[i].getID() == id) {
            for (int j = i; j < staffCount - 1; j++) staffMembers[j] = staffMembers[j+1];
            staffCount--; cout << "Staff member deleted successfully!" << endl; 
            pauseScreen();
             return;
        }
    }
    cout << "ID not found!" << endl; pauseScreen();
}
//Search Functions
void searchMammal() {
    clearScreen(); string kw; cout << "Enter Mammal ID or Name to search: "; cin >> kw;
    for (int i = 0; i < mammalCount; i++) {
        if (mammals[i].getID() == kw || mammals[i].getName() == kw) { clearScreen(); mammals[i].display(); Error(); pauseScreen(); return; }
    }
    cout << "Not found!" << endl; 
    Error(); 
    pauseScreen();
}
void searchBird() {
    clearScreen(); string kw; cout << "Enter Bird ID or Name to search: "; cin >> kw;
    for (int i = 0; i < birdCount; i++) {
        if (birds[i].getID() == kw || birds[i].getName() == kw) { 
            clearScreen(); 
            birds[i].display(); 
            Error();
             pauseScreen(); 
             return;
             }
    }
    cout << "Not found!" << endl; Error(); pauseScreen();
}
void searchReptile() {
    clearScreen(); string kw; cout << "Enter Reptile ID or Name to search: "; cin >> kw;
    for (int i = 0; i < reptileCount; i++) {
        if (reptiles[i].getID() == kw || reptiles[i].getName() == kw) { 
            clearScreen();
             reptiles[i].display(); 
             Error(); 
             pauseScreen(); 
             return; 
            }
    }
    cout << "Not found!" << endl; Error(); pauseScreen();
}
void searchSeaAnimal() {
    clearScreen(); string kw; cout << "Enter ID or Name to search: "; cin >> kw;
    for (int i = 0; i < seaAnimalCount; i++) {
        if (seaAnimals[i].getID() == kw || seaAnimals[i].getName() == kw) { 
            clearScreen(); 
            seaAnimals[i].display();
             Error(); 
             pauseScreen(); 
             return; 
            }
    }
    cout << "Not found!" << endl; 
    Error();
     pauseScreen();
}
void searchVisitor() {
    clearScreen(); string kw; cout << "Enter Visitor Name to search: "; cin >> kw;
    for (int i = 0; i < visitorCount; i++) {
        if (visitors[i].getName() == kw) { 
            clearScreen();
             visitors[i].display();
              Error(); 
              pauseScreen(); 
              return; }
    }
    cout << "Not found!" << endl; Error(); pauseScreen();
}
void searchStaff() {
    clearScreen(); 
	string kw; 
	cout << "Enter Staff Name to search: "; 
	cin >> kw;
    for (int i = 0; i < staffCount; i++) {
        if (staffMembers[i].getName() == kw) 
		{ 
			clearScreen(); 
			staffMembers[i].display(); 
			Error(); 
			pauseScreen(); 
			return; }
    }
    cout << "Staff member not found!" << endl; 
	Error(); 
	pauseScreen();
}
void showCount() {
    clearScreen();
    cout << "\n===== Zoo Total Summary =====" << endl;
    cout << "Mammals       : " << mammalCount << endl;
    cout << "Birds         : " << birdCount << endl;
    cout << "Reptiles      : " << reptileCount << endl;
    cout << "Sea Animals   : " << seaAnimalCount << endl;
    cout << "Total Animals : " << mammalCount + birdCount + reptileCount + seaAnimalCount << endl;
    cout << "Staff Members : " << staffCount << endl;
    cout << "Zoo Visitors  : " << visitorCount << endl;
    Error(); 
	pauseScreen();
}
void loadDefaultData() {
    HealthRecord h1("HR01", "2026-01-10", "Healthy", "Routine Check", "Dr. Ali", "2026-06-10");
    HealthRecord h2("HR02", "2026-02-15", "Minor Infection", "Antibiotics", "Dr. Sana", "2026-03-01");
    FoodSchedule f1("Meat Diet", 6.5, "09:00 AM", "Once Daily");
    FoodSchedule f2("Seeds & Fruits", 0.5, "08:00 AM", "Twice Daily");
    FoodSchedule f3("Fish Diet", 4.0, "11:00 AM", "Once Daily");
//Mammals
    mammals[mammalCount++] = Mammal("M101", "Lion", 5, 190.0, "Male", "Carnivore", Caretaker("John", "0311-111", "Morning"), h1, f1);
    mammals[mammalCount++] = Mammal("M102", "Tiger", 4, 210.5, "Female", "Carnivore", Caretaker("John", "0311-111", "Morning"), h1, f1);
    mammals[mammalCount++] = Mammal("M103", "Elephant", 12, 3500.0, "Male", "Herbivore", Caretaker("Asif", "0322-222", "Evening"), h2, FoodSchedule("Sugarcane", 50.0, "10:00 AM", "Twice"));
    mammals[mammalCount++] = Mammal("M104", "Deer", 3, 45.2, "Female", "Herbivore", Caretaker("Asif", "0322-222", "Evening"), h1, FoodSchedule("Grass", 5.0, "07:00 AM", "Daily"));
//Birds
    birds[birdCount++] = Bird("B101", "Parrot", 2, 1.2, "Female", "Macaw", Caretaker("Zayd", "0333-333", "Morning"), h1, f2);
    birds[birdCount++] = Bird("B102", "Eagle", 6, 4.5, "Male", "Golden Eagle", Caretaker("Zayd", "0333-333", "Morning"), h2, FoodSchedule("Small Meat", 1.0, "12:00 PM", "Daily"));
    birds[birdCount++] = Bird("B103", "Peacock", 3, 5.0, "Male", "Indian Peacock", Caretaker("Zayd", "0333-333", "Morning"), h1, f2);
//Reptiles
    reptiles[reptileCount++] = Reptile("R101", "Python", 4, 85.0, "Male", "Smooth Scales", false, Caretaker("Raza", "0344-444", "Night"), h1, FoodSchedule("Rabbits", 2.0, "In Evening", "Weekly"));
    reptiles[reptileCount++] = Reptile("R102", "Cobra", 3, 6.2, "Female", "Hooded Scales", true, Caretaker("Raza", "0344-444", "Night"), h2, FoodSchedule("Mice", 0.3, "Night", "Bi-Weekly"));
    reptiles[reptileCount++] = Reptile("R103", "Alligator", 8, 230.0, "Male", "Bony Plates", false, Caretaker("Raza", "0344-444", "Night"), h1, f1);
//Sea Animals
    seaAnimals[seaAnimalCount++] = SeaAnimal("S101", "Dolphin", 7, 180.0, "Female", "Saltwater", false, "Carnivore", Caretaker("Sam", "0355-555", "Morning"), h1, f3);
    seaAnimals[seaAnimalCount++] = SeaAnimal("S102", "Shark", 9, 450.0, "Male", "Saltwater", true, "Predator", Caretaker("Sam", "0355-555", "Morning"), h1, FoodSchedule("Fish", 15.0, "03:00 PM", "Daily"));
    seaAnimals[seaAnimalCount++] = SeaAnimal("S103", "Octopus", 2, 25.0, "Female", "Ocean Floor", false, "Invertebrate", Caretaker("Sam", "0355-555", "Morning"), h2, FoodSchedule("Crabs", 1.5, "Night", "Daily"));
//Staff Members
    staffMembers[staffCount++] = Staff(5001, "Zeeshan Khan", "Zoo Manager", "0300-1234567");
    staffMembers[staffCount++] = Staff(5002, "Dr. Ali Ahmed", "Head Veterinarian", "0301-7654321");
    staffMembers[staffCount++] = Staff(5003, "John Doe", "Senior Caretaker", "0311-1111111");
    staffMembers[staffCount++] = Staff(5004, "Sam Wilson", "Aquarium Expert", "0355-5555555");
//Visitors
    visitors[visitorCount++] = VisitorPass(1001, 28, "Ahmed Raza", "2026-05-15", "10:30 AM", "Adult VIP");
    visitors[visitorCount++] = VisitorPass(1002, 12, "Zainab Fatima", "2026-05-16", "02:15 PM", "Child Pass");
    visitors[visitorCount++] = VisitorPass(1003, 35, "Muhammad Umar", "2026-05-17", "11:00 AM", "Standard");
}
// SUB-MENU
void runCategoryMenu(string title, void (*showOne)(), void (*showAll)(), void (*add)(), void (*del)(), void (*search)()) {
    int choice;
    do {
        clearScreen();
        cout << "==========================================" << endl;
        cout << "        " << title << " MANAGEMENT" << endl;
        cout << "==========================================" << endl;
        cout << "  1. Show Detailed Profile (Single)" << endl;
        cout << "  2. View List All" << endl;
        cout << "  3. Add Entry" << endl;
        cout << "  4. Delete Record" << endl;
        cout << "  5. Search Record" << endl;
        cout << "  6. Go Back to Previous Menu" << endl;
        cout << "==========================================" << endl;
        cout << "Enter Choice: ";
        cin >> choice;
        if (cin.fail()) { Error(); choice = 0; }
        switch (choice) {
            case 1: showOne(); break;
            case 2: showAll(); break;
            case 3: add(); break;
            case 4: del(); break;
            case 5: search(); break;
            case 6: Error(); break;
            default: cout << "Invalid Option! Press Enter..."; Error(); cin.get();
        }
    } while (choice != 6);
}
// ANIMAL SUB-MENU 
void manageAnimalsMenu() {
    int choice;
    do {
        clearScreen();
        cout << "==========================================" << endl;
        cout << "            MANAGE ANIMALS                " << endl;
        cout << "==========================================" << endl;
        cout << "  1. Mammals Category" << endl;
        cout << "  2. Birds Category" << endl;
        cout << "  3. Reptiles Category" << endl;
        cout << "  4. Sea Animals Category" << endl;
        cout << "  5. Back to Main Menu" << endl;
        cout << "==========================================" << endl;
        cout << "Select Type: ";
        cin >> choice;
        if (cin.fail()) 
		{ Error(); choice = 0; }
        switch (choice) {
            case 1: 
				runCategoryMenu("MAMMALS", showOneMammal, displayAllMammals, addMammal, deleteMammal, searchMammal); 
				break;
            case 2: 
				runCategoryMenu("BIRDS", showOneBird, displayAllBirds, addBird, deleteBird, searchBird); 
				break;
            case 3: 
				runCategoryMenu("REPTILES", showOneReptile, displayAllReptiles, addReptile, deleteReptile, searchReptile); 
				break;
            case 4: 
				runCategoryMenu("SEA ANIMALS", showOneSeaAnimal, displayAllSeaAnimals, addSeaAnimal, deleteSeaAnimal, searchSeaAnimal); 
				break;
            case 5: 
			Error(); 
			break;
            default: 
			cout << "Invalid choice! Press Enter..."; 
			Error(); 
			cin.get();
        }
    } while (choice != 5);
}
//Map
void ZooMap() {
    cout << endl;
    cout << "  ####################################################################################" << endl;
    cout << "  #                                                                                  #" << endl;
    cout << "  #                   ***  WELCOME TO WILDLAND CITY ZOO  ***                         #" << endl;
    cout << "  #                                                                                  #" << endl;
    cout << "  ####################################################################################" << endl;
    cout << "  #                                                                                  #" << endl;
    cout << "  #  +----------------------+   +----------------------+   +----------------------+  #" << endl;
    cout << "  #  |     WAREHOUSE        |   |  VETERINARY CLINIC   |   |    STAFF OFFICE      |  #" << endl;
    cout << "  #  |                      |   |                      |   |                      |  #" << endl;
    cout << "  #  |  Storage &           |   |  Animal Health       |   |  Administration &    |  #" << endl;
    cout << "  #  |  Feed Supply         |   |  & Treatment         |   |  Management Center   |  #" << endl;
    cout << "  #  +----------+-----------+   +-----------+----------+   +-----------+----------+  #" << endl;
    cout << "  #             |                           |                           |            #" << endl;
    cout << "  #  - - - - - -+- - - - - - - - - - - - - +- - - - - - - - - - - - - +- - - - - - - #" << endl;
    cout << "  #                            STAFF ONLY PATHWAY                                    #" << endl;
    cout << "  #  - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - #" << endl;
    cout << "  #                                                                                  #" << endl;
    cout << "  #  +--------------------------------+     +------------------------------------+   #" << endl;
    cout << "  #  |  (*)  MAMMAL SECTION           |     |  (*)  BIRD SECTION                 |   #" << endl;
    cout << "  #  |  ========================      |     |  ============================      |   #" << endl;
    cout << "  #  |  +----------+ +-----------+    |     |  +------------------------------+  |   #" << endl;
    cout << "  #  |  |  LIONS   | | ELEPHANTS |    |     |  |   ~~~~  AVIARY DOME  ~~~~    |  |   #" << endl;
    cout << "  #  |  |  [L][L]  | |  [E][E]   |    |     |  |  Eagles  Parrots  Flamingos  |  |   #" << endl;
    cout << "  #  |  +----------+ +-----------+    |     |  |  Owls    Peacocks  Penguins  |  |   #" << endl;
    cout << "  #  |  +----------+ +-----------+    |     |  +------------------------------+  |   #" << endl;
    cout << "  #  |  |  TIGERS  | |  GORILLAS |    |     |                                    |   #" << endl;
    cout << "  #  |  |  [T][T]  | |  [G][G]   |    |     |  +-----------+ +---------------+   |   #" << endl;
    cout << "  #  |  +----------+ +-----------+    |     |  |  RAPTORS  | | TROPICAL BIRDS|   |   #" << endl;
    cout << "  #  |  +------------------------+    |     |  |  [R][R]   | | [B][B][B][B]  |   |   #" << endl;
    cout << "  #  |  | ZEBRAS  [Z]  GIRAFFES  |    |     |  +-----------+ +---------------+   |   #" << endl;
    cout << "  #  |  |            [GR][GR]    |    |     |                                    |   #" << endl;
    cout << "  #  |  +------------------------+    |     |  +-----------+ +---------------+   |   #" << endl;
    cout << "  #  +----------------+--------------+      |  |  OSTRICHES| | WATER BIRDS   |   |   #" << endl;
    cout << "  #                   |                     |  |  [O][O]   | | [W][W][W]     |   |   #" << endl;
    cout << "  #                   |                     |  +-----------+ +---------------+   |   #" << endl;
    cout << "  #                   |                     +------------------+-----------------+   #" << endl;
    cout << "  #                   |                                         |                    #" << endl;
    cout << "  #  =====================================MAIN PATH================================= #" << endl;
    cout << "  #                   |                                         |                    #" << endl;
    cout << "  #  +----------------+--------------+     +-------------------+------------------+  #" << endl;
    cout << "  #  |  (*)  REPTILE SECTION          |     |  (*)  SEA ANIMAL SECTION            |  #" << endl;
    cout << "  #  |  ========================      |     |  ================================   |  #" << endl;
    cout << "  #  |  +----------+ +-----------+    |     |  +--------------------------------+ |  #" << endl;
    cout << "  #  |  |CROCODILES| |   SNAKES  |    |     |  |   ~~~  MAIN AQUARIUM  ~~~      | |  #" << endl;
    cout << "  #  |  | [C][C][C]| | [S][S][S] |    |     |  |  Sharks   Dolphins  Stingrays  | |  #" << endl;
    cout << "  #  |  +----------+ +-----------+    |     |  +--------------------------------+ |  #" << endl;
    cout << "  #  |  +----------+ +-----------+    |     |  +---------------+ +-----------+    |  #" << endl;
    cout << "  #  |  |TORTOISES | |  LIZARDS  |    |     |  |  CORAL REEF   | | DEEP OCEAN|    |  #" << endl;
    cout << "  #  |  | [T][T][T]| | [L][L][L] |    |     |  |     TANK      | |   TANK    |    |  #" << endl;
    cout << "  #  |  +----------+ +-----------+    |     |  |  [F][F][F][S] | |[O][O][C]  |    |  #" << endl;
    cout << "  #  |  +------------------------+    |     |  +---------------+ +-----------+    |  #" << endl;
    cout << "  #  |  |   KOMODO DRAGONS       |    |     |  +--------------------------------+ |  #" << endl;
    cout << "  #  |  |   [K][K][K][K]         |    |     |  |   SEAL & PENGUIN POOL          | |  #" << endl;
    cout << "  #  |  +------------------------+    |     |  |   [SE][SE]   [P][P][P]         | |  #" << endl;
    cout << "  #  +-------------------------------+      |  +--------------------------------+ |  #" << endl;
    cout << "  #                                         +-------------------------------------+  #" << endl;
    cout << "  #                                                                                  #" << endl;
    cout << "  #  =============================================================================== #" << endl;
    cout << "  #                              CENTRAL PLAZA                                       #" << endl;
    cout << "  #  =============================================================================== #" << endl;
    cout << "  #                                                                                  #" << endl;
    cout << "  #  +---------------+  +--------------+  +---------------+  +--------------------+  #" << endl;
    cout << "  #  |  CAFETERIA    |  |  GIFT SHOP   |  |  FIRST AID    |  |    RESTROOMS       |  #" << endl;
    cout << "  #  |               |  |              |  |               |  |  [MEN] | [WOMEN]   |  #" << endl;
    cout << "  #  |  Open 9-6pm   |  | Souvenirs &  |  |  Emergency    |  |                    |  #" << endl;
    cout << "  #  |  [table][tab] |  | Gifts  [G]   |  |  Services [+] |  |  [WC]  |  [WC]     |  #" << endl;
    cout << "  #  +---------------+  +--------------+  +---------------+  +--------------------+  #" << endl;
    cout << "  #                                                                                  #" << endl;
    cout << "  #  +----------------------------------------------------------------------------+  #" << endl;
    cout << "  #  |                          HELP DESK  [i]                                    |  #" << endl;
    cout << "  #  |        Lost & Found  |  Maps & Guides  |  Tours  |  Accessibility          |  #" << endl;
    cout << "  #  +-------------------------------------------+--------------------------------+  #" << endl;
    cout << "  #                                              |                                   #" << endl;
    cout << "  #  +-------------------------------------------+--------------------------------+  #" << endl;
    cout << "  #  |  [TK]  TICKET COUNTER                          TICKET COUNTER [TK]         |  #" << endl;
    cout << "  #  |        Adults: Rs.500   Children: Rs.250   Senior: Rs.300                  |  #" << endl;
    cout << "  #  |  +-------+ +-------+ +-------+ +-------+ +-------+ +-------+               |  #" << endl;
    cout << "  #  |  |  [1]  | |  [2]  | |  [3]  | |  [4]  | |  [5]  | |  [6]  |               |  #" << endl;
    cout << "  #  |  | BOOTH | | BOOTH | | BOOTH | | BOOTH | | BOOTH | | BOOTH |               |  #" << endl;
    cout << "  #  |  +-------+ +-------+ +-------+ +-------+ +-------+ +-------+               |  #" << endl;
    cout << "  #  +----------------------------------------------------------------------------+  #" << endl;
    cout << "  #                                                                                  #" << endl;
    cout << "  #  ##############################################################################  #" << endl;
    cout << "  #  #                                                                            #  #" << endl;
    cout << "  #  #   >> >> >>   (TREE)(TREE)  ENTRANCE GATE  (TREE)(TREE)   << << <<          #  #" << endl;
    cout << "  #  #                                                                            #  #" << endl;
    cout << "  #  ##############################################################################  #" << endl;
    cout << "  #                                                                                  #" << endl;
    cout << "  ####################################################################################" << endl;
    cout << "  #  MAP LEGEND                                                                      #" << endl;
    cout << "  #  ==============================================================================  #" << endl;
    cout << "  #  [L]  = Lion         [E]  = Elephant      [T]  = Tiger/Tortoise                  #" << endl;
    cout << "  #  [G]  = Gorilla      [Z]  = Zebra         [GR] = Giraffe                         #" << endl;
    cout << "  #  [R]  = Raptor       [B]  = Tropical Bird [O]  = Ostrich                         #" << endl;
    cout << "  #  [W]  = Water Bird   [C]  = Crocodile     [S]  = Snake/Shark/Stingray            #" << endl;
    cout << "  #  [K]  = Komodo       [F]  = Fish (Coral)  [SE] = Seal                            #" << endl;
    cout << "  #  [P]  = Penguin      [i]  = Info/Help     [TK] = Ticket                          #" << endl;
    cout << "  #  [+]  = First Aid    [WC] = Restroom      (*)  = Section Marker                  #" << endl;
    cout << "  #  ===  = Visitor Path  - -  = Staff Path   ###  = Zoo Boundary                    #" << endl;
    cout << "  ####################################################################################" << endl;
    cout << endl;
}
int main() {
    loadDefaultData();
    int mainChoice;
    do {
        clearScreen();
        cout << "==========================================" << endl;
        cout << "        ZOO MANAGEMENT SYSTEM             " << endl;
        cout << "==========================================" << endl;
        cout << "  1. Manage Animals (Mammals/Birds/Etc.)" << endl;
        cout << "  2. Manage Staff Members" << endl;
        cout << "  3. Manage Visitors" << endl;
        cout << "  4. Zoo Map" << endl;
        cout << "  5. Summary Total Counts" << endl;
        cout << "  6. Save All Data to Files" << endl;
        cout << "  7. Exit System" << endl;
        cout << "==========================================" << endl;
        cout << "Enter Category Choice: ";
        cin >> mainChoice;
        if (cin.fail()) { 
            Error(); 
            mainChoice = 0; }
        switch (mainChoice) {
            case 1: 
				manageAnimalsMenu(); 
				break;
            case 2: 
				runCategoryMenu("STAFF", showOneStaff, displayAllStaff, addStaff, deleteStaff, searchStaff); 
				break;
            case 3: 
				runCategoryMenu("VISITORS", showOneVisitor, displayAllVisitors, addVisitor, deleteVisitor, searchVisitor); 
				break;
			case 4:
				ZooMap();
				Error();
				pauseScreen();
				break;
            case 5:
				showCount(); 
				break;
            case 6:
                clearScreen();
                saveMammals(); 
				saveBirds(); 
				saveReptiles(); 
				saveSeaAnimals(); 
				saveVisitors(); 
				saveStaff();
                cout << "\nAll files saved completely successfully!" << endl;
                Error(); 
				pauseScreen();
                break;
            case 7:
                clearScreen();
                cout << "Exiting Program. Goodbye!" << endl;
                break;
            default:
                cout << "\nInvalid choice! Try again. Press Enter...";
                Error(); 
				cin.get();
        }
    } while (mainChoice != 6);
    return 0;
}