// Including library to use cin and  cout
#include <iostream>
// Including library so that we can use strings
#include <string>
// Using standard library. THis will avoid writing std:: every time
using namespace std;

// Class to describe an item for the vending machine
class Item {
public:
    // Name of the item
    string name;
    // Price of the item
    double price;
    // How many of this item are in stock
    int stock;
    // Function for showing details of the item
    void showDetails(int code) {
        // Showing number and name of the item
        cout << code << ". " << name;
        // Showing the price
        cout << " - £" << price;
        // Showing the left stock
        cout << " (" << stock << " left)" << endl;
    }
};

// Function to get a valid integer between min and max
int safeIntInput(int min, int max) {
    // Storing user input
    int value;
    // Getting user`s input
    cin >> value;
    // Repeating if user`s input is invalid or out of range
    while (cin.fail() || value < min || value > max) {
        // Clearing the error
        cin.clear();
        // Removing wrong input
        cin.ignore(1000, '\n');
        // Asking again user for an input 
        cout << "Invalid input. Please enter a number between " 
             << min << " and " << max << ": ";
        // Getting input again
        cin >> value;
    }
    
    return value;
}

// Function to get a positive amount of money
double safeMoneyInput() {
    // Storing the money
    double amount;
    // Getting input from the user
    cin >> amount;
    // Repeating if input is invalid 
    while (cin.fail() || amount <= 0) {
        // Clearing error
        cin.clear();
        // Removing wrong input
        cin.ignore(1000, '\n');
        // Asking user again for input
        cout << "Invalid input. Please enter a positive number: £";
        // Get input again from the user
        cin >> amount;
    }
    // Returning the correct amount
    return amount;
}

// Function to get 'y' or 'n' from the  user
char safeYesNoInput() {
    // Storing response
    char response;
    // Getting input from user
    cin >> response;
    // Repeat if input is invalid
    while (cin.fail() || (response != 'y' && response != 'Y' && response != 'n' && response != 'N')) {
        // Clearing error
        cin.clear();
        // Removing wrong input
        cin.ignore(1000, '\n');
        // Asking user again for input
        cout << "Invalid input. Please enter 'y' or 'n': ";
        // Get input again
        cin >> response;
    }
    // Return correct response
    return response;
}

// Function to handle selection of drinks or snacks
void selectItem(Item items[], int size, double &money) {
    // Show all items in the category
    for (int i = 0; i < size; i++) items[i].showDetails(i + 1);
    // Asking user to choose an item
    cout << "Choose an item (1-" << size << "): ";
    // Getting user's choice
    int choice = safeIntInput(1, size);
    // Getting selected item
    Item &selected = items[choice - 1];
    // Checking if item is out of stock
    if (selected.stock <= 0) cout << "Sorry, " << selected.name << " is out of stock." << endl;
    // Checking if user has enough money
    else if (money < selected.price) {
        // Telling user how much they need
        cout << "Insufficient credit. " << selected.name 
             << " costs £" << selected.price 
             << " but you only have £" << money << endl;
        // Asking the user if he wants to add more money
        cout << "Would you like to insert more money? (y/n): ";
        // Getting response
        char addMore = safeYesNoInput();
        // If yes, add money
        if (addMore == 'y' || addMore == 'Y') {
            cout << "Insert extra money: £";
            money += safeMoneyInput();
            cout << "New balance: £" << money << endl;
        }
    }
    // Dispense the item
    else {
        // Reducing stock after buying
        selected.stock--;
        // Reducing money after buying
        money -= selected.price;
        // Showing  message for dispersed product 
        cout << endl << "Dispensing " << selected.name << "..." << endl;
        // Showing remaining balance
        cout << "Balance remaining: £" << money << endl;
        // Showing tips for drinks
        if (selected.name == "Coffee") cout << "Tip: Coffee goes well with a Croissant!" << endl;
        if (selected.name == "Hot Chocolate") cout << "Tip: Hot Chocolate goes well with a Bounty!" << endl;
        if (selected.name == "Coca-Cola") cout << "Tip: Coca-Cola goes well with a Snickers!" << endl;
    }
}

int main() {
    // Creating the list of drinks
    Item drinks[3] = {{"Coca-Cola", 1.50, 3},{"Hot Chocolate", 2.00, 2},{"Coffee", 2.50, 2}};
    // Creating the list of snacks
    Item snacks[4] = {{"KitKat", 1.20, 6},{"Snickers", 1.30, 4},{"Bounty", 1.40, 5},{"Croissant", 1.80, 3}};
    // Storing user money
    double money;
    // Checking if user wants to make another purchase
    char again = 'y';
    // Welcome message
    cout << "Welcome to Alin`s Vending Machine!" << endl;
    // User is being asked to insert money
    cout << "Insert money: £";
    // Getting money input
    money = safeMoneyInput();
    // Main loop for buying items
    while (again == 'y' || again == 'Y') {
        // Showing main menu
        cout << endl << "-->>> MAIN MENU <<<--" << endl;
        cout << "1. Drinks" << endl;
        cout << "2. Snacks" << endl;
        // Asking user to select one of the categories
        cout << "Please select a category (1-2): ";
        int category = safeIntInput(1, 2);
        // Handling selection of drinks
        if (category == 1) {
            cout << endl << "[Drinks]" << endl;
            selectItem(drinks, 3, money);
        }
        // Handling selection of snacks
        else {
            cout << endl << "[Snacks]" << endl;
            selectItem(snacks, 4, money);
        }
        // Asking the user if he wants another product
        cout << endl << "Would you like another item? (y/n): ";
        again = safeYesNoInput();
    }
    // Ending transaction and giving change
    cout << endl << "Transaction finished. Dispensing £" << money << " change." << endl;
    cout << "Thanks for using Alin`s Vending Machine!" << endl;
    // End of program
    return 0;
}
