#include "Patient.h"
#include "PatientBST.h"
#include <deque>
#include <iomanip>
#include <iostream>
#include <limits>
#include <list>
#include <queue>
#include <stack>
#include <string>
#include <utility>
using namespace std;

// create a PatientDataModel that manages the patient records using a queue and
// a list
class PatientDataModel {
private:
  // create a queue
  deque<Patient> dq;
  // create a list
  list<Patient> l;
  // create a stack to handle Undo case
  stack<pair<string, Patient>> history;

public:
  // Check for duplicate ID
  bool isDuplicateID(int id) {
    // Check treated list
    for (const auto &p : l)
      if (p.id == id)
        return true;

    // Check waiting deque using a simple range-based loop (No copying!)
    for (const auto &p : dq)
      if (p.id == id)
        return true;

    return false;
  }

  // function to add a patient record to the queue
  void addPatientRecord(const Patient &p, TreeNode *root) {
    // Check for duplicate ID before adding
    if (isDuplicateID(p.id)) {
      cout << "Patient with ID " << p.id << " already exists!\n";
      return;
    }

    dq.push_back(p);
    root = insert(root, p);
    Patient PatientX = p;
    history.push({"ADD", PatientX});
  }
  // function to treat a patient record from the queue and add it to the list
  void treatPatient() {
    // if the queue is empty,there is no patient to treat
    if (dq.empty()) {
      cout << "No patients to treat..." << endl;
      return;
    }

    Patient p = dq.front();
    l.push_back(p);

    Patient PatientY = p;
    history.push({"TREAT", PatientY});
    dq.pop_front();
  }

  // function that undo the last action performed (either adding a patient or
  // treating a patient)
  void undoLastAction(TreeNode *root) {
    // if the history stack is empty, there is no action to undo
    if (history.empty()) {
      cout << "Nothing to undo" << endl;
      return;
    }

    auto last = history.top();
    string action = last.first;
    Patient p = last.second;

    // if the last action was ADD, we need to remove the last added patient from
    // the queue
    if (action == "ADD") {
      // Undo ADD = remove last element from queue
      if (dq.empty()) {
        cout << "Queue is empty, can't undo ADD" << endl;
        return;
      }

      // queue<Patient> tempQ;

      // // Move all except last element
      // while (q.size() > 1) {
      //   tempQ.push(q.front());
      //   q.pop();
      // }

      // // Remove the last (recently added) patient
      // q.pop();

      // q = tempQ;
      // Alternative: Just pop the last element
      dq.pop_back();
      root = remove(root, p.id);
    }

    // if the last action was TREAT, we need to move the last treated patient
    // back to the front of the queue and remove it from the treated list
    else if (action == "TREAT") {
      // Undo TREAT = move last treated patient back to front of queue
      if (l.empty()) {
        cout << "Treated list is empty, can't undo TREAT" << endl;
        return;
      }

      // Get last treated patient
      // Patient p = l.back();
      l.pop_back();

      // // Insert at FRONT of queue
      // queue<Patient> tempQ;
      // tempQ.push(p);

      // while (!q.empty()) {
      //   tempQ.push(q.front());
      //   q.pop();
      // }

      // q = tempQ;
      // Alternative: just add to the front of deque
      dq.push_front(p);
    }

    history.pop();
    cout << "Undo successful!\n";
  }


  // function to allow the user to choose which records to view (waiting
  // patients, treated patients, or both)
  void chooseRecordsToView() {
    cout
        << "1. View Waiting Patients\n2. View Treated Patients\n3. View Both\n";
    int choice;
    cin >> choice;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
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

  // Print headers only once
  void showPatientHeader() const {
    cout << setw(3) << "ID" << setw(15) << "Name" << setw(10) << "Age"
         << setw(10) << "Gender" << setw(15) << "Disease" << setw(20)
         << "Complaint" << endl;
    cout << string(70, '=') << "\n";
  }
  void showWaitingPatients() const {
    // if the queue is empty, there are no waiting patients to show
    if (dq.empty()) {
      cout << "No Waiting Patient for Viewing Records!" << endl;
      return;
    }

    // // create aqueue to copy the elements of original deque
    // queue<Patient> temp(dq);
    auto countPatient = 0;
    cout << "\n \t \t \t \t \t \t \t Waiting Patients: " << endl;
    cout << "\n \t \t \t \t \t \t \t---------------------" << endl;
    showPatientHeader();
    for (auto &p : dq) {
      cout << "Patient " << (++countPatient) << endl;
      cout << setw(3) << p.id << setw(15) << p.name << setw(5) << p.age
           << setw(10) << p.gender << setw(15) << p.disease << setw(20)
           << p.complaint << "\n";
    }
    cout << "\nTotal Waiting Patients: " << dq.size() << "\n";
  }

  void showTreatedPatients() const {
    // if the list is empty, there are no treated patients to show
    if (l.empty()) {
      cout << "No Treated Patients for Viewing Records!" << endl;
      return;
    }

    cout << "\n \t \t \t \t \t \t \t Treated Patients: " << endl;
    cout << "\n \t \t \t \t \t \t \t----------------------" << endl;
    showPatientHeader();
    auto countPatient = 0;
    for (const auto &p : l) {
      cout << "Patient " << (++countPatient) << endl;
      cout << setw(3) << p.id << setw(15) << p.name << setw(5) << p.age
           << setw(10) << p.gender << setw(15) << p.disease << setw(20)
           << p.complaint << "\n";
    }
    cout << "\nTotal Treated Patients: " << l.size() << "\n";
  }
};

// function prototypes
void instructions();
void test(PatientDataModel &,TreeNode *);
void addPatient(PatientDataModel &);
// main function to run the program
int main() {
  cout << "\n \t \t \t \t \t \t Emergency Room Patient Management System..."
       << endl;
  cout << "\n \t \t \t \t \t \t==============================================="
       << endl;
  // PatientDataModel Object
  PatientDataModel pdm;
  TreeNode *root = nullptr;
  test(pdm, root);
  return 0;
}

// function to display the instructions for the user
void instructions() {
  cout << "1.Add Patient" << endl;
  cout << "2.Treat Patient" << endl;
  cout << "3.View all records" << endl;
  cout << "4.Undo Last Action" << endl;
  cout << "5.Search for a Patient By Id" << endl;
  cout << "6.Search for a Patient By Name" << endl;
  cout << "7.Exit" << endl;
}

// function to add a patient record to the PatientDataModel
void addPatient(PatientDataModel &pdm, TreeNode *root) {
  int id;
  unsigned int age;
  string name, gender, disease, complaint;
  cout << "Enter Patient name :..." << endl;
  getline(cin, name);
  cout << "Enter Patient id :..." << endl;
  cin >> id;
  cin.ignore(numeric_limits<streamsize>::max(), '\n');
  cout << "Enter Patient age :..." << endl;
  cin >> age;
  cin.ignore(numeric_limits<streamsize>::max(), '\n');
  cout << "Enter Patient gender :..." << endl;
  getline(cin, gender);
  cout << "Enter Patient disease :..." << endl;
  getline(cin, disease);
  cout << "Enter any complaint about the Hospital Patient Management "
          "System:... "
       << endl;
  getline(cin, complaint);
  Patient p(id, name, age, gender, disease, complaint);
  pdm.addPatientRecord(p, root);
}

// function to test the PatientDataModel class and its functionalities
void test(PatientDataModel &pdm, TreeNode *root) {
  boolalpha(cout);
  string name;
  int choice;
  int iD;
  do {
    instructions();
    cout << "Enter your choice :..." << endl;
    cin >> choice;
    cin.ignore(numeric_limits<streamsize>::max(),
               '\n'); // to ignore the newline character after integer input
    switch (choice) {
    case 1:
      addPatient(pdm, root);
      break;
    case 2:
      pdm.treatPatient();
      break;
    case 3:
      pdm.chooseRecordsToView();
      break;
    case 4:
      pdm.undoLastAction(root);
      break;
    case 5:
      cout << "Enter Patient ID to search:..." << endl;
      cin >> iD;
      cin.ignore(numeric_limits<streamsize>::max(), '\n');
      (searchByID(root, iD))
          ? cout << "Patient with ID " << iD << " found in records.\n"
          : cout << "Patient with ID " << iD << " not found in records.\n";
      break;
    case 6:
      cout << "Enter Patient Name to search:..." << endl;
      getline(cin, name);
      (searchByName(root, name))
          ? cout << "Patient with name " << name << " found in records.\n"
          : cout << "Patient with name " << name << " not found in records.\n";
      break;
    case 7:
      cout << "Exiting from Emergency Room Patient Management System " << endl;
      break;
    default:
      cout << "Invalid Input!.Please try again" << endl;
      break;
    }
  } while (choice != 5);
}