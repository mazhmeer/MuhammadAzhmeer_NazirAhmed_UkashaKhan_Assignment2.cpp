#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

const int MAX = 10;
string dates[MAX];
string texts[MAX];
unsigned int stamps[MAX];
unsigned int prevstamps[MAX];
int entry = 0;

const unsigned int seed = 4132;

// Creating a stamp
unsigned int makestamp(string text, unsigned int seed) {
    unsigned int hash = seed;
    for (int i = 0; i < text.length(); i++) {
        hash = (hash * 7) + (text[i]);
        hash = hash ^ (text[i]);
        hash = hash % 1001;
    }
    return hash;
}

// Adding an entry and stamping it
void addentry() {
    string date;
    string text;
    if (entry >= MAX) {
        cout << left << setw(40) << "Diary full, cannot add more entries." << endl;
        return;
    }
    else {
        cout << left << setw(15) << "Enter date: ";
        getline(cin, date);
        dates[entry] = date;
        cout << left << setw(15) << "Enter text: ";
        getline(cin, text);
        texts[entry] = text;
    }
    if (entry == 0) {
        prevstamps[0] = 0;
    }
    else {
        prevstamps[entry] = stamps[entry - 1];
    }
    string text_to_stamp = date + text + to_string(prevstamps[entry]);
    stamps[entry] = makestamp(text_to_stamp, seed);
    entry++;
}

// Displaying the diary
void display() {
    if (entry == 0) {
        cout << left << setw(40) << "The diary is empty." << endl;
        return;
    }
    else {
        cout << endl;
        cout << left << setw(40) << "Current diary is:" << endl;
        for (int i = 0; i < entry; i++) {
            cout << left << setw(18) << "Entry:" << i + 1 << endl;
            cout << endl;
            cout << left << setw(18) << "Date:" << dates[i] << endl;
            cout << left << setw(18) << "Text:" << texts[i] << endl;
            cout << left << setw(18) << "Previous stamp:" << prevstamps[i] << endl;
            cout << left << setw(18) << "Current stamp:" << stamps[i] << endl;
            cout << endl;
        }
    }
}

// Verifying the diary
bool verify() {
    for (int i = 0; i < entry; i++) {
        unsigned int new_stamp = makestamp(dates[i] + texts[i] + to_string(prevstamps[i]), seed);
        if (new_stamp != stamps[i]) {
            cout << left << setw(40) << "The book is edited at entry number:" << i + 1 << endl;
            cout << left << setw(40) << "Reason:" << "Stamp does not match the text and previous stamp." << endl;
            return false;
        }
        if (i > 0 && prevstamps[i] != stamps[i - 1]) {
            cout << left << setw(40) << "The book is edited at entry number:" << i + 1 << endl;
            cout << left << setw(40) << "Reason:" << "Previous stamp does not match the stamp of entry " << i << "." << endl;
            return false;
        }
    }
    cout << left << setw(40) << "No change found in the diary." << endl;
    return true;
}

// Tampering
void tamper() {
    if (entry == 0) {
        cout << left << setw(40) << "Nothing to tamper with." << endl;
        return;
    }

    cout << left << setw(40) << "Which entry do you want to edit? (1 to " + to_string(entry) + ")" << endl;
    int n;
    cin >> n;
    cin.ignore(1000, '\n');
    if (n < 1 || n > entry) {
        cout << left << setw(40) << "Invalid input." << endl;
        return;
    }
    n -= 1;

    cout << left << setw(40) << "Choose tamper type:" << endl;
    cout << left << setw(4) << "1." << "Edit text only (do not re-seal)" << endl;
    cout << left << setw(4) << "2." << "Edit text and re-seal this entry" << endl;
    cout << left << setw(4) << "3." << "Overwrite prevstamps of this entry" << endl;
    cout << left << setw(40) << "Enter tamper choice:" << endl;

    int tchoice;
    cin >> tchoice;
    cin.ignore(1000, '\n');

    while (cin.fail() || tchoice < 1 || tchoice > 3) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << left << setw(40) << "Invalid tamper choice, enter again:" << endl;
        cin >> tchoice;
        cin.ignore(1000, '\n');
    }

    if (tchoice == 1) {
        cout << left << setw(40) << "Enter your new text:" << endl;
        getline(cin, texts[n]);
    }
    else if (tchoice == 2) {
        cout << left << setw(40) << "Enter your new text:" << endl;
        getline(cin, texts[n]);
        stamps[n] = makestamp(dates[n] + texts[n] + to_string(prevstamps[n]), seed);
    }
    else if (tchoice == 3) {
        cout << left << setw(40) << "Current prevstamps value:" << prevstamps[n] << endl;
        cout << left << setw(40) << "Enter new prevstamps value:" << endl;
        unsigned int newprev;
        cin >> newprev;
        cin.ignore(1000, '\n');
        prevstamps[n] = newprev;
    }
}

int main() {
    cout << "Seal for Hello: " << makestamp("Hello", seed) << endl;
    cout << "Seal for Hellp: " << makestamp("Hellp", seed) << endl;
    cout << "Seal for hello: " << makestamp("hello", seed) << endl;

    int choice = 0;
    while (choice != 5) {
        cout << left << setw(40) << "DIARY" << endl;
        cout << left << setw(4) << "1." << "Add entry" << endl;
        cout << left << setw(4) << "2." << "Display entries" << endl;
        cout << left << setw(4) << "3." << "Verify the diary" << endl;
        cout << left << setw(4) << "4." << "Tamper entry" << endl;
        cout << left << setw(4) << "5." << "Exit" << endl;
        cout << left << setw(40) << "Enter your choice:" << endl;
        cin >> choice;

        while (cin.fail() || choice < 1 || choice > 5) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << left << setw(40) << "Invalid choice, enter again:" << endl;
            cin >> choice;
        }
        cin.ignore(1000, '\n');

        if (choice == 1) {
            addentry();
        }
        if (choice == 2) {
            display();
        }
        if (choice == 3) {
            verify();
        }
        if (choice == 4) {
            tamper();
        }
        if (choice == 5) {
            cout << left << setw(40) << "Exiting." << endl;
        }
    }

    return 0;
}