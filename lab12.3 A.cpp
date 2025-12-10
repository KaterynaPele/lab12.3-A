#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

enum Specialty {
    KN,
    IT,
    PI,
    ME,
    NONE
};

string specialtyToStr(Specialty s) {
    switch (s) {
    case KN:  return "KN";
    case IT:  return "IT";
    case PI:  return "PI";
    case ME:  return "ME";
    default:  return "NONE";
    }
}

Specialty inputSpecialty() {
    int x;
    while (true) {
        cout << "0-KN, 1-IT, 2-PI, 3-ME: ";
        if (cin >> x && x >= 0 && x <= 3) return (Specialty)x;
        cout << "Error! Try again.\n";
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

struct Student {
    char surname[30];
    int course;
    Specialty spec;
    int phys, math, info;
};

void createFile(const string& filename);
void printFile(const string& filename);
void sortFile(const string& filename);
void buildIndex(const string& filename, const string& indexfile);
bool binarySearch(const string& filename, const string& indexfile,
    const string& surname, int course, Specialty spec);

void createFile(const string& filename) {
    ofstream f(filename, ios::binary);
    if (!f) { cout << "Cannot create file.\n"; return; }

    int n;
    cout << "Number of students: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        Student s;
        cout << "\nStudent #" << i + 1 << "\n";
        cout << "Surname: ";
        cin >> s.surname;

        cout << "Course (1-6): ";
        while (!(cin >> s.course) || s.course < 1 || s.course > 6) {
            cout << "Error! Try again: ";
            cin.clear();
            cin.ignore(1000, '\n');
        }

        cout << "Specialty: ";
        s.spec = inputSpecialty();

        cout << "Physics grade: ";
        cin >> s.phys;
        cout << "Math grade: ";
        cin >> s.math;
        cout << "Informatics grade: ";
        cin >> s.info;

        f.write((char*)&s, sizeof(Student));
    }

    cout << "File created successfully.\n";
}

void printFile(const string& filename) {
    ifstream f(filename, ios::binary);
    if (!f) { cout << "Cannot open file.\n"; return; }

    Student s;
    int index = 1;

    cout << "=======================================================================\n";
    cout << left << setw(5) << "#"
        << setw(15) << "Surname"
        << setw(8) << "Course"
        << setw(12) << "Spec"
        << setw(8) << "Phys"
        << setw(8) << "Math"
        << setw(8) << "Info" << "\n";
    cout << "=======================================================================\n";

    while (f.read((char*)&s, sizeof(Student))) {
        cout << left << setw(5) << index++
            << setw(15) << s.surname
            << setw(8) << s.course
            << setw(12) << specialtyToStr(s.spec)
            << setw(8) << s.phys
            << setw(8) << s.math
            << setw(8) << s.info << "\n";
    }
}

bool compareStudents(const Student& a, const Student& b) {
    if (a.course != b.course) return a.course < b.course;
    int cmp = strcmp(a.surname, b.surname);
    if (cmp != 0) return cmp < 0;
    return a.spec < b.spec;
}

void sortFile(const string& filename) {
    vector<Student> arr;

    {
        ifstream f(filename, ios::binary);
        Student s;
        while (f.read((char*)&s, sizeof(Student))) {
            arr.push_back(s);
        }
    }

    sort(arr.begin(), arr.end(), compareStudents);

    ofstream f(filename, ios::binary | ios::trunc);
    for (auto& s : arr) f.write((char*)&s, sizeof(Student));

    cout << "File sorted successfully.\n";
}

struct IndexRecord {
    int pos;
    Student key;
};

void buildIndex(const string& filename, const string& indexfile) {
    vector<IndexRecord> idx;

    ifstream f(filename, ios::binary);
    Student s;
    int pos = 0;
    while (f.read((char*)&s, sizeof(Student))) {
        idx.push_back({ pos, s });
        pos++;
    }

    sort(idx.begin(), idx.end(),
        [](const IndexRecord& a, const IndexRecord& b) {
            if (a.key.course != b.key.course) return a.key.course < b.key.course;
            int cmp = strcmp(a.key.surname, b.key.surname);
            if (cmp != 0) return cmp < 0;
            return a.key.spec < b.key.spec;
        });

    ofstream out(indexfile, ios::binary | ios::trunc);
    for (auto& r : idx) out.write((char*)&r, sizeof(IndexRecord));

    cout << "Index file created.\n";
}

bool binarySearch(const string& filename, const string& indexfile,
    const string& surname, int course, Specialty spec)
{
    ifstream fidx(indexfile, ios::binary);
    if (!fidx) { cout << "Index file not found.\n"; return false; }

    vector<IndexRecord> idx;
    IndexRecord r;

    while (fidx.read((char*)&r, sizeof(IndexRecord)))
        idx.push_back(r);

    int l = 0, rgt = idx.size() - 1;

    while (l <= rgt) {
        int mid = (l + rgt) / 2;
        const Student& s = idx[mid].key;

        if (s.course == course &&
            strcmp(s.surname, surname.c_str()) == 0 &&
            s.spec == spec) {
            return true;
        }

        if (s.course < course ||
            (s.course == course && strcmp(s.surname, surname.c_str()) < 0) ||
            (s.course == course && strcmp(s.surname, surname.c_str()) == 0 && s.spec < spec))
        {
            l = mid + 1;
        }
        else rgt = mid - 1;
    }
    return false;
}

int main() {
    string filename, indexfile = "index.dat";
    cout << "Enter data file name: ";
    cin >> filename;

    while (true) {
        cout << "\nMenu:\n";
        cout << "1 - Create file\n";
        cout << "2 - Print file\n";
        cout << "3 - Sort file (physical)\n";
        cout << "4 - Build index file\n";
        cout << "5 - Binary search student\n";
        cout << "0 - Exit\n";
        cout << "> ";

        int cmd;
        cin >> cmd;

        if (cmd == 0) break;

        if (cmd == 1) createFile(filename);
        else if (cmd == 2) printFile(filename);
        else if (cmd == 3) sortFile(filename);
        else if (cmd == 4) buildIndex(filename, indexfile);
        else if (cmd == 5) {
            string surname;
            int course;
            int specInt;

            cout << "Surname: ";
            cin >> surname;

            cout << "Course (1-6): ";
            cin >> course;

            cout << "Specialty (0-KN,1-IT,2-PI,3-ME): ";
            cin >> specInt;

            bool found = binarySearch(filename, indexfile, surname, course, (Specialty)specInt);
            cout << (found ? "Student found.\n" : "Student NOT found.\n");
        }
        else cout << "Unknown command.\n";
    }

    return 0;
}