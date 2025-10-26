#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;

const int maxbooks = 10;

int bookid[maxbooks] = {111,112,113,114,115,116,117,118,119,120};
string bookname[maxbooks] = {"KGF","Harry_potter","rock","robin","miller","soldger","army","school","icbt","life"};
double bookprice[maxbooks] = {100.00,150.15,145.11,78.65,75.63,99.45,56.12,250.26,96.23,14.23};

int bookcount = 10;

void showbooks() {
    cout << left << setw(10) << "Book_ID" << setw(20) << "Book_Name" << setw(10) << "Price" << endl;
    cout << "---------------------------------------------" << endl;
    for (int x = 0; x < bookcount; x++) {
        cout << left << setw(10) << bookid[x] << setw(20) << bookname[x]
             << fixed << setprecision(2) << setw(10) << bookprice[x] << endl;
    }
}

void save() {
    ofstream book("book1.txt");
    if (!book) {
        cout << "Unable to open the file for saving!" << endl;
        return;
    }

    for (int x = 0; x < bookcount; x++) {
        book << bookid[x] << "," << bookname[x] << "," << bookprice[x] << endl;
    }

    book.close();
    cout << "Books saved successfully!" << endl;
}

void loadbooks() {
    ifstream book("book1.txt");
    if (!book) {
        cout << "File not found or empty list!" << endl;
        return;
    }

    bookcount = 0;
    while (book >> bookid[bookcount]) {
        book.ignore(); 
        getline(book, bookname[bookcount], ',');
        book >> bookprice[bookcount];
        bookcount++;
        if (bookcount >= maxbooks) break;
    }

    book.close();
    cout << "Books loaded successfully!" << endl;
}

void processorder(int code, int quantity, double &finaltotal) {
    bool found = false;
    for (int i = 0; i < bookcount; i++) {
        if (code == bookid[i]) {
            found = true;
            double subtotal = bookprice[i] * quantity;
            cout << "\nBook ID: " << bookid[i]
                 << " | Name: " << bookname[i]
                 << " | Price: $" << bookprice[i] << endl;
            cout << "Quantity: " << quantity << " | Subtotal: $" << subtotal << endl;
            finaltotal += subtotal;
            break;
        }
    }

    if (!found)
        cout << "Book with ID " << code << " not found!" << endl;
}

void addbook() {
    if (bookcount >= maxbooks) {
        cout << "Book list is full! Cannot add more." << endl;
        return;
    }

    cout << "Enter new book ID: ";
    cin >> bookid[bookcount];
    cout << "Enter new book name: ";
    cin >> bookname[bookcount];
    cout << "Enter new book price: ";
    cin >> bookprice[bookcount];

    bookcount++;
    cout << "Book added successfully!" << endl;
}

int main() {
    int switchnum, code, quantity;
    double finaltotal = 0.0;
    char choice1, c2;

    cout << left << setw(15) << "||" << "***** BOOK HUB *****" << right << setw(15) << "||" << endl;

    do {
        cout << "\nChoose a service:\n";
        cout << "1 - View book list\n";
        cout << "2 - Order books\n";
        cout << "3 - Add new book\n";
        cout << "4 - Save books to file\n";
        cout << "5 - Load books from file\n";
        cout << "6 - Exit\n";
        cout << "Enter your choice: ";
        cin >> switchnum;

        switch (switchnum) {
            case 1:
                showbooks();
                break;

            case 2:
                do {
                    cout << "Do you want to view the menu before ordering (y/n)? ";
                    cin >> c2;
                    if (c2 == 'y' || c2 == 'Y') showbooks();

                    cout << "Enter book ID to order: ";
                    cin >> code;
                    cout << "Enter quantity: ";
                    cin >> quantity;

                    processorder(code, quantity, finaltotal);

                    cout << "Do you want to order another book (y/n)? ";
                    cin >> choice1;

                } while (choice1 == 'y' || choice1 == 'Y');

                cout << "\nYour total amount: $" << fixed << setprecision(2) << finaltotal << endl;
                break;

            case 3:
                addbook();
                break;

            case 4:
                save();
                break;

            case 5:
                loadbooks();
                break;

            case 6:
                cout << "Exiting the program..." << endl;
                break;

            default:
                cout << "Invalid input! Try again." << endl;
        }
    } while (switchnum != 6);

    return 0;
}

