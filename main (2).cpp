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
const int SSN_LENGTH = 10;
const int MIN_NAME_LEN = 2;
const int MIN_USER_LEN = 4;
const int MIN_SERVER_LEN = 4;
 
// Sequential counter for account IDs
int g_sequential = 1;
 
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
    BankAccount(const std::string &fName, const std::string &lName, const std::string &ssn, const std::string &emailAddr)
        : accountId("00000000"), firstName(""), lastName(""), availableBalance(0.0), presentBalance(0.0), email("") {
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
            logTransaction("Account created: " + accountId + " | " + firstName + " " + lastName);
        } else {
            logTransaction("Invalid record: " + ssn + " " + fName + " " + lName + " " + emailAddr);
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
 
    void setEmail(const std::string &emailAddr) {
        if (validateEmail(emailAddr))
            email = emailAddr;
        else
            logTransaction("Invalid email for account " + accountId);
    }
 
    void setName(const std::string &fName, const std::string &lName) {
        if (validateName(fName) && validateName(lName)) {
            firstName = fName;
            lastName = lName;
        } else {
            logTransaction("Invalid name for account " + accountId);
        }
    }
 
    // Getters ------------------------
    std::string getAccountId() const { return accountId; }
    std::string getFirstName() const { return firstName; }
    std::string getLastName() const { return lastName; }
    std::string getEmail() const { return email; }
    double getAvailableBalance() const { return availableBalance; }
    double getPresentBalance() const { return presentBalance; }
    bool isValid() const { return accountId != "00000000"; }
 
    // Print account details
    void printAccount() const {
        std::cout << std::left << std::setw(10) << accountId
                  << std::setw(15) << firstName
                  << std::setw(15) << lastName
                  << std::setw(30) << email
                  << std::right << std::setw(10) << std::fixed << std::setprecision(2) << availableBalance
                  << std::setw(10) << presentBalance << "\n";
    }
 
private:
    // Validation ------------------------
    bool validateSSN(const std::string &ssn) const {
        if (static_cast<int>(ssn.length()) != SSN_LENGTH) return false;
        for (int i = 0; i < static_cast<int>(ssn.length()); i++)
            if (!isdigit(ssn[i])) return false;
        return true;
    }
 
    bool validateName(const std::string &name) const {
        if (static_cast<int>(name.length()) < MIN_NAME_LEN) return false;
        for (int i = 0; i < static_cast<int>(name.length()); i++)
            if (!isalpha(name[i])) return false;
        return true;
    }
 
    bool validateEmail(const std::string &emailAddr) const {
        size_t atPos = emailAddr.find('@');
        if (atPos == std::string::npos) return false;
 
        std::string username = emailAddr.substr(0, atPos);
        std::string afterAt = emailAddr.substr(atPos + 1);
 
        size_t dotPos = afterAt.find('.');
        if (dotPos == std::string::npos) return false;
 
        std::string mailserver = afterAt.substr(0, dotPos);
        std::string domain = afterAt.substr(dotPos + 1);
 
        // Validate username: min 4 chars, alphanumeric + '.' + '_' allowed
        if (static_cast<int>(username.length()) < MIN_USER_LEN) return false;
        for (int i = 0; i < static_cast<int>(username.length()); i++) {
            char c = username[i];
            if (!isalnum(c) && c != '.' && c != '_') return false;
        }
 
        // Validate mailserver: min 4 alpha chars
        if (static_cast<int>(mailserver.length()) < MIN_SERVER_LEN) return false;
        for (int i = 0; i < static_cast<int>(mailserver.length()); i++)
            if (!isalpha(mailserver[i])) return false;
 
        // Validate domain
        return domain == "com" || domain == "edu";
    }
 
    double determineBonus(const std::string &emailAddr) const {
        if (emailAddr.find(".edu") != std::string::npos)
            return STUDENT_BONUS;
        return REGULAR_BONUS;
    }
 
    // 8 digits: first 6 random, last 2 sequential (01, 02, ...)
    std::string generateAccountId() {
        int randomPart = rand() % 900000 + 100000;
        std::ostringstream oss;
        oss << randomPart << std::setw(2) << std::setfill('0') << g_sequential++;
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
    srand(static_cast<unsigned int>(time(0)));
 
    AccountStack accountStack;
    std::ifstream infile(INPUT_FILE);
    std::ofstream errorFile(ERROR_FILE);
    std::string ssn, fName, lName, email;
    int processed = 0, created = 0, invalid = 0;
    int choice;
 
    if (!infile) {
        std::cerr << "Error opening input file\n";
        return 1;
    }
 
    // Menu-driven interface
    do {
        std::cout << "\nMenu:\n";
        std::cout << "1. Process all new account requests\n";
        std::cout << "2. Print all created accounts\n";
        std::cout << "3. Print all invalid records\n";
        std::cout << "4. Print log file\n";
        std::cout << "5. Quit\n";
        std::cout << "Enter choice (1-5): ";
        std::cin >> choice;
 
        switch (choice) {
            case 1: {
                infile.clear();
                infile.seekg(0);
                errorFile.close();
                errorFile.open(ERROR_FILE);
                processed = 0; created = 0; invalid = 0;
 
                while (infile >> ssn >> fName >> lName >> email) {
                    processed++;
                    BankAccount temp(fName, lName, ssn, email);
                    if (temp.isValid() && accountStack.push(temp)) {
                        created++;
                    } else {
                        invalid++;
                        errorFile << ssn << " " << fName << " " << lName << " " << email << "\n";
                    }
                }
                errorFile.flush();
                std::cout << "\nProcessed: " << processed << ", Created: " << created << ", Invalid: " << invalid << "\n";
                break;
            }
            case 2: {
                std::cout << std::left
                          << std::setw(10) << "Acct ID"
                          << std::setw(15) << "First"
                          << std::setw(15) << "Last"
                          << std::setw(30) << "Email"
                          << std::right
                          << std::setw(10) << "Avail Bal"
                          << std::setw(10) << "Pres Bal" << "\n";
                std::cout << std::string(90, '-') << "\n";
                accountStack.printAll();
                break;
            }
            case 3: {
                std::ifstream err(ERROR_FILE);
                std::string line;
                while (getline(err, line)) std::cout << line << "\n";
                err.close();
                break;
            }
            case 4: {
                std::ifstream log(LOG_FILE);
                std::string line;
                while (getline(log, line)) std::cout << line << "\n";
                log.close();
                break;
            }
            case 5: {
                std::ofstream out(OUTPUT_FILE);
                while (!accountStack.isEmpty()) {
                    BankAccount acc;
                    accountStack.pop(acc);
                    out << std::left << std::setw(10) << acc.getAccountId()
                        << std::setw(15) << acc.getFirstName()
                        << std::setw(15) << acc.getLastName()
                        << std::setw(30) << acc.getEmail()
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
    } while (choice != 5);
 
    infile.close();
    errorFile.close();
    return 0;
}