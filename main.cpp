#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include "bank_customer.h"
#include "buyer.h"
#include "seller.h"

enum PrimaryPrompt{LOGIN, REGISTER, EXIT, ADMIN_LOGIN};
enum RegisterPrompt{CREATE_BUYER, CREATE_SELLER, BACK};
using namespace std;

int main() {
    // self-note : the vectors are manually added
    vector<BankCustomer> bankAccounts;
    vector<Buyer*> buyers;
    vector<seller*> sellers;
    //create a loop prompt 
    PrimaryPrompt prompt = LOGIN;
    RegisterPrompt regPrompt = CREATE_BUYER;
    const string ADMIN_USERNAME = "root";
    const string ADMIN_PASSWORD = "toor";
    string username, password;

    while (prompt != EXIT) {
        cout << "Select an option: " << endl;
        cout << "1. Login" << endl;
        cout << "2. Register" << endl;
        cout << "3. Exit" << endl;
        cout << "4. Admin Login" << endl;
        int choice;
        cin >> choice;
        prompt = static_cast<PrimaryPrompt>(choice - 1);
        switch (prompt) {
            case LOGIN:
                cout << "Login selected." << endl;
                /* if Login is selected, based on authority then provide options:
                assume user is logged in as Buyer for now
                1. Chek Account Status (will display if user is Buyer or Seller or both and linked banking account status)
                Will display Buyer, Seller and Banking Account details
                2. Upgrade Account to Seller
                Will prompt user to enter Seller details and create a Seller account linked to Buyer account
                Will reject if a user dont have a banking account linked
                3. Create Banking Account (if not already linked), will be replaced with banking functions
                Must provides: initial deposit amount, Address, Phone number, Email
                Banking functions will provides: Balance checking, Transaction History, Deposit, Withdraw
                4. Browse Store Functionality
                Will display all stores initially
                Need to select a store to browse each store inventory
                Will display all items in the store inventory
                After selecting an item, will display item details and option to add to cart
                After adding to cart, will notify user item is added to cart
                5. Order Functionality
                Will display all items in cart
                Will provide option to remove item from cart
                Will provide option to checkout
                After checkout invoide will be generated (will go to payment functionality)
                6. Payment Functionality
                Will display all listed invoices
                Pick an invoice to pay
                Will display invoice details and total amount
                Will provide option to pay invoice
                Payment is done through confirmation dialogue
                In confirmation dialogue, will display account balance as precursor
                User will need to manually enter invoice id to pay
                After paying balance will be redacted from buyer and added to the responding seller account
                After payment, order status will be changed to paid
                7. Logout (return to main menu)
                Display confirmation dialogue
                If confirmed, return to main menu
                If not, return to Buyer menu
                8. Delete Account (remove both Buyer and Seller account and relevant banking account)
                Display confirmation dialogue
                If confirmed, delete account and return to main menu
                If not, return to Buyer menu

                assume user is logged in as Seller for now
                9. Check Inventory
                10. Add Item to Inventory
                11. Remove Item from Inventory
                12. View Orders (will display all orders placed to this seller
                Only orders with paid status will be listed
                Order details will listing items, quantity, total amount, buyer details, order status (paid, cancelled, completed)
                extra functions
                9. Exit to main Menu
                10. Exit Program
                **/
                break;
            case REGISTER:
                regPrompt = CREATE_BUYER; // reset regPrompt to CREATE_BUYER when entering register menu
                while (regPrompt != BACK){
                    cout << "Register selected. " << endl;
                    cout << "Select an option: " << endl;
                    cout << "1. Create Buyer Account" << endl;
                    cout << "2. Create Seller Account" << endl;
                    cout << "3. Back" << endl;
                    int regChoice;
                    cin >> regChoice;
                    regPrompt = static_cast<RegisterPrompt>(regChoice - 1);
                    switch (regPrompt) {
                        case CREATE_BUYER:
                            cout << "Create Buyer Account selected." << endl;
                            break;
                        case CREATE_SELLER:
                            cout << "Create Seller Account selected." << endl;
                            break;
                        case BACK:
                            cout << "Back selected." << endl;
                            break;
                        default:
                            cout << "Invalid option." << endl;
                            break;
                    }
                }
                /* if register is selected then went throuhh registration process:
                1. Create a new Buyer Account
                Must provides: Name, Home Address, Phone number, Email
                2. Option to create a Seller Account (will be linked to Buyer account)
                Must Provides 1: Home Address, Phone number, Email
                Must provides 2: Store Name, Store Address, Store Phone number, Store Email
                Must provides 3: initial deposit amount
                After finished immediately logged in as Buyer/Seller
                */
                break;
            case EXIT:
                cout << "Exiting." << endl;
                break;
            case ADMIN_LOGIN:
                /* Prompt for username & password then check the entries with our hard coded features */
                cout << "Username: ";
                cin >> username;
                cout << "Password: ";
                cin >> password;

                if(username == ADMIN_USERNAME && password==ADMIN_PASSWORD){
                    cout<<"logged in"<<endl;
                } else {
                    cout<<"temp fail log"<<endl;
                }
                /** After login create a sub prompt that provides the following features
                1. Account Management
                    - View All Buyers, Sellers
                    - View All details of Buyers, Sellers
                    - Seek certain buyer of seller based on Name / account Id / address / phone number
                    - Create new buyer/seller/Bank account
                    - Remove buyer/seller based on ID (all related info will be deleted)
                2. System Report
                    - Total number of Buyers, Sellers
                    - Total number of Banking Accounts
                */

                int choice;
                    cout << "Select an option:\n";
                    cout << "1. Create Buyer Account\n";
                    cout << "2. Placeholder Option\n";
                    cin >> choice;

                    switch(choice) {
                        case 1:{
                            string buyerName;
                            cout << "Enter buyer name: ";
                            getline(cin, buyerName);
                            int newId = buyers.size() + 1;
                            int newBankId = bankAccounts.size() + 1;

                            BankCustomer newBankAccount(newBankId, buyerName, 0.0);
                            bankAccounts.push_back(newBankAccount);

                            Buyer* newBuyer = new Buyer(newId, buyerName, bankAccounts.back());
                            buyers.push_back(newBuyer);

                            cout << "New Buyer created: ID " << newId 
                                << " with linked bank account ID " << newBankId << "\n";
                            break;
                        }
                        case 2:
                                if (buyers.empty()) {
                                    cout << "No buyers exist yet.\n";
                                } else {
                                    cout << "\nAll Buyers:\n";
                                    for (auto &b : buyers) {
                                        cout << "Buyer ID: " << b->getId() 
                                            << ", Name: " << b->getName() << endl;
                                        cout << "Linked Bank Account:\n";
                                        b->getAccount().printInfo();
                                        cout << "----------------------\n";
                                    }
                                }
                            break;
                        case 3: { 
                            if (buyers.empty()) {
                                cout << "No buyers exist yet.\n";
                                break;
                            }

                            cout << "Search Buyer by:\n";
                            cout << "1. Buyer ID\n";
                            cout << "2. Buyer Name\n";
                            cout << "3. Linked Bank Account ID\n";
                            int searchOption;
                            cin >> searchOption;
                            cin.ignore();

                            bool found = false;

                            if (searchOption == 1) {
                                int searchId;
                                cout << "Enter Buyer ID: ";
                                cin >> searchId;

                                for (auto &b : buyers) {
                                    if (b->getId() == searchId) {
                                        cout << "\nBuyer Details:\n";
                                        cout << "ID: " << b->getId() << endl;
                                        cout << "Name: " << b->getName() << endl;
                                        cout << "Linked Bank Account:\n";
                                        b->getAccount().printInfo();
                                        found = true;
                                        break;
                                    }
                                }
                            } 
                            else if (searchOption == 2) {
                                string searchName;
                                cout << "Enter Buyer Name: ";
                                getline(cin, searchName);

                                for (auto &b : buyers) {
                                    if (b->getName().find(searchName) != string::npos) { // partial match allowed
                                        cout << "\nBuyer Details:\n";
                                        cout << "ID: " << b->getId() << endl;
                                        cout << "Name: " << b->getName() << endl;
                                        cout << "Linked Bank Account:\n";
                                        b->getAccount().printInfo();
                                        found = true;
                                    }
                                }
                            } 
                            else if (searchOption == 3) {
                                int searchBankId;
                                cout << "Enter Linked Bank Account ID: ";
                                cin >> searchBankId;

                                for (auto &b : buyers) {
                                    if (b->getAccount().getId() == searchBankId) {
                                        cout << "\nBuyer Details:\n";
                                        cout << "ID: " << b->getId() << endl;
                                        cout << "Name: " << b->getName() << endl;
                                        cout << "Linked Bank Account:\n";
                                        b->getAccount().printInfo();
                                        found = true;
                                    }
                                }
                            } 
                            else {
                                cout << "Invalid option.\n";
                            }

                            if (!found) {
                                cout << "No buyers matched your search.\n";
                            }

                            break;
                        }
                        case 4: {
                            if (buyers.empty()) {
                                cout << "No buyers exist.\n";
                                break;
                            }

                            int removeId;
                            cout << "Enter Buyer ID to remove: ";
                            cin >> removeId;

                            auto it = remove_if(buyers.begin(), buyers.end(), [removeId](const Buyer& b) {
                                return b.getId() == removeId;
                            });

                            if (it != buyers.end()) {
                                buyers.erase(it, buyers.end());

                                auto bankIt = remove_if(bankAccounts.begin(), bankAccounts.end(), [removeId](const BankCustomer& bc) {
                                    return bc.getId() == removeId;
                                });
                                bankAccounts.erase(bankIt, bankAccounts.end());

                                cout << "Buyer and linked bank account removed successfully.\n";
                            } else {
                                cout << "Buyer with ID " << removeId << " not found.\n";
                            }

                            break;
                        }
                        case 5: { // Create Seller
                            string sellerName;
                            cout << "Enter Seller Name: ";
                            cin.ignore();
                            getline(cin, sellerName);

                            int newSellerId = sellers.size() + 1;  // unique ID for seller
                            int newBankId = bankAccounts.size() + 1;

                            BankCustomer newBankAccount(newBankId, sellerName, 0.0);
                            bankAccounts.push_back(newBankAccount);

                            // create a temporary Buyer object (linked to the bank)
                            Buyer tempBuyer(newSellerId, sellerName, bankAccounts.back());

                            // now call seller constructor correctly: Buyer, sellerId, sellerName
                            seller* newSeller = new seller(tempBuyer, newSellerId, sellerName);
                            sellers.push_back(newSeller);

                            cout << "New Seller account created. Seller ID: " << newSellerId
                                << " | Linked Bank Account ID: " << newBankId << ".\n";
                        }
                         case 6: { // View All Sellers
                            if (sellers.empty()) {
                                cout << "No sellers available.\n";
                            } else {
                                cout << "List of Sellers:\n";
                                for (auto s : sellers) {
                                    cout << "Seller ID: " << s->getId()
                                        << " | Name: " << s->getName()
                                        << " | Linked Bank Account ID: " << s->getAccount().getId()
                                        << " | Balance: $" << s->getAccount().getBalance() << "\n";
                                }
                            }
                            break;
                        }
                        case 7: {
                            if (sellers.empty()) {
                                cout << "No sellers available.\n";
                                break;
                            }

                            int searchId;
                            cout << "Enter Seller ID to view details: ";
                            cin >> searchId;

                            bool found = false;
                            for (auto s : sellers) {
                                if (s->getId() == searchId) {
                                    cout << "Seller Details:\n";
                                    cout << "Seller ID: " << s->getId() << "\n";
                                    cout << "Name: " << s->getName() << "\n";
                                    cout << "Linked Bank Account ID: " << s->getAccount().getId() << "\n";
                                    cout << "Balance: $" << s->getAccount().getBalance() << "\n";
                                    found = true;
                                    break;
                                }
                            }

                            if (!found) {
                                cout << "Seller with ID " << searchId << " not found.\n";
                            }
                            break;
                        }
                    case 8: { // Remove Seller
                    if (sellers.empty()) {
                        cout << "No sellers exist.\n";
                        break;
                    }

                    int removeId;
                    cout << "Enter Seller ID to remove: ";
                    cin >> removeId;

                    bool found = false;
                    for (auto it = sellers.begin(); it != sellers.end(); ++it) {
                        if ((*it)->getId() == removeId) {
                            // Delete the heap-allocated seller
                            delete *it;

                            // Remove pointer from vector
                            sellers.erase(it);

                            cout << "Seller removed successfully.\n";
                            found = true;
                            break;
                        }
                    }

                    if (!found) {
                        cout << "Seller with ID " << removeId << " not found.\n";
                    }

                    break;
                }      
                break;
            default:
                cout << "Invalid option." << endl;
                break;
        }
        cout << endl;
    }
    return 1;
}
