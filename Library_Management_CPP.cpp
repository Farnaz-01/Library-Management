
//Name : Farnaz Faria ; Id no : 23-54326-3
//Answer to the question 6

#include <iostream>
#include <string>
using namespace std;

// book info
struct Book {
    string ISBN;
    string title;
    string author;
    string genre;
    double price;
    int stock;
};

// sales info
struct Sale {
    string ISBN;
    int quantity;
    double ttlcost;
};

// Maximum number of books
const int Maxbook = 500;
Book inventory[Maxbook];
int bookCount = 0;


void addbook() {
    if (bookCount >= Maxbook) {
        cout << "Inventory is full. \n";
        return;
    }

    cout << "----- Add New Book -----\n";
    cout << "Enter ISBN: ";
    cin >> inventory[bookCount].ISBN;

    cout << "Enter title: ";
    cin.ignore();
    getline(cin, inventory[bookCount].title); // Title can have spaces

    cout << "Enter author: ";
    getline(cin, inventory[bookCount].author);

    cout << "Enter genre: ";
    getline(cin, inventory[bookCount].genre);

    cout << "Enter price: ";
    cin >> inventory[bookCount].price;

    cout << "Enter initial stock: ";
    cin >> inventory[bookCount].stock;

    bookCount++;
    cout << "Book added successfully.\n";
}


void displaybook() {
    if (bookCount == 0) {
        cout << "No books in inventory.\n";
        return;
    }

    cout << "------ Display All Books ------\n";
    for (int i = 0; i < bookCount; ++i) {
        cout << "ISBN: " << inventory[i].ISBN
<< ", Title: " << inventory[i].title
<< ", Author: " << inventory[i].author
<< ", Genre: " << inventory[i].genre
<< ", Price: $" << inventory[i].price
<< ", Stock: " << inventory[i].stock
<< endl;
    }
}


void updateStock() {
    cout << "------- Update Stock ------\n";
    string ISBN;
    cout << "Enter ISBN to update stock: ";
    cin >> ISBN;

    for (int i = 0; i < bookCount; ++i) {
        if (inventory[i].ISBN == ISBN) {
            cout << "Enter new stock level: ";
            cin >> inventory[i].stock;
            cout << "Stock updated successfully.\n";
            return;
        }
    }

    cout << "Book with ISBN " << ISBN << " not found.\n";
}
// Maximum number of sales
const int maxsale = 500;
Sale sales[maxsale];
int saleCount = 0;


void processSale() {
    cout << "------- Process Sale --------\n";
    string ISBN;
    int quantity;
    cout << "Enter ISBN of book to sell: ";
    cin >> ISBN;

    cout << "Enter quantity sold: ";
    cin >> quantity;

    for (int i = 0; i < bookCount; ++i) {
        if (inventory[i].ISBN == ISBN) {
            if (inventory[i].stock >= quantity) {
                double ttlcost = quantity * inventory[i].price;
                inventory[i].stock -= quantity;

                // Record sale
                if (saleCount < maxsale) {
                    sales[saleCount].ISBN = ISBN;
                    sales[saleCount].quantity = quantity;
                    sales[saleCount].ttlcost = ttlcost;
                    saleCount++;
                }

                cout << "Sale processed successfully . Total cost: $" << ttlcost << endl;
                cout << "Remaining stock : " << inventory[i].stock << endl;
                return;
            } else {
                cout << "Insufficient stock. Available: " << inventory[i].stock << endl;
                return;
            }
        }
    }

    cout << "Book with ISBN " << ISBN << " not found.\n";
}


void salereport() {

    if (saleCount == 0) {
        cout << "Sales reporting functionality not implemented .\n";
        return;
    }

    cout << "------ Sales Report ------\n";
    double overallsale = 0;

    for (int i = 0; i < saleCount; ++i) {
        cout << "ISBN: " << sales[i].ISBN
<< ", Quantity: " << sales[i].quantity
<< ", Total Cost: $" << sales[i].ttlcost
<< endl;

        overallsale += sales[i].ttlcost;
    }

    cout << "Total sale : $" << overallsale << endl;
}


int main() {

    int cho;

    while (cho!=6) {
        cout << "\nBookstore Inventory Management System\n";
        cout << "1. Add New Book\n";
        cout << "2. Display All Books\n";
        cout << "3. Update Stock\n";
        cout << "4. Process Sale\n";
        cout << "5. Generate Sales Report\n";
        cout << "6. Exit\n";
        cout << "Choose an option: ";


        cin >> cho;

        switch (cho) {
            case 1:
                addbook();
                break;
            case 2:
                displaybook();
                break;
            case 3:
                updateStock();
                break;
            case 4:
                processSale();
                break;
            case 5:
                salereport();
                break;
            case 6:
                cout << "Exiting program.\n";

                break;
            default:
                cout << "Invalid choice. Please try again and enter 1 to 6 .\n";
        }
    }

    return 0;
}
