/**************************
 * Author: Ivanova Ksenia *
 * Variant: 6             *
 * Name: Laba 7           *
 **************************/

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

struct Contact {
  string lastName;
  string firstName;
  string birthDate;
  string address;
  string phone;
};

const int MAX_RECORDS = 100;

// --- разбиение строки по ';' ---
vector<string> splitFields(string line) {
  vector<string> fields;
  size_t start = 0;
  while (true) {
    size_t sep = line.find(';', start);
    if (sep == string::npos) {
      fields.push_back(line.substr(start));
      return fields;
    }
    fields.push_back(line.substr(start, sep - start));
    start = sep + 1;
  }
}

// --- чтение файла ---
bool readRecords(string path, vector<Contact>& contacts) {
  ifstream input(path);
  if (!input) { cout << "ERROR input\n"; return false; }

  string line;
  int lineNumber = 0;

  while (getline(input, line)) {
    ++lineNumber;
    if (!line.empty() && line.back() == '\r') line.pop_back();

    vector<string> f = splitFields(line);
    if (f.size() != 5 ||
      f[0].empty() || f[1].empty() || f[3].empty() || f[4].empty() ||
      (int)contacts.size() >= MAX_RECORDS) {
      cout << "ERROR line " << lineNumber << "\n";
      return false;
    }

    contacts.push_back({ f[0], f[1], f[2], f[3], f[4] });
  }

  if (input.bad()) { cout << "ERROR read\n"; return false; }
  return true;
}

// --- отчёт ---
string makeReport(const vector<Contact>& contacts, string street) {
  ostringstream report;
  report << "Street: " << street << "\n";

  int found = 0;
  for (const Contact& c : contacts) {
    if (c.address.find(street) != string::npos) {
      report << c.lastName << " " << c.firstName << " "
             << c.birthDate << " " << c.address << " " << c.phone << "\n";
      ++found;
    }
  }

  report << (found ? "" : "EMPTY\n");
  report << "Found: " << found << "\n";

  if (contacts.empty()) {
    report << "Youngest: NONE\nOldest: NONE\n";
    return report.str();
  }

  int youngest = 0, oldest = 0;
  for (int i = 1; i < (int)contacts.size(); ++i) {
    if (contacts[i].birthDate > contacts[youngest].birthDate) youngest = i;
    if (contacts[i].birthDate < contacts[oldest].birthDate)   oldest = i;
  }
  report << "Youngest: " << contacts[youngest].lastName << " "
         << contacts[youngest].firstName << " " << contacts[youngest].birthDate << "\n";
  report << "Oldest: " << contacts[oldest].lastName << " "
         << contacts[oldest].firstName << " " << contacts[oldest].birthDate << "\n";

  return report.str();
}

// --- main ---
int main() {
  string street;
  vector<Contact> contacts;

  cout << "Street: ";
  getline(cin, street);

  if (!readRecords("input.txt", contacts)) return 1;

  string text = makeReport(contacts, street);

  ofstream output("output.txt");
  if (!output) { cout << "ERROR output\n"; return 1; }
  output << text;
  output.flush();
  if (!output) { cout << "ERROR write\n"; return 1; }

  cout << text;
  return 0;
}