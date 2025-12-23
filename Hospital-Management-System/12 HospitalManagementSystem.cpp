#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include <algorithm>

using namespace std;

static string inputLine(const string& prompt) {
    cout << prompt;
    string input;
    getline(cin, input);
    return input;
}

class Person {
protected:
    string id;
    string name;
    int age;
    string gender;

public:
    Person() {}
    Person(string _id, string _name, int _age, string _gender) :
        id(_id), name(_name), age(_age), gender(_gender) {}

    string getId() const { return id; }
    string getName() const { return name; }
    int getAge() const { return age; }
    string getGender() const { return gender; }

    virtual void display() const {
        cout << "ID: " << id << ", Name: " << name << ", Age: " << age << ", Gender: " << gender;
    }
};

class Patient : public Person {
private:
    string contact;
    string address;
    vector<string> medicalHistory;

public:
    Patient() {}
    Patient(string _id, string _name, int _age, string _gender, string _contact, string _address) :
        Person(_id, _name, _age, _gender),
        contact(_contact), address(_address) {}

    string getContact() const { return contact; }
    string getAddress() const { return address; }
    void addMedicalHistory(const string& record) { medicalHistory.push_back(record); }
    void displayMedicalHistory() const {
        cout << "Medical History for " << name << ":" << endl;
        if (medicalHistory.empty()) {
            cout << "No medical history records found." << endl;
        } else {
            for (const auto& record : medicalHistory) {
                cout << "- " << record << endl;
            }
        }
    }

    void display() const override {
        cout << "Patient Info - ";
        Person::display();
        cout << ", Contact: " << contact << ", Address: " << address << endl;
    }

    void setContact(const string& c) { contact = c; }
    void setAddress(const string& a) { address = a; }
    void setName(const string& n) { name = n; }
    void setAge(int a) { age = a; }
    void setGender(const string& g) { gender = g; }
};

class Doctor : public Person {
private:
    string degree;
    string specialty;
    string contact;
    int appointmentFee;

public:
    Doctor() {}
    Doctor(string _id, string _name, int _age, string _gender, string _degree, string _specialty, string _contact, int _fee) :
        Person(_id, _name, _age, _gender),
        degree(_degree), specialty(_specialty), contact(_contact), appointmentFee(_fee) {}

    string getDegree() const { return degree; }
    string getSpecialty() const { return specialty; }
    string getContact() const { return contact; }
    int getAppointmentFee() const { return appointmentFee; }

    void display() const override {
        cout << "Doctor Info - ";
        Person::display();
        cout << ", Degree: " << degree << ", Specialty: " << specialty << ", Contact: " << contact << ", Fee: " << appointmentFee << " Rupees" << endl;
    }

    void setDegree(const string& d) { degree = d; }
    void setSpecialty(const string& s) { specialty = s; }
    void setContact(const string& c) { contact = c; }
    void setName(const string& n) { name = n; }
    void setAge(int a) { age = a; }
    void setGender(const string& g) { gender = g; }
};

class Appointment {
public:
    string patientId;
    string doctorId;
    string dateTime;

    Appointment(string pId, string dId, string dt) : patientId(pId), doctorId(dId), dateTime(dt) {}
};

class Hospital {
private:
    vector<Patient> patients;
    vector<Doctor> doctors;
    vector<Appointment> appointments;
    const string adminId = "admin123";
    const string patientId = "patient123";

    int patientCounter = 0;
    int doctorCounter = 0;

    bool validateLogin(const string& inputId, const string& role) {
        if (role == "admin") return inputId == adminId;
        if (role == "patient") {
            if (inputId == patientId) return true;
            for (const auto& p : patients) {
                if (p.getId() == inputId) return true;
            }
            return false;
        }
        return false;
    }

public:
    Hospital() {
        patients.emplace_back(patientId, "Ahmed Ali", 30, "Male", "0300-01034", "25 Al-Huda Street");
        doctors.emplace_back("D1", "Dr. Amina Siddiq", 45, "Female", "MD", "Cardiology", "03000-1111", 5000);
        doctors.emplace_back("D2", "Dr. Omar Farooq", 50, "Male", "MBBS", "Neurology", "0301-2234322", 7000);
        doctors.emplace_back("D3", "Dr. Fatima Zahra", 38, "Female", "MD", "Pediatrics", "0300-3333433", 4000);

        doctors.emplace_back("D4", "Dr. Sarah Khan", 40, "Female", "MD", "Dermatology", "0300-4444111", 3500);
        doctors.emplace_back("D5", "Dr. Bilal Ahmed", 47, "Male", "MBBS", "Orthopedics", "0300-5553335", 6000);
        doctors.emplace_back("D6", "Dr. Nadia Malik", 42, "Female", "MD", "Gynecology", "0312-6661236", 4500);
        doctors.emplace_back("D7", "Dr. Yusuf Latif", 53, "Male", "MBBS", "Gastroenterology", "0333-7777888", 5050);
        doctors.emplace_back("D8", "Dr. Sana Iqbal", 36, "Female", "MD", "Endocrinology", "0333-8888999", 5000);
        doctors.emplace_back("D9", "Dr. Kamran Siddiqi", 48, "Male", "MBBS", "Urology", "0311-9999345", 6500);
        doctors.emplace_back("D10", "Dr. Hina Sheikh", 41, "Female", "MD", "Psychiatry", "0345-110000", 4000);
        doctors.emplace_back("D11", "Dr. Abbas Ali", 45, "Male", "MBBS", "Ophthalmology", "0345-1454010", 3500);
        doctors.emplace_back("D12", "Dr. Ayesha Riaz", 39, "Female", "MD", "ENT", "0321-2020202", 3000);
        doctors.emplace_back("D13", "Dr. Fahad Mirza", 50, "Male", "MBBS", "Radiology", "0318-9093030", 7000);

        patientCounter = 11;
        doctorCounter = 13;

        patients.emplace_back("P2", "Sara Hassan", 28, "Female", "03001313323232", "Purana Qabristan");
        patients.back().addMedicalHistory("Asthma diagnosed in 2015");
        patients.back().addMedicalHistory("Allergic to penicillin");
        patients.emplace_back("P3", "Ali Rehman", 35, "Male", "0340505050550", "Wah cannt");
        patients.back().addMedicalHistory("Fractured arm in 2018");
        patients.emplace_back("P4", "Nida Karim", 22, "Female", "031222244444", "basti ");
        patients.back().addMedicalHistory("Diabetes type 1 since childhood");
        patients.emplace_back("P5", "Hamza Tariq", 45, "Male", "03223423535", " F8 street 8");
        patients.back().addMedicalHistory("High blood pressure");
        patients.emplace_back("P6", "Maryam Shafi", 31, "Female", "034550405405", "Mushkpuri Top");
        patients.back().addMedicalHistory("Recovered from hepatitis B");
        patients.emplace_back("P7", "Omar Naqvi", 55, "Male", "0340505050505", "Murree");
        patients.back().addMedicalHistory("Arthritis since 2010");
        patients.emplace_back("P8", "Zainab Qureshi", 29, "Female", "0303434242", "Lahore");
        patients.back().addMedicalHistory("Seasonal allergies");
        patients.emplace_back("P9", "Danish Khan", 41, "Male", "033300330303", "Sawat");
        patients.back().addMedicalHistory("Recovered from COVID-19 2020");
        patients.emplace_back("P10", "Fatima Noor", 26, "Female", "032434224", "22 number chungi");
        patients.back().addMedicalHistory("Thyroid condition");
        patients.emplace_back("P11", "Imran Zafar", 37, "Male", "03004343434", "HMC");
        patients.back().addMedicalHistory("Appendectomy in 2018");

        appointments.emplace_back("P2", "D1", "2024-09-01 09:00 AM");
        appointments.emplace_back("P3", "D5", "2024-09-02 11:00 AM");
        appointments.emplace_back("P4", "D6", "2024-09-03 02:00 PM");
        appointments.emplace_back("P5", "D2", "2024-09-04 10:00 AM");
        appointments.emplace_back("P6", "D4", "2024-09-05 01:00 PM");
        appointments.emplace_back("P7", "D7", "2024-09-06 03:00 PM");
        appointments.emplace_back("P8", "D3", "2024-09-07 09:30 AM");
        appointments.emplace_back("P9", "D8", "2024-09-08 11:30 AM");
        appointments.emplace_back("P10", "D9", "2024-09-09 01:30 PM");
        appointments.emplace_back("P11", "D10", "2024-09-10 04:00 PM");
    }

    void adminMenu();
    void patientMenu(const string& patientLoggedInId);

    void addPatient();
    void listPatients() const;
    void addDoctor();
    void listDoctors() const;
    void recommendDoctorsToPatient();

    void deletePatient();
    void deleteDoctor();
    void updatePatient();
    void updateDoctor();
    void searchPatients() const;
    void searchDoctors() const;
    void listAppointments() const;

    void scheduleAppointment(const string& patientId);
    void viewAppointmentsForPatient(const string& patientId);
    void addMedicalHistoryForPatient(const string& patientId);

    Patient* findPatientById(const string& id);
    Doctor* findDoctorById(const string& id);

    void run();
};

void Hospital::adminMenu() {
    while (true) {
        cout << endl << "--- Admin Dashboard ---" << endl;
        cout << "1. Add New Patient\n2. Show All Patients\n3. Update Patient Info\n4. Remove Patient" << endl;
        cout << "5. Add New Doctor\n6. Show All Doctors\n7. Update Doctor Info\n8. Remove Doctor" << endl;
        cout << "9. Suggest Doctors to Patient\n10. Find Patients\n11. Find Doctors\n12. View All Appointments\n0. Logout\nSelect: ";
        int choice;
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1: addPatient(); break;
            case 2: listPatients(); break;
            case 3: updatePatient(); break;
            case 4: deletePatient(); break;
            case 5: addDoctor(); break;
            case 6: listDoctors(); break;
            case 7: updateDoctor(); break;
            case 8: deleteDoctor(); break;
            case 9: recommendDoctorsToPatient(); break;
            case 10: searchPatients(); break;
            case 11: searchDoctors(); break;
            case 12: listAppointments(); break;
            case 0: cout << "Admin logged out." << endl; return;
            default: cout << "Kindly choose a valid option." << endl;
        }
    }
}

void Hospital::patientMenu(const string& patientLoggedInId) {
    Patient* currentPatient = nullptr;
    if (patientLoggedInId == patientId) {
        currentPatient = &patients[0];
    } else {
        currentPatient = findPatientById(patientLoggedInId);
    }
    if (!currentPatient) {
        cout << "The logged-in patient could not be found in the records." << endl;
        return;
    }
    while (true) {
        cout << endl << "--- Patient Panel ---" << endl;
        cout << "1. View My Profile\n2. Review Medical History\n3. Add Medical Record\n4. List Available Doctors\n5. Schedule New Appointment\n6. See My Appointments\n0. Logout\nYour choice: ";
        int choice;
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        switch (choice) {
            case 1:
                cout << endl << "Your Profile:" << endl;
                currentPatient->display();
                break;
            case 2:
                currentPatient->displayMedicalHistory();
                break;
            case 3:
                addMedicalHistoryForPatient(currentPatient->getId());
                break;
            case 4:
                listDoctors();
                break;
            case 5:
                scheduleAppointment(currentPatient->getId());
                break;
            case 6:
                viewAppointmentsForPatient(currentPatient->getId());
                break;
            case 0:
                cout << "You've logged out. Allah Hafiz." << endl;
                return;
            default:
                cout << "Please enter a valid option." << endl;
        }
    }
}

void Hospital::addPatient() {
    string id = "P" + to_string(++patientCounter);
    string name = inputLine("Enter the patient's full name: ");
    int age;
    cout << "Enter age of the patient: ";
    cin >> age;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string gender = inputLine("Specify gender (Male/Female/Other): ");
    string contact = inputLine("Contact number: ");
    string address = inputLine("Residential address: ");
    patients.emplace_back(id, name, age, gender, contact, address);
    cout << "Patient successfully registered with ID " << id << "." << endl;
}

void Hospital::listPatients() const {
    cout << endl << "=== Registered Patients ===" << endl;
    if (patients.empty()) {
        cout << "No patient records found." << endl;
        return;
    }
    for (const auto& p : patients) {
        p.display();
    }
}

void Hospital::updatePatient() {
    string id = inputLine("Enter the Patient ID you want to update: ");
    Patient* p = findPatientById(id);
    if (!p) {
        cout << "Patient record not found, please re-check the ID." << endl;
        return;
    }
    cout << "Please enter new details or leave blank to keep existing:" << endl;
    string input = inputLine("New name: ");
    if (!input.empty()) p->setName(input);
    cout << "New age (-1 to keep current): ";
    int age;
    cin >> age;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (age != -1) p->setAge(age);
    input = inputLine("New gender: ");
    if (!input.empty()) p->setGender(input);
    input = inputLine("New contact number: ");
    if (!input.empty()) p->setContact(input);
    input = inputLine("New address: ");
    if (!input.empty()) p->setAddress(input);
    cout << "Patient data updated successfully." << endl;
}

void Hospital::deletePatient() {
    string id = inputLine("Enter the Patient ID to remove: ");
    auto it = find_if(patients.begin(), patients.end(), [&](const Patient& p){ return p.getId() == id; });
    if (it == patients.end()) {
        cout << "No patient found with this ID." << endl;
        return;
    }
    patients.erase(it);
    cout << "Patient with ID " << id << " has been removed from the records." << endl;
    appointments.erase(
        remove_if(appointments.begin(), appointments.end(), [&](const Appointment& a){
            return a.patientId == id;
        }),
        appointments.end());
}

void Hospital::addDoctor() {
    string id = "D" + to_string(++doctorCounter);
    string name = inputLine("Doctor's full name: ");
    int age;
    cout << "Doctor's age: ";
    cin >> age;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string gender = inputLine("Gender: ");
    string degree = inputLine("Academic degree (e.g. MD, MBBS): ");
    string specialty = inputLine("Specialty area: ");
    string contact = inputLine("Contact phone number: ");
    int fee;
    cout << "Appointment fee in Rupees: ";
    cin >> fee;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    doctors.emplace_back(id, name, age, gender, degree, specialty, contact, fee);
    cout << "Doctor registered under ID " << id << "." << endl;
}

void Hospital::listDoctors() const {
    cout << endl << "=== Doctors on Staff ===" << endl;
    if (doctors.empty()) {
        cout << "No doctors found." << endl;
        return;
    }
    for (const auto& d : doctors) {
        d.display();
    }
}

void Hospital::updateDoctor() {
    string id = inputLine("Enter the Doctor ID to update: ");
    Doctor* d = findDoctorById(id);
    if (!d) {
        cout << "Doctor not found. Please verify the ID." << endl;
        return;
    }
    cout << "Update the details below or leave blank to keep existing:" << endl;
    string input = inputLine("New name: ");
    if (!input.empty()) d->setName(input);
    cout << "New age (-1 to keep current): ";
    int age;
    cin >> age;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (age != -1) d->setAge(age);
    input = inputLine("New gender: ");
    if (!input.empty()) d->setGender(input);
    input = inputLine("New degree: ");
    if (!input.empty()) d->setDegree(input);
    input = inputLine("New specialty: ");
    if (!input.empty()) d->setSpecialty(input);
    input = inputLine("New contact number: ");
    if (!input.empty()) d->setContact(input);
    cout << "Doctor info updated successfully." << endl;
}

void Hospital::deleteDoctor() {
    string id = inputLine("Enter Doctor ID to remove: ");
    auto it = find_if(doctors.begin(), doctors.end(), [&](const Doctor& d){ return d.getId() == id; });
    if (it == doctors.end()) {
        cout << "No doctor found with the given ID." << endl;
        return;
    }
    doctors.erase(it);
    cout << "Doctor with ID " << id << " has been removed from the system." << endl;
    appointments.erase(
        remove_if(appointments.begin(), appointments.end(), [&](const Appointment& a){
            return a.doctorId == id;
        }),
        appointments.end());
}

void Hospital::recommendDoctorsToPatient() {
    string pid = inputLine("Please enter the Patient ID to receive doctor recommendations: ");
    Patient* p = findPatientById(pid);
    if (!p) {
        cout << "Could not find patient with that ID." << endl;
        return;
    }
    string specialty = inputLine("Enter doctor's specialty required: ");
    vector<Doctor> matches;
    for (const auto& d : doctors) {
        if (d.getSpecialty() == specialty) {
            matches.push_back(d);
        }
    }
    if (matches.empty()) {
        cout << "No doctors available in the specialty '" << specialty << "'." << endl;
    }
    else {
        cout << endl << "Doctors recommended for " << p->getName() << ":" << endl;
        for (const auto& d : matches) {
            d.display();
        }
    }
}

void Hospital::searchPatients() const {
    string keyword = ::inputLine("Enter name keyword to search patients: ");
    bool found = false;
    cout << endl << "Search results:" << endl;
    for (const auto& p : patients) {
        if (p.getName().find(keyword) != string::npos) {
            p.display();
            found = true;
        }
    }
    if (!found) {
        cout << "No patients matched your search." << endl;
    }
}

void Hospital::searchDoctors() const {
    string keyword = ::inputLine("Enter name or specialty to search doctors: ");
    bool found = false;
    cout << endl << "Search results:" << endl;
    for (const auto& d : doctors) {
        if (d.getName().find(keyword) != string::npos || d.getSpecialty().find(keyword) != string::npos) {
            d.display();
            found = true;
        }
    }
    if (!found) {
        cout << "No doctors matched your search." << endl;
    }
}

void Hospital::listAppointments() const {
    if (appointments.empty()) {
        cout << "No scheduled appointments currently." << endl;
        return;
    }
    cout << endl << "=== Scheduled Appointments ===" << endl;
    for (const auto& appt : appointments) {
        string patientName = "Unknown";
        string doctorName = "Unknown";
        for (const auto& p : patients) {
            if (p.getId() == appt.patientId) {
                patientName = p.getName();
                break;
            }
        }
        for (const auto& d : doctors) {
            if (d.getId() == appt.doctorId) {
                doctorName = d.getName();
                break;
            }
        }
        cout << "Patient: " << patientName << " (ID: " << appt.patientId << "), Doctor: " << doctorName << " (ID: " << appt.doctorId << "), Appointment time: " << appt.dateTime << endl;
    }
}

void Hospital::scheduleAppointment(const string& pId) {
    cout << endl << "Scheduling a new appointment..." << endl;
    cout << "Doctors currently available:" << endl;
    listDoctors();
    string dId = inputLine("Enter the Doctor ID for your appointment: ");
    Doctor* doc = findDoctorById(dId);
    if (!doc) {
        cout << "Sorry, the Doctor ID entered was not found." << endl;
        return;
    }
    string dateTime = inputLine("Enter the date and time for the appointment (e.g. 2024-08-15 10:00 AM): ");
    appointments.emplace_back(pId, dId, dateTime);
    cout << "Your appointment with Dr. " << doc->getName() << " is set for " << dateTime << "." << endl;
}

void Hospital::viewAppointmentsForPatient(const string& pId) {
    cout << endl << "Your upcoming appointments:" << endl;
    bool found = false;
    for (const auto& appt : appointments) {
        if (appt.patientId == pId) {
            Doctor* d = findDoctorById(appt.doctorId);
            string docName = d ? d->getName() : "Unknown";
            cout << "Doctor: " << docName << ", Scheduled at: " << appt.dateTime << endl;
            found = true;
        }
    }
    if (!found) {
        cout << "You currently have no appointments." << endl;
    }
}

void Hospital::addMedicalHistoryForPatient(const string& pId) {
    Patient* p = findPatientById(pId);
    if (!p) {
        cout << "Patient record not found." << endl;
        return;
    }
    string record = inputLine("Please enter the medical history record you wish to add: ");
    if (record.empty()) {
        cout << "Record cannot be empty." << endl;
        return;
    }
    p->addMedicalHistory(record);
    cout << "Your medical record has been added successfully." << endl;
}

Patient* Hospital::findPatientById(const string& id) {
    for (auto& p : patients) {
        if (p.getId() == id) return &p;
    }
    return nullptr;
}

Doctor* Hospital::findDoctorById(const string& id) {
    for (auto& d : doctors) {
        if (d.getId() == id) return &d;
    }
    return nullptr;
}

void Hospital::run() {
    cout << "Assalamu Alaikum! Welcome to the AMG Hospital Management System" << endl;
    while (true) {
        cout << endl << "Please choose your login:\n1. Admin\n2. Patient\n0. Exit\nYour choice: ";
        int choice;
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (choice == 0) {
            cout << "Thank you for visiting. May peace be upon you!" << endl;
            break;
        }
        else if (choice == 1) {
            string inputId = inputLine("Please enter Admin ID: ");
            if (validateLogin(inputId, "admin")) {
                cout << "Alhamdulillah! Admin login successful." << endl;
                adminMenu();
            }
            else {
                cout << "Sorry, the Admin ID you entered is invalid. Please try again." << endl;
            }
        }
        else if (choice == 2) {
            string inputId = inputLine("Please enter your Patient ID: ");
            if (validateLogin(inputId, "patient")) {
                cout << "Patient login successful." << endl;
                patientMenu(inputId);
            }
            else {
                cout << "Patient ID not found, please check and try again." << endl;
            }
        }
        else {
            cout << "Oops! That is not a valid choice. Please try again." << endl;
        }
    }
}

int main() {
    Hospital hospital;
    hospital.run();
    return 0;
}

