#include <iomanip>
#include <iostream>
#include <list>
#include <queue>
#include <stack>
#include <string>
using namespace std;

// create a structure for Patient
struct Patient {
  int id;
  string name;
  unsigned int age;
  string gender;
  string disease;
  string complaint;

  // create a parameterized constructor for Patient class
  Patient(int id, string name, unsigned int age, string gender, string disease,
          string complaint) {
    this->id = id;
    this->name = name;
    this->age = age;
    this->gender = gender;
    this->disease = disease;
    this->complaint = complaint;
  }
};

// create a PatientDataModel that manages the patient records using a queue and
// a list
class PatientDataModel {
private:
  // create a queue
  queue<Patient> q;
  // create a list
  list<Patient> l;
  // create a stack to handle Undo case
  stack < pair<string, Patient> history;

public:
  // function to add a patient record to the queue
  void addPatientRecord(const Patient &p) {
    q.push(p);
    Patient PatientX = p;
    history.push({"ADD", PatientX});
  }
  // function to treat a patient record from the queue and add it to the list
  void treatPatient() {
    if (q.empty()) {
      cout << "No patients to treat..." << endl;
      return;
    }
    Patient p = q.front();
    l.push_back(p);
    Patient PatientY = p;
    history.push({"TREAT", PatientY});
    q.pop();
  }

  void UndoPatient() {
    if (history.empty()) {
      cout << "Nothing to undo" << endl;
      return;
    }

    string action = history.top().first;
    Patient patient = history.top().second;
    if (action == "ADD") {
       
    } else if (action == "TREAT") {
      //  l.remove(patient.id);
      for (auto it: l)
      {
        l.
      }
       queue<Patient> tempQ;
      // push the undo patient into temporary queue
       tempQ.push(patient);
       while(!q.empty()){
            tempQ.push(q.front());
            q.pop();
       }  
       q = tempQ;
    }
    history.pop();
  }

  // Non-const method to ask the user
  void chooseRecordsToView() {
    cout
        << "1. View Waiting Patients\n2. View Treated Patients\n3. View Both\n";
    int choice;
    cin >> choice;
    cin.ignore();
    switch (choice) {
    case 1:
      showWaitingPatients();
      break;
    case 2:
      showTreatedPatients();
      break;
    case 3:
      showWaitingPatients();
      showTreatedPatients();
      break;
    default:
      cout << "Invalid choice!\n";
      break;
    }
  }

  void showWaitingPatients() const {
    if (q.empty()) {
      cout << "No Waiting Patient for Viewing Records!" << endl;
      return;
    }

    // create another queue to copy the elements of original queue
    queue<Patient> cq = q;
    auto countPatient = 0;
    cout << "\n \t \t \t \t \t \t \t Waiting Patients: " << endl;
    cout << "\n \t \t \t \t \t \t \t----------------------" << endl;
    while (!cq.empty()) {
      const Patient &cp = cq.front();
      cout << "Patient " << (++countPatient) << endl;
      cout << setw(3) << "ID" << setw(15) << "Name" << setw(10) << "Age"
           << setw(10) << "Gender" << setw(15) << "Disease" << setw(20)
           << "Complaint" << endl;
      cout << string(70, '=') << "\n";
      cout << setw(3) << cp.id << setw(15) << cp.name << setw(10) << cp.age
           << setw(10) << cp.gender << setw(15) << cp.disease << setw(20)
           << cp.complaint << endl;
      cq.pop();
    }
    cout << "\nTotal Waiting Patients: " << q.size() << "\n";
  }

  void showTreatedPatients() const {
    // if
    if (l.empty()) {
      cout << "No Treating Patient for Viewing Records!" << endl;
      return;
    }

    cout << "\n \t \t \t \t \t \t \t Treated Patients: " << endl;
    cout << "\n \t \t \t \t \t \t \t----------------------" << endl;
    auto countPatient = 0;
    for (auto it = l.begin(); it != l.end(); ++it) {
      const Patient &cl = *it;
      cout << "Patient " << (++countPatient) << endl;
      cout << setw(3) << "ID" << setw(15) << "Name" << setw(10) << "Age"
           << setw(10) << "Gender" << setw(15) << "Disease" << setw(20)
           << "Complaint" << endl;
      cout << string(70, '-') << "\n";
      cout << setw(3) << cl.id << setw(15) << cl.name << setw(10) << cl.age
           << setw(10) << cl.gender << setw(15) << cl.disease << setw(20)
           << cl.complaint << endl;
    }
    cout << "\nTotal Treated Patients: " << l.size() << "\n";
  }
};

// function prototypes
void instructions();
void test(PatientDataModel &);
void addPatient(PatientDataModel &);
int main() {
  cout << "\n \t \t \t \t \t \t Emergency Room Patient Management System..."
       << endl;
  cout << "\n \t \t \t \t \t \t==============================================="
       << endl;
  // PatientDataModel Object
  PatientDataModel pdm;
  test(pdm);
  return 0;
}

// function to display the instructions for the user
void instructions() {
  cout << "1.Add Patient" << endl;
  cout << "2.Treat Patient" << endl;
  cout << "3.View all records" << endl;
  cout << "4.Undo Last Action" << endl;
  cout << "5.Exit" << endl;
}

// function to add a patient record to the PatientDataModel
void addPatient(PatientDataModel &pdm) {
  int id;
  unsigned int age;
  string name, gender, disease, complaint;
  cout << "Enter Patient name :..." << endl;
  getline(cin, name);
  cout << "Enter Patient id :..." << endl;
  cin >> id;
  cin.ignore();
  cout << "Enter Patient age :..." << endl;
  cin >> age;
  cin.ignore();
  cout << "Enter Patient gender :..." << endl;
  getline(cin, gender);
  cout << "Enter Patient disease :..." << endl;
  getline(cin, disease);
  cout << "Enter any complaint about the Hospital Patient Management "
          "System:... "
       << endl;
  getline(cin, complaint);
  Patient p(id, name, age, gender, disease, complaint);
  pdm.addPatientRecord(p);
}

// function to test the PatientDataModel class and its functionalities
void test(PatientDataModel &pdm) {
  int choice;
  do {
    instructions();
    cout << "Enter your choice :..." << endl;
    cin >> choice;
    cin.ignore(); // to ignore the newline character after integer input
    switch (choice) {
    case 1:
      addPatient(pdm);
      break;
    case 2:
      pdm.treatPatient();
      break;
    case 3:
      pdm.chooseRecordsToView();
      break;
    case 5:
      cout << "Exiting from Emergency Room Patient Management System " << endl;
      break;
    default:
      cout << "Invalid Input!.Please try again" << endl;
      break;
    }
  } while (choice != 5);
}