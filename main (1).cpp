#include <iostream>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <ctime>
#include <cstdlib>
#include <cctype>

// Global Constants ------------------------
const std::string INPUT_FILE = "new_accounts.txt";
const std::string ERROR_FILE = "invalid_accounts.txt";
const std::string LOG_FILE = "transaction_log.txt";
const std::string OUTPUT_FILE = "created_accounts.txt";

const int MAX_ACCOUNTS = 100;
const double STUDENT_BONUS = 150.0;
const double REGULAR_BONUS = 100.0;
const double MAX_OVERDRAFT = -50.0;

//  BankAccount Class ------------------------
class BankAccount {
private:
    std::string accountId;
    std::string firstName;
    std::string lastName;
    double availableBalance;
    double presentBalance;
    std::string email;

public:
    // Default constructor
    BankAccount() : accountId("00000000"), firstName(""), lastName(""), availableBalance(0.0), presentBalance(0.0), email("") {}

    // Constructor with validation
    BankAccount(const std::string &fName, const std::string &lName, const std::string &ssn, const std::string &emailAddr) {
        setAccount(fName, lName, ssn, emailAddr);
    }

    // Copy constructor
    BankAccount(const BankAccount &other) {
        accountId = other.accountId;
        firstName = other.firstName;
        lastName = other.lastName;
        availableBalance = other.availableBalance;
        presentBalance = other.presentBalance;
        email = other.email;
    }

    // Destructor
    ~BankAccount() {
        accountId = "00000000";
        firstName = "";
        lastName = "";
        availableBalance = 0.0;
        presentBalance = 0.0;
        email = "";
    }

    //  Setters ------------------------
    void setAccount(const std::string &fName, const std::string &lName, const std::string &ssn, const std::string &emailAddr) {
        if (validateName(fName) && validateName(lName) && validateSSN(ssn) && validateEmail(emailAddr)) {
            firstName = fName;
            lastName = lName;
            email = emailAddr;
            accountId = generateAccountId();
            availableBalance = 0.0;
            presentBalance = determineBonus(emailAddr);
            logTransaction("Account created: " + accountId);
        } else {
            logTransaction("Invalid record: " + fName + " " + lName + " " + ssn + " " + emailAddr);
        }
    }

    void setAvailableBalance(double amount) {
        if (amount <= presentBalance && amount >= MAX_OVERDRAFT)
            availableBalance = amount;
        else
            logTransaction("Invalid available balance for account " + accountId);
    }

    void setPresentBalance(double amount) {
        if (amount >= MAX_OVERDRAFT)
            presentBalance = amount;
        else
            logTransaction("Invalid present balance for account " + accountId);
    }

    // Getters ------------------------
    std::string getAccountId() const { return accountId; }
    std::string getFirstName() const { return firstName; }
    std::string getLastName() const { return lastName; }
    std::string getEmail() const { return email; }
    double getAvailableBalance() const { return availableBalance; }
    double getPresentBalance() const { return presentBalance; }

    // Print account details
    void printAccount() const {
        std::cout << std::left << std::setw(10) << accountId
                  << std::setw(15) << firstName
                  << std::setw(15) << lastName
                  << std::setw(25) << email
                  << std::right << std::setw(10) << std::fixed << std::setprecision(2) << availableBalance
                  << std::setw(10) << presentBalance << "\n";
    }

private:
    // Validation ------------------------
    bool validateSSN(const std::string &ssn) const {
        if (ssn.length() != 10) return false;
        for (char c : ssn)
            if (!isdigit(c)) return false;
        return true;
    }

    bool validateName(const std::string &name) const {
        if (name.length() < 2) return false;
        for (char c : name)
            if (!isalpha(c)) return false;
        return true;
    }

    bool validateEmail(const std::string &emailAddr) const {
        size_t atPos = emailAddr.find('@');
        size_t dotPos = emailAddr.find('.', atPos);
        if (atPos == std::string::npos || dotPos == std::string::npos) return false;
        if (atPos < 4) return false; // username too short
        std::string domain = emailAddr.substr(dotPos + 1);
        return domain == "com" || domain == "edu";
    }

    double determineBonus(const std::string &emailAddr) const {
        if (emailAddr.find(".edu") != std::string::npos)
            return STUDENT_BONUS;
        return REGULAR_BONUS;
    }

    std::string generateAccountId() const {
        static int sequential = 1;
        int randomPart = rand() % 900000 + 100000; // first 6 digits
        std::ostringstream oss;
        oss << randomPart << std::setw(2) << std::setfill('0') << sequential++;
        return oss.str();
    }

    void logTransaction(const std::string &message) const {
        std::ofstream log(LOG_FILE, std::ios::app);
        log << message << "\n";
        log.close();
    }
};

//  Stack Class ------------------------
class AccountStack {
private:
    BankAccount accounts[MAX_ACCOUNTS];
    int top;

public:
    AccountStack() : top(-1) {}

    bool push(const BankAccount &acc) {
        if (top >= MAX_ACCOUNTS - 1) return false;
        accounts[++top] = acc;
        return true;
    }

    bool pop(BankAccount &acc) {
        if (top < 0) return false;
        acc = accounts[top--];
        return true;
    }

    void printAll() const {
        for (int i = 0; i <= top; i++)
            accounts[i].printAccount();
    }

    bool isEmpty() const { return top == -1; }
};

// Main Function ------------------------
int main() {
    srand(static_cast<unsigned int>(time(0))); // Seed random

    AccountStack accountStack;
    std::ifstream infile(INPUT_FILE);
    std::ofstream errorFile(ERROR_FILE);
    std::string ssn, fName, lName, email;
    int processed = 0, created = 0, invalid = 0;

    if (!infile) {
        std::cerr << "Error opening input file\n";
        return 1;
    }

    // Process accounts from file
    while (infile >> ssn >> fName >> lName >> email) {
        processed++;
        BankAccount temp(fName, lName, ssn, email);
        if (ssn.length() == 10 && accountStack.push(temp)) {
            created++;
        } else {
            invalid++;
            errorFile << ssn << " " << fName << " " << lName << " " << email << "\n";
        }
    }

    infile.close();
    errorFile.close();

    // Menu-driven interface
    int choice;
    do {
        std::cout << "\nMenu:\n";
        std::cout << "1. Print all created accounts\n";
        std::cout << "2. Print all invalid records\n";
        std::cout << "3. Print log file\n";
        std::cout << "4. Quit\n";
        std::cout << "Enter choice: ";
        std::cin >> choice;

        switch (choice) {
            case 1:
                accountStack.printAll();
                break;
            case 2: {
                std::ifstream err(ERROR_FILE);
                std::string line;
                while (getline(err, line)) std::cout << line << "\n";
                err.close();
                break;
            }
            case 3: {
                std::ifstream log(LOG_FILE);
                std::string line;
                while (getline(log, line)) std::cout << line << "\n";
                log.close();
                break;
            }
            case 4: {
                std::ofstream out(OUTPUT_FILE);
                while (!accountStack.isEmpty()) {
                    BankAccount acc;
                    accountStack.pop(acc);
                    out << std::left << std::setw(10) << acc.getAccountId()
                        << std::setw(15) << acc.getFirstName()
                        << std::setw(15) << acc.getLastName()
                        << std::setw(25) << acc.getEmail()
                        << std::right << std::setw(10) << std::fixed << std::setprecision(2) << acc.getAvailableBalance()
                        << std::setw(10) << acc.getPresentBalance() << "\n";
                }
                out.close();
                std::cout << "Exiting program. Accounts saved to file.\n";
                break;
            }
            default:
                std::cout << "Invalid choice.\n";
        }
    } while (choice != 4);

    std::cout << "\nProcessed: " << processed << ", Created: " << created << ", Invalid: " << invalid << "\n";

    return 0;
}
