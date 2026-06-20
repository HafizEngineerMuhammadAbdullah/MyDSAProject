
#ifndef PATIENT_H
#define PATIENT_H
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

  // constructor to initialize the patient record
  Patient(int id, const string &name, unsigned int age, const string &gender,
          const string &disease, const string &complaint)
      : id(id), name(name), age(age), gender(gender), disease(disease),
        complaint(complaint) {}
};

#endif // PATIENT_H