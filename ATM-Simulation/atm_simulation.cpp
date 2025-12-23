/*
 * Enhanced ATM Simulation System
 * =============================
 * 
 * This file implements a comprehensive object-oriented ATM simulation system
 * demonstrating core OOP principles: encapsulation, inheritance, abstraction,
 * and polymorphism. It includes advanced features like transaction history,
 * money transfers, user profiles, security, and administrator functionality.
 *
 * Class Structure:
 * ---------------
 * - Hardware Components: CardReader, Keypad, Screen, CashDispenser, ReceiptPrinter, SecurityCamera
 * - Core Classes: Bank, Account, AccountManager, ATM, SecurityManager, Logger
 * - User Classes: User, UserProfile, Administrator, Customer
 * - Transaction Hierarchy: Transaction (abstract), Withdrawal, Deposit, BalanceInquiry, Transfer, 
 *   BillPayment, AccountManagement, ChangePIN
 * - Exception Classes: ATMException, InsufficientFundsException, InvalidPINException, etc.
 *
 * Enhanced UML Class Diagram:
 * --------------------------
 * ┌───────────────┐           ┌───────────────┐           ┌───────────────┐
 * │     ATM       │◆────────○│     Bank      │◆────────○│    Account    │
 * ├───────────────┤           ├───────────────┤           ├───────────────┤
 * │-screen        │           │-accounts      │           │-accountNumber │
 * │-keypad        │           │-users         │           │-pin           │
 * │-cashDispenser │           │-transactions  │           │-balance       │
 * │-cardReader    │           │-logger        │           │-status        │
 * │-receiptPrinter│           ├───────────────┤           │-owner         │
 * │-securityCamera│           │+authenticate()│           │-transactions  │
 * │-securityMgr   │           │+getAccount()  │           ├───────────────┤
 * │-bank          │           │+createUser()  │           │+credit()      │
 * │-currentAccount│           │+createAccount()│          │+debit()       │
 * │-currentUser   │           │+transferFunds()│          │+getBalance()  │
 * │-logger        │           └───────────────┘           │+getHistory()  │
 * ├───────────────┤                  ▲                    │+changePin()   │
 * │+run()         │                  │                    │+freeze()      │
 * │+authenticateUser()│              │                    │+unfreeze()    │
 * │+performTransactions()│           │                    └───────────────┘
 * │+enterAdminMode()│            ┌───────────────┐                ▲
 * └───────────────┘              │AccountManager │                │
 *        ┬                       ├───────────────┤                │
 *        │                       │-bank          │                │
 *        │uses                   │-logger        │                │
 *        ▼                       ├───────────────┤                │
 * ┌───────────────┐              │+createAccount()│               │
 * │  Transaction  │              │+closeAccount() │               │
 * ├───────────────┤              │+freezeAccount()│               │
 * │#account       │◆─────────────│+modifyAccount()│───────────────┘
 * │#screen        │              └───────────────┘
 * │#keypad        │                     ▲
 * │#amount        │                     │
 * │#timestamp     │                     │
 * │#status        │                     │
 * │#transactionId │                     │
 * ├───────────────┤                     │
 * │+execute()     │              ┌──────┴───────┐
 * │+getReceipt()  │              │    User      │
 * │+cancel()      │              ├──────────────┤
 * │+log()         │              │-userId       │
 * └───────────────┘              │-username     │
 *        ▲                       │-password     │
 *        │                       │-userType     │
 * ┌──────┴────────┬─────────────┬┴──────────────┼────────────────┐
 * │               │             │               │                │
 * ┌───────────────┐ ┌───────────┴─┐ ┌───────────┴─┐ ┌────────────┴─┐ ┌───────────────┐
 * │  Withdrawal   │ │    Deposit  │ │BalanceInquiry│ │   Transfer   │ │  BillPayment  │
 * ├───────────────┤ ├─────────────┤ ├─────────────┤ ├──────────────┤ ├───────────────┤
 * │-cashDispenser │ │-depositSlot │ │             │ │-targetAccount│ │-payeeList     │
 * ├───────────────┤ ├─────────────┤ ├─────────────┤ ├──────────────┤ ├───────────────┤
 * │+execute()     │ │+execute()   │ │+execute()   │ │+execute()    │ │+execute()     │
 * └───────────────┘ └─────────────┘ └─────────────┘ └──────────────┘ └───────────────┘
 *
 * Hardware Components:
 * ┌───────────────┐ ┌───────────────┐ ┌───────────────┐ ┌───────────────┐ ┌───────────────┐ ┌───────────────┐
 * │  CardReader   │ │    Keypad     │ │    Screen     │ │ CashDispenser │ │ReceiptPrinter │ │SecurityCamera │
 * ├───────────────┤ ├───────────────┤ ├───────────────┤ ├───────────────┤ ├───────────────┤ ├───────────────┤
 * │+readCard()    │ │+getInput()    │ │+display()     │ │-cashAvailable │ │+printReceipt()│ │+recordVideo() │
 * │+ejectCard()   │ │+getSecurePin()│ │+displayMenu() │ ├───────────────┤ │+isOperational()││+takeSnapshot()│
 * │+isCardValid() │ │+cancelInput() │ │+clearScreen() │ │+dispenseCash() │ └───────────────┘ └───────────────┘
 * └───────────────┘ └───────────────┘ └───────────────┘ │+isSufficientCash()│
 *                                                       └───────────────┘
 */

#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <limits>
#include <map>
#include <algorithm>
#include <ctime>
#include <chrono>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <random>
#include <functional>
#include <cctype>
#include <queue>
#include <thread>
#include <mutex>
#include <stdexcept>
#include <optional>
#include <utility>

// Forward declarations
class Account;
class Transaction;
class User;
class Customer;
class Administrator;
class Bank;
class AccountManager;
class SecurityManager;
class Logger;
class TransactionManager;
class ReceiptPrinter;
class SecurityCamera;
class DepositSlot;
class Keypad;
class Screen;
class CashDispenser;
class CardReader;
class BankDatabase;
class ATMException;
class InsufficientFundsException;
class SecurityException;
class HardwareException;
class InvalidInputException;
class TransferTransaction;
class BillPaymentTransaction;
class ChangePINTransaction;
class TransactionHistory;

// Exception classes for ATM operations
class ATMException : public std::runtime_error {
public:
    ATMException(const std::string& message) : std::runtime_error(message) {}
};

class InsufficientFundsException : public ATMException {
public:
    InsufficientFundsException(const std::string& message) : ATMException(message) {}
};

class SecurityException : public ATMException {
public:
    SecurityException(const std::string& message) : ATMException(message) {}
};

class HardwareException : public ATMException {
public:
    HardwareException(const std::string& message) : ATMException(message) {}
};

class InvalidInputException : public ATMException {
public:
    InvalidInputException(const std::string& message) : ATMException(message) {}
};

// Utility class for generating transaction IDs and timestamps
class TransactionUtil {
public:
    static std::string generateTransactionID() {
        static int counter = 1000;
        std::stringstream ss;
        ss << "TXN" << std::setw(8) << std::setfill('0') << ++counter;
        return ss.str();
    }
    
    static std::string getCurrentTimestamp() {
        auto now = std::chrono::system_clock::now();
        auto in_time_t = std::chrono::system_clock::to_time_t(now);
        
        std::stringstream ss;
        ss << std::put_time(std::localtime(&in_time_t), "%Y-%m-%d %H:%M:%S");
        return ss.str();
    }
    
    static std::string formatCurrency(double amount) {
        std::stringstream ss;
        ss << std::fixed << std::setprecision(2) << amount;
        return "$" + ss.str();
    }
};

// Enhanced hardware component simulations
class Screen {
private:
    bool operational;
    
public:
    Screen() : operational(true) {}
    
    void display(const std::string& message) const {
        checkOperational();
        std::cout << message << std::endl;
    }
    
    void displayMessageLine(const std::string& message) const {
        checkOperational();
        std::cout << message << std::endl;
    }
    
    void displayDollarAmount(double amount) const {
        checkOperational();
        std::cout << TransactionUtil::formatCurrency(amount) << std::endl;
    }
    
    void displayMenu(const std::string& title, const std::vector<std::string>& options) const {
        checkOperational();
        displayMessageLine("\n" + title + ":");
        for (size_t i = 0; i < options.size(); ++i) {
            displayMessageLine(std::to_string(i+1) + " - " + options[i]);
        }
    }
    
    void clearScreen() const {
        checkOperational();
        for (int i = 0; i < 50; ++i) {
            std::cout << std::endl;
        }
    }
    
    bool isOperational() const {
        return operational;
    }
    
    void setOperational(bool status) {
        operational = status;
    }
    
private:
    void checkOperational() const {
        if (!operational) {
            throw HardwareException("Screen is not operational");
        }
    }
};

class Keypad {
private:
    bool operational;
    
public:
    Keypad() : operational(true) {}
    
    int getInput() const {
        checkOperational();
        
        int input;
        std::cin >> input;
        
        // Clear input buffer in case of invalid input
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            throw InvalidInputException("Invalid numeric input");
        }
        
        return input;
    }
    
    std::string getStringInput() const {
        checkOperational();
        
        std::string input;
        std::cin >> input;
        
        if (input.empty()) {
            throw InvalidInputException("Empty input received");
        }
        
        return input;
    }
    
    int getMenuSelection(int maxOption) const {
        int selection = getInput();
        
        if (selection < 1 || selection > maxOption) {
            throw InvalidInputException("Selection out of valid range");
        }
        
        return selection;
    }
    
    std::string getSecurePin() const {
        checkOperational();
        
        // In a real system, this would mask the input
        std::string pin;
        std::cin >> pin;
        
        // Basic validation
        if (pin.length() < 4 || pin.length() > 6) {
            throw InvalidInputException("PIN must be between 4 and 6 digits");
        }
        
        for (char c : pin) {
            if (!std::isdigit(c)) {
                throw InvalidInputException("PIN must contain only digits");
            }
        }
        
        return pin;
    }
    
    void cancelInput() const {
        checkOperational();
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    
    bool isOperational() const {
        return operational;
    }
    
    void setOperational(bool status) {
        operational = status;
    }
    
private:
    void checkOperational() const {
        if (!operational) {
            throw HardwareException("Keypad is not operational");
        }
    }
};

class CashDispenser {
private:
    int countOfBills;
    bool operational;
    static const int INITIAL_COUNT = 500;
    static const int BILL_VALUE = 20;
    std::mutex dispenseMutex; // For thread safety

public:
    CashDispenser() : countOfBills(INITIAL_COUNT), operational(true) {}
    
    bool dispenseCash(int amount) {
        checkOperational();
        
        // Lock to prevent concurrent access to dispenser
        std::lock_guard<std::mutex> lock(dispenseMutex);
        
        // Number of $20 bills required for the request
        int billsRequired = amount / BILL_VALUE;
        
        // Check if dispenser can satisfy the request
        if (countOfBills >= billsRequired) {
            countOfBills -= billsRequired;
            
            // Simulating the mechanical process of dispensing
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
            
            return true; // Successful
        }
        return false; // Not enough cash available
    }
    
    bool isSufficientCashAvailable(int amount) const {
        checkOperational();
        
        // Check if amount is divisible by bill value
        if (amount % BILL_VALUE != 0) {
            throw InvalidInputException("Amount must be a multiple of $" + 
                                       std::to_string(BILL_VALUE));
        }
        
        int billsRequired = amount / BILL_VALUE;
        return countOfBills >= billsRequired;
    }
    
    int getCashAvailable() const {
        checkOperational();
        return countOfBills * BILL_VALUE;
    }
    
    void refill(int additionalBills) {
        checkOperational();
        
        if (additionalBills <= 0) {
            throw InvalidInputException("Refill amount must be positive");
        }
        
        std::lock_guard<std::mutex> lock(dispenseMutex);
        countOfBills += additionalBills;
    }
    
    bool isOperational() const {
        return operational;
    }
    
    void setOperational(bool status) {
        operational = status;
    }
    
private:
    void checkOperational() const {
        if (!operational) {
            throw HardwareException("Cash dispenser is not operational");
        }
    }
};

class CardReader {
private:
    bool operational;
    bool cardInserted;
    
public:
    CardReader() : operational(true), cardInserted(false) {}
    
    std::string readCard() {
        checkOperational();
        
        if (cardInserted) {
            throw HardwareException("Card already inserted");
        }
        
        Screen screen;
        screen.display("Please enter your card number: ");
        
        Keypad keypad;
        std::string cardNumber = keypad.getStringInput();
        
        // Validate card number (simple validation for simulation)
        if (cardNumber.length() < 5 || cardNumber.length() > 16) {
            throw InvalidInputException("Invalid card number format");
        }
        
        cardInserted = true;
        return cardNumber;
    }
    
    void ejectCard() {
        checkOperational();
        
        if (!cardInserted) {
            throw HardwareException("No card to eject");
        }
        
        // Simulate card ejection
        std::this_thread::sleep_for(std::chrono::milliseconds(300));
        cardInserted = false;
        
        Screen screen;
        screen.displayMessageLine("Please take your card.");
    }
    
    bool isCardValid(const std::string& cardNumber) const {
        checkOperational();
        
        // This would perform a Luhn check in a real system
        // For simulation, just check that it's all digits and length is reasonable
        if (cardNumber.length() < 5 || cardNumber.length() > 16) {
            return false;
        }
        
        return std::all_of(cardNumber.begin(), cardNumber.end(), 
                          [](char c) { return std::isdigit(c); });
    }
    
    bool hasCard() const {
        return cardInserted;
    }
    
    bool isOperational() const {
        return operational;
    }
    
    void setOperational(bool status) {
        operational = status;
    }
    
private:
    void checkOperational() const {
        if (!operational) {
            throw HardwareException("Card reader is not operational");
        }
    }
};

class DepositSlot {
private:
    bool operational;
    bool envelopeReceived;
    
public:
    DepositSlot() : operational(true), envelopeReceived(false) {}
    
    bool isEnvelopeReceived() {
        checkOperational();
        
        // Simulate the physical action of receiving an envelope
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
        
        // For simulation, always return true as if user inserted envelope
        envelopeReceived = true;
        return envelopeReceived;
    }
    
    void reset() {
        envelopeReceived = false;
    }
    
    bool isOperational() const {
        return operational;
    }
    
    void setOperational(bool status) {
        operational = status;
    }
    
private:
    void checkOperational() const {
        if (!operational) {
            throw HardwareException("Deposit slot is not operational");
        }
    }
};

class ReceiptPrinter {
private:
    bool operational;
    bool paperAvailable;
    
public:
    ReceiptPrinter() : operational(true), paperAvailable(true) {}
    
    void printReceipt(const std::string& receiptText) {
        checkOperational();
        
        if (!paperAvailable) {
            throw HardwareException("Receipt printer is out of paper");
        }
        
        // Simulate printing
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        
        Screen screen;
        screen.displayMessageLine("\n--- RECEIPT ---");
        screen.displayMessageLine(receiptText);
        screen.displayMessageLine("--- END OF RECEIPT ---\n");
    }
    
    bool isOperational() const {
        return operational;
    }
    
    void setOperational(bool status) {
        operational = status;
    }
    
    bool hasPaper() const {
        return paperAvailable;
    }
    
    void refillPaper() {
        paperAvailable = true;
    }
    
private:
    void checkOperational() const {
        if (!operational) {
            throw HardwareException("Receipt printer is not operational");
        }
    }
};

class SecurityCamera {
private:
    bool operational;
    bool recording;
    
public:
    SecurityCamera() : operational(true), recording(false) {}
    
    void startRecording() {
        checkOperational();
        
        if (recording) {
            return; // Already recording
        }
        
        recording = true;
    }
    
    void stopRecording() {
        checkOperational();
        
        if (!recording) {
            return; // Not recording
        }
        
        recording = false;
    }
    
    std::string takeSnapshot() const {
        checkOperational();
        
        // In a real system, this would capture an image
        // For simulation, just return a timestamp
        return "Snapshot taken at: " + TransactionUtil::getCurrentTimestamp();
    }
    
    bool isRecording() const {
        return recording;
    }
    
    bool isOperational() const {
        return operational;
    }
    
    void setOperational(bool status) {
        operational = status;
    }
    
private:
    void checkOperational() const {
        if (!operational) {
            throw HardwareException("Security camera is not operational");
        }
    }
};

// Forward declaration for circular dependencies
class User;

// Transaction record to store transaction history
class TransactionRecord {
private:
    std::string transactionId;
    std::string transactionType;
    double amount;
    std::string timestamp;
    std::string accountNumber;
    std::string status;
    std::string details;

public:
    TransactionRecord(const std::string& transactionType, double amount, 
                    const std::string& accountNumber, const std::string& status = "Completed")
        : transactionId(TransactionUtil::generateTransactionID()),
          transactionType(transactionType), amount(amount),
          timestamp(TransactionUtil::getCurrentTimestamp()),
          accountNumber(accountNumber), status(status), details("") {}
    
    void setDetails(const std::string& transactionDetails) {
        details = transactionDetails;
    }
    
    void setStatus(const std::string& newStatus) {
        status = newStatus;
    }
    
    // Accessor methods
    std::string getTransactionId() const { return transactionId; }
    std::string getTransactionType() const { return transactionType; }
    double getAmount() const { return amount; }
    std::string getTimestamp() const { return timestamp; }
    std::string getAccountNumber() const { return accountNumber; }
    std::string getStatus() const { return status; }
    std::string getDetails() const { return details; }
    
    // Generate receipt text
    std::string getReceiptText() const {
        std::stringstream receipt;
        receipt << "Transaction ID: " << transactionId << "\n"
                << "Date/Time: " << timestamp << "\n"
                << "Type: " << transactionType << "\n"
                << "Account: " << accountNumber << "\n"
                << "Amount: " << TransactionUtil::formatCurrency(amount) << "\n"
                << "Status: " << status;
        
        if (!details.empty()) {
            receipt << "\nDetails: " << details;
        }
        
        return receipt.str();
    }
};

// Enhanced User class
class User {
private:
    std::string userId;
    std::string username;
    std::string password;
    std::string email;
    std::string phoneNumber;
    bool isAdmin;
    bool isActive;
    std::string lastLogin;
    
public:
    User(const std::string& userId, const std::string& username, 
         const std::string& password, bool isAdmin = false)
        : userId(userId), username(username), password(password),
          email(""), phoneNumber(""), isAdmin(isAdmin), isActive(true),
          lastLogin(TransactionUtil::getCurrentTimestamp()) {}
          
    // Virtual destructor for polymorphic behavior
    virtual ~User() = default;
    
    // Accessor methods
    std::string getUserId() const { return userId; }
    std::string getUsername() const { return username; }
    bool checkPassword(const std::string& inputPassword) const { return password == inputPassword; }
    std::string getEmail() const { return email; }
    std::string getPhoneNumber() const { return phoneNumber; }
    bool getIsAdmin() const { return isAdmin; }
    bool getIsActive() const { return isActive; }
    std::string getLastLogin() const { return lastLogin; }
    
    // Mutator methods
    void setEmail(const std::string& newEmail) { email = newEmail; }
    void setPhoneNumber(const std::string& newPhone) { phoneNumber = newPhone; }
    void setPassword(const std::string& newPassword) { password = newPassword; }
    void setActive(bool active) { isActive = active; }
    void updateLastLogin() { lastLogin = TransactionUtil::getCurrentTimestamp(); }
};

// Customer class derived from User
class Customer : public User {
private:
    std::vector<std::string> accountIds; // IDs of accounts owned by customer
    
public:
    Customer(const std::string& userId, const std::string& username, const std::string& password)
        : User(userId, username, password, false) {}
    
    void addAccount(const std::string& accountId) {
        accountIds.push_back(accountId);
    }
    
    void removeAccount(const std::string& accountId) {
        accountIds.erase(std::remove(accountIds.begin(), accountIds.end(), accountId),
                        accountIds.end());
    }
    
    const std::vector<std::string>& getAccounts() const {
        return accountIds;
    }
    
    bool hasAccount(const std::string& accountId) const {
        return std::find(accountIds.begin(), accountIds.end(), accountId) != accountIds.end();
    }
};

// Administrator class derived from User
class Administrator : public User {
private:
    std::string employeeId;
    std::string securityLevel;
    
public:
    Administrator(const std::string& userId, const std::string& username, 
                 const std::string& password, const std::string& employeeId,
                 const std::string& securityLevel = "Standard")
        : User(userId, username, password, true),
          employeeId(employeeId), securityLevel(securityLevel) {}
    
    std::string getEmployeeId() const { return employeeId; }
    std::string getSecurityLevel() const { return securityLevel; }
    void setSecurityLevel(const std::string& level) { securityLevel = level; }
    
    bool canModifyATM() const {
        return securityLevel == "Administrator" || securityLevel == "Service";
    }
    
    bool canModifyAccounts() const {
        return true; // All admins can modify accounts
    }
};

// Enhanced Account class with more features
class Account {
public:
    enum class Status {
        Active,
        Frozen,
        Closed,
        PendingApproval,
        Overdrawn
    };
    
    enum class Type {
        Checking,
        Savings,
        Investment,
        Credit,
        Loan
    };
    
private:
    std::string accountNumber;
    int pin;
    double availableBalance;
    double totalBalance;
    Type accountType;
    Status accountStatus;
    std::vector<TransactionRecord> transactionHistory;
    std::string customerId;
    double interestRate;
    double overdraftLimit;
    std::string openDate;
    int failedAttempts;
    static const int MAX_FAILED_ATTEMPTS = 3;

public:
    // Default constructor added for compatibility with STL containers
    Account() 
        : accountNumber(""), pin(0), availableBalance(0.0), totalBalance(0.0),
          accountType(Type::Checking), accountStatus(Status::PendingApproval),
          customerId(""), interestRate(0.0), overdraftLimit(0.0),
          openDate(TransactionUtil::getCurrentTimestamp()), failedAttempts(0) {}
    
    Account(const std::string& accountNumber, int pin, 
            double availableBalance, double totalBalance,
            Type accountType = Type::Checking, 
            const std::string& customerId = "")
        : accountNumber(accountNumber), pin(pin),
          availableBalance(availableBalance), totalBalance(totalBalance),
          accountType(accountType), accountStatus(Status::Active),
          customerId(customerId), interestRate(0.0), overdraftLimit(0.0),
          openDate(TransactionUtil::getCurrentTimestamp()), failedAttempts(0) {}
    
    // Accessor methods
    std::string getAccountNumber() const { return accountNumber; }
    
    bool validatePIN(int userPIN) {
        if (accountStatus == Status::Frozen || accountStatus == Status::Closed) {
            throw SecurityException("Account is " + getStatusString() + " and cannot be accessed");
        }
        
        bool valid = (pin == userPIN);
        
        if (!valid) {
            failedAttempts++;
            if (failedAttempts >= MAX_FAILED_ATTEMPTS) {
                freezeAccount();
                throw SecurityException("Account frozen due to multiple failed PIN attempts");
            }
        } else {
            failedAttempts = 0; // Reset on successful validation
        }
        
        return valid;
    }
    
    double getAvailableBalance() const { 
        checkActive();
        return availableBalance; 
    }
    
    double getTotalBalance() const { 
        checkActive();
        return totalBalance; 
    }
    
    Status getStatus() const { return accountStatus; }
    
    std::string getStatusString() const {
        switch (accountStatus) {
            case Status::Active: return "Active";
            case Status::Frozen: return "Frozen";
            case Status::Closed: return "Closed";
            case Status::PendingApproval: return "Pending Approval";
            case Status::Overdrawn: return "Overdrawn";
            default: return "Unknown";
        }
    }
    
    Type getAccountType() const { return accountType; }
    
    std::string getTypeString() const {
        switch (accountType) {
            case Type::Checking: return "Checking";
            case Type::Savings: return "Savings";
            case Type::Investment: return "Investment";
            case Type::Credit: return "Credit";
            case Type::Loan: return "Loan";
            default: return "Unknown";
        }
    }
    
    std::string getCustomerId() const { return customerId; }
    double getInterestRate() const { return interestRate; }
    double getOverdraftLimit() const { return overdraftLimit; }
    std::string getOpenDate() const { return openDate; }
    
    // Transaction history
    const std::vector<TransactionRecord>& getTransactionHistory() const {
        return transactionHistory;
    }
    
    // Mutator methods
    void credit(double amount) {
        checkActive();
        
        if (amount <= 0) {
            throw InvalidInputException("Credit amount must be positive");
        }
        
        availableBalance += amount;
        totalBalance += amount;
        
        // Record the transaction
        TransactionRecord record("Deposit", amount, accountNumber);
        transactionHistory.push_back(record);
        
        // Check if account was overdrawn and is now positive
        if (accountStatus == Status::Overdrawn && availableBalance >= 0) {
            accountStatus = Status::Active;
        }
    }
    
    bool debit(double amount) {
        checkActive();
        
        if (amount <= 0) {
            throw InvalidInputException("Debit amount must be positive");
        }
        
        if (amount <= availableBalance + overdraftLimit) {
            availableBalance -= amount;
            totalBalance -= amount;
            
            // Record the transaction
            TransactionRecord record("Withdrawal", amount, accountNumber);
            transactionHistory.push_back(record);
            
            // Check if account is now overdrawn
            if (availableBalance < 0) {
                accountStatus = Status::Overdrawn;
            }
            
            return true;
        }
        
        throw InsufficientFundsException("Insufficient funds for withdrawal of " + 
                                      TransactionUtil::formatCurrency(amount));
    }
    
    void setPin(int newPin) {
        checkActive();
        pin = newPin;
        
        // Record the transaction
        TransactionRecord record("PIN Change", 0.0, accountNumber);
        transactionHistory.push_back(record);
    }
    
    void setInterestRate(double rate) {
        if (rate < 0) {
            throw InvalidInputException("Interest rate cannot be negative");
        }
        interestRate = rate;
    }
    
    void setOverdraftLimit(double limit) {
        if (limit < 0) {
            throw InvalidInputException("Overdraft limit cannot be negative");
        }
        overdraftLimit = limit;
    }
    
    void applyInterest() {
        if (accountType == Type::Savings || accountType == Type::Investment) {
            double interest = totalBalance * (interestRate / 100.0);
            credit(interest);
            
            TransactionRecord record("Interest Payment", interest, accountNumber);
            record.setDetails("Interest rate: " + std::to_string(interestRate) + "%");
            transactionHistory.push_back(record);
        }
    }
    
    void freezeAccount() {
        if (accountStatus != Status::Closed) {
            accountStatus = Status::Frozen;
            
            TransactionRecord record("Account Frozen", 0.0, accountNumber);
            transactionHistory.push_back(record);
        }
    }
    
    void unfreezeAccount() {
        if (accountStatus == Status::Frozen) {
            accountStatus = Status::Active;
            failedAttempts = 0;
            
            TransactionRecord record("Account Unfrozen", 0.0, accountNumber);
            transactionHistory.push_back(record);
        }
    }
    
    void closeAccount() {
        accountStatus = Status::Closed;
        
        TransactionRecord record("Account Closed", 0.0, accountNumber);
        transactionHistory.push_back(record);
    }
    
private:
    void checkActive() const {
        if (accountStatus == Status::Frozen) {
            throw SecurityException("Account is frozen");
        }
        if (accountStatus == Status::Closed) {
            throw SecurityException("Account is closed");
        }
    }
};

// Logger class for transaction and error logging
class Logger {
private:
    std::vector<std::string> logs;
    std::mutex logMutex;
    bool consoleOutput;
    bool fileOutput;
    std::string logFilePath;
    
public:
    enum class LogLevel {
        DEBUG,
        INFO,
        WARNING,
        ERROR,
        CRITICAL
    };
    
    Logger(bool consoleOutput = true, bool fileOutput = false, 
           const std::string& logFilePath = "atm_log.txt")
        : consoleOutput(consoleOutput), fileOutput(fileOutput), 
          logFilePath(logFilePath) {}
    
    void log(LogLevel level, const std::string& message) {
        std::string timestamp = TransactionUtil::getCurrentTimestamp();
        std::string levelStr;
        
        switch (level) {
            case LogLevel::DEBUG: levelStr = "DEBUG"; break;
            case LogLevel::INFO: levelStr = "INFO"; break;
            case LogLevel::WARNING: levelStr = "WARNING"; break;
            case LogLevel::ERROR: levelStr = "ERROR"; break;
            case LogLevel::CRITICAL: levelStr = "CRITICAL"; break;
        }
        
        std::string logEntry = timestamp + " [" + levelStr + "] " + message;
        
        // Thread-safe logging
        std::lock_guard<std::mutex> lock(logMutex);
        
        logs.push_back(logEntry);
        
        if (consoleOutput) {
            std::cout << logEntry << std::endl;
        }
        
        if (fileOutput) {
            try {
                std::ofstream logFile(logFilePath, std::ios::app);
                if (logFile.is_open()) {
                    logFile << logEntry << std::endl;
                    logFile.close();
                }
            } catch (const std::exception& e) {
                std::cerr << "Failed to write to log file: " << e.what() << std::endl;
            }
        }
    }
    
    void debug(const std::string& message) {
        log(LogLevel::DEBUG, message);
    }
    
    void info(const std::string& message) {
        log(LogLevel::INFO, message);
    }
    
    void warning(const std::string& message) {
        log(LogLevel::WARNING, message);
    }
    
    void error(const std::string& message) {
        log(LogLevel::ERROR, message);
    }
    
    void critical(const std::string& message) {
        log(LogLevel::CRITICAL, message);
    }
    
    std::vector<std::string> getRecentLogs(int count = 10) const {
        // Use mutable keyword workaround for const method with mutex
        std::vector<std::string> result;
        
        {
            // Create a local copy for thread safety
            std::vector<std::string> localLogs;
            
            // Create a non-const reference to a mutable mutex by casting away const
            std::lock_guard<std::mutex> lock(*const_cast<std::mutex*>(&logMutex));
            
            if (logs.empty()) {
                return result;
            }
            
            // Copy the logs we need
            localLogs = logs;
        }
        
        // Process outside the lock
        if (!logs.empty()) {
            int actualCount = std::min(static_cast<int>(logs.size()), count);
            auto start = logs.end() - actualCount;
            result.assign(start, logs.end());
        }
        
        return result;
    }
    
    void clearLogs() {
        std::lock_guard<std::mutex> lock(logMutex);
        logs.clear();
    }
};

// Security Manager to handle security-related operations
class SecurityManager {
private:
    int maxLoginAttempts;
    int loginCooldownSeconds;
    std::map<std::string, int> failedLoginAttempts;
    std::map<std::string, std::time_t> lockedAccounts;
    Logger& logger;
    
public:
    SecurityManager(Logger& logger, int maxAttempts = 3, int cooldownSeconds = 300)
        : maxLoginAttempts(maxAttempts), loginCooldownSeconds(cooldownSeconds), logger(logger) {}
    
    bool checkLoginAttempt(const std::string& accountId) {
        // Check if account is locked
        auto lockedIt = lockedAccounts.find(accountId);
        if (lockedIt != lockedAccounts.end()) {
            std::time_t now = std::time(nullptr);
            int elapsedTime = static_cast<int>(now - lockedIt->second);
            
            if (elapsedTime < loginCooldownSeconds) {
                int remainingTime = loginCooldownSeconds - elapsedTime;
                logger.warning("Account " + accountId + " is locked. "
                             + std::to_string(remainingTime) + " seconds remaining.");
                return false;
            } else {
                // Cooldown period has passed, remove from locked accounts
                lockedAccounts.erase(lockedIt);
                failedLoginAttempts[accountId] = 0;
            }
        }
        
        return true;
    }
    
    void recordLoginSuccess(const std::string& accountId) {
        // Reset failed attempts on successful login
        failedLoginAttempts[accountId] = 0;
        logger.info("Successful login for account " + accountId);
    }
    
    bool recordLoginFailure(const std::string& accountId) {
        // Increment failed attempts
        failedLoginAttempts[accountId]++;
        
        logger.warning("Failed login attempt for account " + accountId + 
                     " (Attempt " + std::to_string(failedLoginAttempts[accountId]) + 
                     " of " + std::to_string(maxLoginAttempts) + ")");
        
        // Check if account should be locked
        if (failedLoginAttempts[accountId] >= maxLoginAttempts) {
            lockedAccounts[accountId] = std::time(nullptr);
            logger.error("Account " + accountId + " locked due to too many failed login attempts");
            return false;
        }
        
        return true;
    }
    
    void unlockAccount(const std::string& accountId) {
        auto it = lockedAccounts.find(accountId);
        if (it != lockedAccounts.end()) {
            lockedAccounts.erase(it);
            failedLoginAttempts[accountId] = 0;
            logger.info("Account " + accountId + " has been manually unlocked");
        }
    }
    
    std::vector<std::string> getLockedAccounts() const {
        std::vector<std::string> result;
        for (const auto& pair : lockedAccounts) {
            result.push_back(pair.first);
        }
        return result;
    }
};

// Enhanced Bank class with user management and transaction history
class Bank {
private:
    std::map<std::string, Account> accounts;
    std::map<std::string, std::shared_ptr<User>> users;
    std::vector<TransactionRecord> globalTransactionHistory;
    Logger logger;
    SecurityManager securityManager;
    std::mutex bankMutex;
    
public:
    Bank() : logger(true, true), securityManager(logger) {
        // Initialize with some sample accounts and users for testing
        initializeSampleData();
    }
    
    // Authentication methods
    bool authenticateUser(const std::string& accountNumber, int pin) {
        std::lock_guard<std::mutex> lock(bankMutex);
        
        // Check with security manager if account is locked
        if (!securityManager.checkLoginAttempt(accountNumber)) {
            return false;
        }
        
        auto it = accounts.find(accountNumber);
        if (it != accounts.end()) {
            try {
                bool authenticated = it->second.validatePIN(pin);
                
                if (authenticated) {
                    securityManager.recordLoginSuccess(accountNumber);
                    logger.info("User authenticated for account " + accountNumber);
                    return true;
                } else {
                    securityManager.recordLoginFailure(accountNumber);
                    logger.warning("Failed PIN validation for account " + accountNumber);
                    return false;
                }
            } catch (const SecurityException& e) {
                logger.error("Security exception during authentication: " + std::string(e.what()));
                return false;
            }
        }
        
        logger.warning("Authentication attempt for non-existent account: " + accountNumber);
        return false;
    }
    
    bool authenticateAdmin(const std::string& username, const std::string& password) {
        for (const auto& pair : users) {
            auto user = pair.second;
            if (user->getIsAdmin() && user->getUsername() == username && user->checkPassword(password)) {
                user->updateLastLogin();
                logger.info("Admin user authenticated: " + username);
                return true;
            }
        }
        
        logger.warning("Failed admin authentication attempt for username: " + username);
        return false;
    }
    
    // Account management
    Account* getAccount(const std::string& accountNumber) {
        std::lock_guard<std::mutex> lock(bankMutex);
        
        auto it = accounts.find(accountNumber);
        if (it != accounts.end()) {
            logger.debug("Retrieved account: " + accountNumber);
            return &(it->second);
        }
        
        logger.warning("Attempted to retrieve non-existent account: " + accountNumber);
        return nullptr;
    }
    
    bool createAccount(const std::string& accountNumber, int pin, double initialBalance,
                     Account::Type accountType, const std::string& customerId) {
        std::lock_guard<std::mutex> lock(bankMutex);
        
        if (accounts.find(accountNumber) != accounts.end()) {
            logger.warning("Attempted to create duplicate account: " + accountNumber);
            return false;
        }
        
        accounts.insert({accountNumber, Account(accountNumber, pin, initialBalance, 
                                               initialBalance, accountType, customerId)});
        
        // If customer ID is provided, link account to customer
        if (!customerId.empty()) {
            auto userIt = users.find(customerId);
            if (userIt != users.end()) {
                auto customer = std::dynamic_pointer_cast<Customer>(userIt->second);
                if (customer) {
                    customer->addAccount(accountNumber);
                }
            }
        }
        
        TransactionRecord record("Account Creation", initialBalance, accountNumber);
        globalTransactionHistory.push_back(record);
        
        logger.info("Created new account: " + accountNumber + 
                   " (Type: " + accounts[accountNumber].getTypeString() + 
                   ", Initial Balance: " + TransactionUtil::formatCurrency(initialBalance) + ")");
        
        return true;
    }
    
    bool closeAccount(const std::string& accountNumber) {
        std::lock_guard<std::mutex> lock(bankMutex);
        
        auto it = accounts.find(accountNumber);
        if (it != accounts.end()) {
            it->second.closeAccount();
            
            // Remove account from customer's account list
            std::string customerId = it->second.getCustomerId();
            if (!customerId.empty()) {
                auto userIt = users.find(customerId);
                if (userIt != users.end()) {
                    auto customer = std::dynamic_pointer_cast<Customer>(userIt->second);
                    if (customer) {
                        customer->removeAccount(accountNumber);
                    }
                }
            }
            
            TransactionRecord record("Account Closure", 0.0, accountNumber);
            globalTransactionHistory.push_back(record);
            
            logger.info("Closed account: " + accountNumber);
            return true;
        }
        
        logger.warning("Attempted to close non-existent account: " + accountNumber);
        return false;
    }
    
    bool freezeAccount(const std::string& accountNumber) {
        std::lock_guard<std::mutex> lock(bankMutex);
        
        auto it = accounts.find(accountNumber);
        if (it != accounts.end()) {
            it->second.freezeAccount();
            
            TransactionRecord record("Account Freeze", 0.0, accountNumber);
            globalTransactionHistory.push_back(record);
            
            logger.info("Froze account: " + accountNumber);
            return true;
        }
        
        logger.warning("Attempted to freeze non-existent account: " + accountNumber);
        return false;
    }
    
    bool unfreezeAccount(const std::string& accountNumber) {
        std::lock_guard<std::mutex> lock(bankMutex);
        
        auto it = accounts.find(accountNumber);
        if (it != accounts.end()) {
            it->second.unfreezeAccount();
            securityManager.unlockAccount(accountNumber);
            
            TransactionRecord record("Account Unfreeze", 0.0, accountNumber);
            globalTransactionHistory.push_back(record);
            
            logger.info("Unfroze account: " + accountNumber);
            return true;
        }
        
        logger.warning("Attempted to unfreeze non-existent account: " + accountNumber);
        return false;
    }
    
    // User management
    bool createUser(const std::string& userId, const std::string& username, 
                  const std::string& password, bool isAdmin = false,
                  const std::string& employeeId = "") {
        std::lock_guard<std::mutex> lock(bankMutex);
        
        // Check if user ID already exists
        if (users.find(userId) != users.end()) {
            logger.warning("Attempted to create duplicate user: " + userId);
            return false;
        }
        
        // Check if username is already taken
        for (const auto& pair : users) {
            if (pair.second->getUsername() == username) {
                logger.warning("Attempted to create user with duplicate username: " + username);
                return false;
            }
        }
        
        if (isAdmin) {
            // Create administrator
            if (employeeId.empty()) {
                logger.warning("Attempted to create admin without employee ID");
                return false;
            }
            
            users[userId] = std::make_shared<Administrator>(
                userId, username, password, employeeId
            );
            
            logger.info("Created new administrator: " + username + " (ID: " + userId + ")");
        } else {
            // Create customer
            users[userId] = std::make_shared<Customer>(userId, username, password);
            logger.info("Created new customer: " + username + " (ID: " + userId + ")");
        }
        
        return true;
    }
    
    std::shared_ptr<User> getUser(const std::string& userId) {
        std::lock_guard<std::mutex> lock(bankMutex);
        
        auto it = users.find(userId);
        if (it != users.end()) {
            return it->second;
        }
        
        return nullptr;
    }
    
    std::shared_ptr<User> getUserByUsername(const std::string& username) {
        std::lock_guard<std::mutex> lock(bankMutex);
        
        for (const auto& pair : users) {
            if (pair.second->getUsername() == username) {
                return pair.second;
            }
        }
        
        return nullptr;
    }
    
    bool deactivateUser(const std::string& userId) {
        std::lock_guard<std::mutex> lock(bankMutex);
        
        auto it = users.find(userId);
        if (it != users.end()) {
            it->second->setActive(false);
            logger.info("Deactivated user: " + userId);
            return true;
        }
        
        logger.warning("Attempted to deactivate non-existent user: " + userId);
        return false;
    }
    
    // Transaction methods
    bool transferFunds(const std::string& sourceAccountNumber, 
                      const std::string& targetAccountNumber, 
                      double amount) {
        std::lock_guard<std::mutex> lock(bankMutex);
        
        auto sourceIt = accounts.find(sourceAccountNumber);
        auto targetIt = accounts.find(targetAccountNumber);
        
        if (sourceIt == accounts.end() || targetIt == accounts.end()) {
            logger.warning("Transfer attempted with invalid account(s): " + 
                         sourceAccountNumber + " -> " + targetAccountNumber);
            return false;
        }
        
        try {
            // Debit source account
            if (sourceIt->second.debit(amount)) {
                // Credit target account
                targetIt->second.credit(amount);
                
                // Record the transaction
                TransactionRecord record("Transfer", amount, sourceAccountNumber);
                record.setDetails("To account: " + targetAccountNumber);
                globalTransactionHistory.push_back(record);
                
                logger.info("Transfer completed: " + TransactionUtil::formatCurrency(amount) + 
                          " from " + sourceAccountNumber + " to " + targetAccountNumber);
                
                return true;
            }
        } catch (const InsufficientFundsException& e) {
            logger.warning("Transfer failed due to insufficient funds: " + std::string(e.what()));
        } catch (const std::exception& e) {
            logger.error("Transfer failed with exception: " + std::string(e.what()));
        }
        
        return false;
    }
    
    // Information retrieval methods
    std::vector<std::string> getAccountNumbers() const {
        std::vector<std::string> result;
        for (const auto& pair : accounts) {
            result.push_back(pair.first);
        }
        return result;
    }
    
    std::vector<std::string> getUsernames() const {
        std::vector<std::string> result;
        for (const auto& pair : users) {
            result.push_back(pair.second->getUsername());
        }
        return result;
    }
    
    const std::vector<TransactionRecord>& getGlobalTransactionHistory() const {
        return globalTransactionHistory;
    }
    
    // Utility methods
    void applyInterestToAllSavingsAccounts(double interestRate = -1.0) {
        std::lock_guard<std::mutex> lock(bankMutex);
        
        for (auto& pair : accounts) {
            Account& account = pair.second;
            
            if (account.getAccountType() == Account::Type::Savings ||
                account.getAccountType() == Account::Type::Investment) {
                
                if (interestRate >= 0.0) {
                    account.setInterestRate(interestRate);
                }
                
                account.applyInterest();
                logger.info("Applied interest to account " + account.getAccountNumber() + 
                          " at rate " + std::to_string(account.getInterestRate()) + "%");
            }
        }
    }
    
    Logger& getLogger() {
        return logger;
    }
    
    SecurityManager& getSecurityManager() {
        return securityManager;
    }
    
private:
    void initializeSampleData() {
        // Create sample users
        createUser("C001", "alice", "pass123", false);
        createUser("C002", "bob", "pass456", false);
        createUser("C003", "charlie", "pass789", false);
        createUser("A001", "admin", "admin123", true, "EMP001");
        
        // Create sample accounts
        createAccount("12345", 1234, 1000.0, Account::Type::Checking, "C001");
        createAccount("23456", 2345, 2000.0, Account::Type::Savings, "C002");
        createAccount("34567", 3456, 3000.0, Account::Type::Investment, "C003");
        
        // Set interest rates for appropriate accounts
        accounts["23456"].setInterestRate(2.5);  // 2.5% for savings
        accounts["34567"].setInterestRate(4.0);  // 4.0% for investment
        
        // Set overdraft limits
        accounts["12345"].setOverdraftLimit(500.0);
        
        logger.info("Bank initialized with sample data");
    }
};

// Account Manager class
class AccountManager {
private:
    Bank& bank;
    Logger& logger;
    
public:
    AccountManager(Bank& bank) : bank(bank), logger(bank.getLogger()) {}
    
    bool createAccount(const std::string& accountNumber, int pin, double initialBalance,
                     Account::Type accountType, const std::string& customerId) {
        return bank.createAccount(accountNumber, pin, initialBalance, accountType, customerId);
    }
    
    bool closeAccount(const std::string& accountNumber) {
        return bank.closeAccount(accountNumber);
    }
    
    bool freezeAccount(const std::string& accountNumber) {
        return bank.freezeAccount(accountNumber);
    }
    
    bool unfreezeAccount(const std::string& accountNumber) {
        return bank.unfreezeAccount(accountNumber);
    }
    
    bool setAccountPin(const std::string& accountNumber, int newPin) {
        Account* account = bank.getAccount(accountNumber);
        if (account) {
            try {
                account->setPin(newPin);
                logger.info("PIN changed for account: " + accountNumber);
                return true;
            } catch (const std::exception& e) {
                logger.error("Failed to change PIN: " + std::string(e.what()));
            }
        }
        return false;
    }
    
    bool setOverdraftLimit(const std::string& accountNumber, double limit) {
        Account* account = bank.getAccount(accountNumber);
        if (account) {
            try {
                account->setOverdraftLimit(limit);
                logger.info("Overdraft limit set to " + TransactionUtil::formatCurrency(limit) + 
                          " for account: " + accountNumber);
                return true;
            } catch (const std::exception& e) {
                logger.error("Failed to set overdraft limit: " + std::string(e.what()));
            }
        }
        return false;
    }
    
    bool setInterestRate(const std::string& accountNumber, double rate) {
        Account* account = bank.getAccount(accountNumber);
        if (account) {
            try {
                account->setInterestRate(rate);
                logger.info("Interest rate set to " + std::to_string(rate) + "% for account: " + 
                          accountNumber);
                return true;
            } catch (const std::exception& e) {
                logger.error("Failed to set interest rate: " + std::string(e.what()));
            }
        }
        return false;
    }
    
    bool applyInterest(const std::string& accountNumber) {
        Account* account = bank.getAccount(accountNumber);
        if (account) {
            try {
                account->applyInterest();
                logger.info("Applied interest to account: " + accountNumber);
                return true;
            } catch (const std::exception& e) {
                logger.error("Failed to apply interest: " + std::string(e.what()));
            }
        }
        return false;
    }
    
    std::vector<std::string> getAccountsWithStatus(Account::Status status) {
        std::vector<std::string> result;
        for (const std::string& accNumber : bank.getAccountNumbers()) {
            Account* account = bank.getAccount(accNumber);
            if (account && account->getStatus() == status) {
                result.push_back(accNumber);
            }
        }
        return result;
    }
    
    std::vector<std::string> getAccountsOfType(Account::Type type) {
        std::vector<std::string> result;
        for (const std::string& accNumber : bank.getAccountNumbers()) {
            Account* account = bank.getAccount(accNumber);
            if (account && account->getAccountType() == type) {
                result.push_back(accNumber);
            }
        }
        return result;
    }
    
    std::vector<std::string> getCustomerAccounts(const std::string& customerId) {
        std::vector<std::string> result;
        auto user = bank.getUser(customerId);
        auto customer = std::dynamic_pointer_cast<Customer>(user);
        if (customer) {
            return customer->getAccounts();
        }
        return result;
    }
};

// Enhanced abstract Transaction base class
class Transaction {
protected:
    Account* account;             // Account affected by this transaction
    Screen& screen;               // Reference to ATM's screen
    Keypad& keypad;               // Reference to ATM's keypad
    double amount;                // Amount involved in transaction
    std::string transactionId;    // Unique transaction identifier
    std::string timestamp;        // Transaction time
    std::string status;           // Transaction status
    
public:
    Transaction(Account* account, Screen& screen, Keypad& keypad)
        : account(account), screen(screen), keypad(keypad), 
          amount(0.0), transactionId(TransactionUtil::generateTransactionID()),
          timestamp(TransactionUtil::getCurrentTimestamp()), status("Pending") {}
    
    virtual ~Transaction() = default;
    
    // Pure virtual function making Transaction an abstract class
    virtual void execute() = 0;
    
    // Common methods for all transaction types
    virtual std::string getReceiptText() const {
        std::stringstream receipt;
        receipt << "Transaction ID: " << transactionId << "\n"
                << "Date/Time: " << timestamp << "\n"
                << "Account: " << (account ? account->getAccountNumber() : "Unknown") << "\n"
                << "Status: " << status;
        
        if (amount > 0) {
            receipt << "\nAmount: " << TransactionUtil::formatCurrency(amount);
        }
        
        return receipt.str();
    }
    
    virtual bool cancel() {
        if (status == "Pending") {
            status = "Cancelled";
            return true;
        }
        return false;
    }
    
    // Getter methods
    std::string getTransactionId() const { return transactionId; }
    std::string getTimestamp() const { return timestamp; }
    std::string getStatus() const { return status; }
    double getAmount() const { return amount; }
    
protected:
    void setStatus(const std::string& newStatus) {
        status = newStatus;
    }
    
    void validateAccountActive() const {
        if (!account) {
            throw ATMException("No account associated with this transaction");
        }
    }
};

// BalanceInquiry transaction derived from Transaction
class BalanceInquiry : public Transaction {
public:
    BalanceInquiry(Account* account, Screen& screen, Keypad& keypad)
        : Transaction(account, screen, keypad) {}
        
    void execute() override {
        // Get the available and total balances
        double availableBalance = account->getAvailableBalance();
        double totalBalance = account->getTotalBalance();
        
        // Display the balance information
        screen.displayMessageLine("\nBalance Information:");
        screen.display(" - Available balance: ");
        screen.displayDollarAmount(availableBalance);
        screen.display(" - Total balance: ");
        screen.displayDollarAmount(totalBalance);
        screen.displayMessageLine("");
    }
};

// Withdrawal transaction derived from Transaction
class Withdrawal : public Transaction {
private:
    CashDispenser& cashDispenser;
    double amount;
    
    // Array of amounts to correspond to the numbers users will press
    const static int AMOUNTS[6];
    
    // Get the withdrawal amount from user
    double promptForAmount() {
        int selection = 0;
        
        // Display the withdrawal menu
        screen.displayMessageLine("\nWithdrawal options:");
        screen.displayMessageLine("1 - $20");
        screen.displayMessageLine("2 - $40");
        screen.displayMessageLine("3 - $60");
        screen.displayMessageLine("4 - $100");
        screen.displayMessageLine("5 - $200");
        screen.displayMessageLine("6 - Cancel transaction");
        screen.display("Choose a withdrawal option (1-6): ");
        
        // Get user input
        int input = keypad.getInput();
        
        // Determine how to proceed based on the input value
        switch (input) {
            case 1: // $20
            case 2: // $40
            case 3: // $60
            case 4: // $100
            case 5: // $200
                return AMOUNTS[input - 1]; // Return selected amount
            case 6: // Cancel
                return 0;
            default: // Invalid selection
                screen.displayMessageLine("Invalid selection. Canceling transaction...");
                return 0;
        }
    }
    
    // Determine whether the dispenser has enough cash
    bool cashDispenseAvailable(double amount) {
        // Attempt to dispense cash
        if (!cashDispenser.isSufficientCashAvailable(amount)) {
            screen.displayMessageLine("\nInsufficient cash available in the ATM.");
            screen.displayMessageLine("Please choose a smaller amount.");
            return false;
        }
        return true;
    }

public:
    Withdrawal(Account* account, Screen& screen, 
               Keypad& keypad, CashDispenser& cashDispenser)
        : Transaction(account, screen, keypad), 
          cashDispenser(cashDispenser), amount(0.0) {}
        
    void execute() override {
        bool cashDispensed = false;
        
        // Loop until cash is dispensed or user cancels
        do {
            // Obtain the withdrawal amount from the user
            amount = promptForAmount();
            
            // Check whether the user canceled or chose an amount
            if (amount == 0) {
                screen.displayMessageLine("\nCanceling transaction...");
                return;
            }
            
            // Check if enough cash is available
            if (!cashDispenseAvailable(amount))
                continue;
                
            // Check whether the account has enough money
            if (amount <= account->getAvailableBalance()) {
                // Update the account involved
                if (account->debit(amount)) {
                    cashDispenser.dispenseCash(amount);
                    cashDispensed = true;
                    
                    // Instruct user to take cash
                    screen.displayMessageLine("\nPlease take your cash from the cash dispenser.");
                }
            } else {
                screen.displayMessageLine("\nInsufficient funds in your account.");
                screen.displayMessageLine("Please choose a smaller amount.");
            }
        } while (!cashDispensed);
    }
};

// Initialize static constant array
const int Withdrawal::AMOUNTS[6] = {20, 40, 60, 100, 200, 0};

// Transfer Transaction - allows transferring money between accounts
class TransferTransaction : public Transaction {
private:
    Bank& bank;
    std::string targetAccountNumber;
    
    bool promptForTargetAccount() {
        screen.display("\nPlease enter the account number to transfer to: ");
        targetAccountNumber = keypad.getStringInput();
        
        // Check if target account exists
        Account* targetAccount = bank.getAccount(targetAccountNumber);
        if (!targetAccount) {
            screen.displayMessageLine("\nTarget account does not exist.");
            return false;
        }
        
        // Check if trying to transfer to self
        if (targetAccountNumber == account->getAccountNumber()) {
            screen.displayMessageLine("\nCannot transfer to the same account.");
            return false;
        }
        
        return true;
    }
    
    double promptForAmount() {
        screen.display("\nPlease enter the amount to transfer (in dollars): $");
        double inputAmount = -1;
        
        try {
            int input = keypad.getInput();
            if (input <= 0) {
                screen.displayMessageLine("\nAmount must be positive.");
                return -1;
            }
            inputAmount = static_cast<double>(input);
        } catch (const InvalidInputException&) {
            screen.displayMessageLine("\nInvalid input. Please enter a numeric amount.");
            return -1;
        }
        
        return inputAmount;
    }
    
public:
    TransferTransaction(Account* account, Screen& screen, Keypad& keypad, Bank& bank)
        : Transaction(account, screen, keypad), 
          bank(bank), targetAccountNumber("") {}
    
    void execute() override {
        validateAccountActive();
        
        // Get target account
        if (!promptForTargetAccount()) {
            setStatus("Failed");
            return;
        }
        
        // Get transfer amount
        amount = promptForAmount();
        if (amount <= 0) {
            screen.displayMessageLine("\nCanceling transaction...");
            setStatus("Cancelled");
            return;
        }
        
        // Check available balance
        if (amount > account->getAvailableBalance()) {
            screen.displayMessageLine("\nInsufficient funds for transfer of $" 
                                     + std::to_string(amount));
            setStatus("Failed - Insufficient Funds");
            return;
        }
        
        // Perform transfer
        if (bank.transferFunds(account->getAccountNumber(), targetAccountNumber, amount)) {
            screen.displayMessageLine("\nTransfer successful.");
            screen.displayMessageLine("Amount: " + TransactionUtil::formatCurrency(amount));
            screen.displayMessageLine("To account: " + targetAccountNumber);
            
            setStatus("Completed");
        } else {
            screen.displayMessageLine("\nTransfer failed. Please try again later.");
            setStatus("Failed");
        }
    }
    
    std::string getReceiptText() const override {
        std::stringstream receipt;
        receipt << Transaction::getReceiptText() << "\n"
                << "Type: Transfer\n";
        
        if (status == "Completed" || status == "Failed - Insufficient Funds") {
            receipt << "To Account: " << targetAccountNumber << "\n";
        }
        
        return receipt.str();
    }
};

// Bill Payment Transaction - allows paying bills to registered payees
class BillPaymentTransaction : public Transaction {
private:
    // In a real system, these would be retrieved from a database
    struct Payee {
        std::string id;
        std::string name;
        std::string accountNumber;
    };
    
    std::vector<Payee> payees;
    Payee selectedPayee;
    
    void initializePayees() {
        // Sample payees for demonstration
        payees.push_back({"P001", "Electric Company", "EL98765"});
        payees.push_back({"P002", "Water Utility", "WT43210"});
        payees.push_back({"P003", "Phone Company", "PH24680"});
        payees.push_back({"P004", "Internet Provider", "IN13579"});
        payees.push_back({"P005", "Credit Card Company", "CC55555"});
    }
    
    bool selectPayee() {
        screen.displayMessageLine("\nAvailable Payees:");
        
        for (size_t i = 0; i < payees.size(); i++) {
            screen.displayMessageLine(std::to_string(i+1) + " - " + payees[i].name);
        }
        
        screen.displayMessageLine(std::to_string(payees.size()+1) + " - Cancel");
        screen.display("\nSelect a payee (1-" + std::to_string(payees.size()+1) + "): ");
        
        int selection = keypad.getInput();
        
        if (selection < 1 || selection > static_cast<int>(payees.size()+1)) {
            screen.displayMessageLine("\nInvalid selection.");
            return false;
        }
        
        if (selection == static_cast<int>(payees.size()+1)) {
            // User chose to cancel
            return false;
        }
        
        selectedPayee = payees[selection-1];
        return true;
    }
    
    double promptForAmount() {
        screen.display("\nPlease enter the payment amount (in dollars): $");
        double inputAmount = -1;
        
        try {
            int input = keypad.getInput();
            if (input <= 0) {
                screen.displayMessageLine("\nAmount must be positive.");
                return -1;
            }
            inputAmount = static_cast<double>(input);
        } catch (const InvalidInputException&) {
            screen.displayMessageLine("\nInvalid input. Please enter a numeric amount.");
            return -1;
        }
        
        return inputAmount;
    }
    
public:
    BillPaymentTransaction(Account* account, Screen& screen, Keypad& keypad)
        : Transaction(account, screen, keypad) {
        initializePayees();
    }
    
    void execute() override {
        validateAccountActive();
        
        // Select payee
        if (!selectPayee()) {
            screen.displayMessageLine("\nCanceling transaction...");
            setStatus("Cancelled");
            return;
        }
        
        // Get payment amount
        amount = promptForAmount();
        if (amount <= 0) {
            screen.displayMessageLine("\nCanceling transaction...");
            setStatus("Cancelled");
            return;
        }
        
        // Check available balance
        if (amount > account->getAvailableBalance()) {
            screen.displayMessageLine("\nInsufficient funds for bill payment of $" 
                                     + std::to_string(amount));
            setStatus("Failed - Insufficient Funds");
            return;
        }
        
        // Process payment
        try {
            // Debit the account
            if (account->debit(amount)) {
                screen.displayMessageLine("\nBill payment successful.");
                screen.displayMessageLine("Payee: " + selectedPayee.name);
                screen.displayMessageLine("Amount: " + TransactionUtil::formatCurrency(amount));
                
                // In a real system, we would send the payment to the payee here
                
                setStatus("Completed");
            } else {
                screen.displayMessageLine("\nPayment failed. Please try again later.");
                setStatus("Failed");
            }
        } catch (const std::exception& e) {
            screen.displayMessageLine("\nError processing payment: " + std::string(e.what()));
            setStatus("Failed");
        }
    }
    
    std::string getReceiptText() const override {
        std::stringstream receipt;
        receipt << Transaction::getReceiptText() << "\n"
                << "Type: Bill Payment\n";
        
        if (status == "Completed" || status == "Failed - Insufficient Funds") {
            receipt << "Payee: " << selectedPayee.name << "\n"
                    << "Payee Account: " << selectedPayee.accountNumber;
        }
        
        return receipt.str();
    }
};

// Change PIN Transaction - allows user to change their PIN
class ChangePINTransaction : public Transaction {
private:
    int newPIN;
    
    bool promptForNewPIN() {
        screen.displayMessageLine("\nPIN Change:");
        screen.display("Enter your new PIN (4-6 digits): ");
        
        std::string pinStr;
        try {
            pinStr = keypad.getSecurePin();
        } catch (const InvalidInputException& e) {
            screen.displayMessageLine("\nInvalid PIN format: " + std::string(e.what()));
            return false;
        }
        
        // Convert string to integer
        try {
            newPIN = std::stoi(pinStr);
        } catch (const std::exception&) {
            screen.displayMessageLine("\nInvalid PIN format. Must be numeric.");
            return false;
        }
        
        // Confirm PIN
        screen.display("Confirm your new PIN: ");
        
        std::string confirmPinStr;
        try {
            confirmPinStr = keypad.getSecurePin();
        } catch (const InvalidInputException&) {
            screen.displayMessageLine("\nInvalid PIN format.");
            return false;
        }
        
        int confirmPIN = std::stoi(confirmPinStr);
        
        if (newPIN != confirmPIN) {
            screen.displayMessageLine("\nPINs do not match.");
            return false;
        }
        
        return true;
    }
    
public:
    ChangePINTransaction(Account* account, Screen& screen, Keypad& keypad)
        : Transaction(account, screen, keypad), newPIN(0) {}
    
    void execute() override {
        validateAccountActive();
        
        // Get and validate new PIN
        if (!promptForNewPIN()) {
            screen.displayMessageLine("\nPIN change canceled.");
            setStatus("Cancelled");
            return;
        }
        
        // Change PIN
        try {
            account->setPin(newPIN);
            screen.displayMessageLine("\nPIN successfully changed.");
            setStatus("Completed");
        } catch (const std::exception& e) {
            screen.displayMessageLine("\nError changing PIN: " + std::string(e.what()));
            setStatus("Failed");
        }
    }
    
    std::string getReceiptText() const override {
        std::stringstream receipt;
        receipt << Transaction::getReceiptText() << "\n"
                << "Type: PIN Change\n";
        
        return receipt.str();
    }
};

// Deposit transaction derived from Transaction
class Deposit : public Transaction {
private:
    double amount;
    
    double promptForDepositAmount() {
        screen.display("\nPlease enter a deposit amount in CENTS (or 0 to cancel): ");
        int input = keypad.getInput();
        
        // Convert amount from cents to dollars
        if (input > 0) {
            return static_cast<double>(input) / 100;
        } else {
            return 0;
        }
    }
    
public:
    Deposit(Account* account, Screen& screen, Keypad& keypad)
        : Transaction(account, screen, keypad), amount(0.0) {}
        
    void execute() override {
        amount = promptForDepositAmount();
        
        // Check whether user canceled the transaction
        if (amount == 0) {
            screen.displayMessageLine("\nCanceling transaction...");
            return;
        }
        
        // Simulate envelope deposit
        screen.displayMessageLine("\nPlease insert a deposit envelope containing:");
        screen.displayDollarAmount(amount);
        screen.displayMessageLine("\nYour envelope has been received.");
        screen.displayMessageLine("NOTE: The money deposited will not be available until we");
        screen.displayMessageLine("verify the amount of any enclosed cash and your checks clear.");
        
        // Credit the account to reflect the deposit
        account->credit(amount);
    }
};

// Admin Interface class for administrative operations
class AdminInterface {
private:
    Screen& screen;
    Keypad& keypad;
    Bank& bank;
    AccountManager accountManager;
    std::shared_ptr<Administrator> currentAdmin;
    
    // Utility functions
    void displayAdminMenu() {
        screen.displayMessageLine("\nAdmin Menu:");
        screen.displayMessageLine("1 - View All Accounts");
        screen.displayMessageLine("2 - Account Management");
        screen.displayMessageLine("3 - User Management");
        screen.displayMessageLine("4 - System Maintenance");
        screen.displayMessageLine("5 - View Transaction Logs");
        screen.displayMessageLine("6 - Exit Admin Mode");
        screen.display("Enter a choice: ");
    }
    
    void displayAccountManagementMenu() {
        screen.displayMessageLine("\nAccount Management:");
        screen.displayMessageLine("1 - Create New Account");
        screen.displayMessageLine("2 - Modify Account");
        screen.displayMessageLine("3 - Close Account");
        screen.displayMessageLine("4 - Freeze/Unfreeze Account");
        screen.displayMessageLine("5 - View Account Details");
        screen.displayMessageLine("6 - Back to Admin Menu");
        screen.display("Enter a choice: ");
    }
    
    void displayUserManagementMenu() {
        screen.displayMessageLine("\nUser Management:");
        screen.displayMessageLine("1 - Create New User");
        screen.displayMessageLine("2 - Modify User");
        screen.displayMessageLine("3 - Deactivate User");
        screen.displayMessageLine("4 - Reset User Password");
        screen.displayMessageLine("5 - View User Details");
        screen.displayMessageLine("6 - Back to Admin Menu");
        screen.display("Enter a choice: ");
    }
    
    void displaySystemMaintenanceMenu() {
        screen.displayMessageLine("\nSystem Maintenance:");
        screen.displayMessageLine("1 - Apply Interest to Savings Accounts");
        screen.displayMessageLine("2 - Refill Cash Dispenser");
        screen.displayMessageLine("3 - Restart ATM System");
        screen.displayMessageLine("4 - View System Status");
        screen.displayMessageLine("5 - Clear Logs");
        screen.displayMessageLine("6 - Back to Admin Menu");
        screen.display("Enter a choice: ");
    }
    
    void viewAllAccounts() {
        auto accountNumbers = bank.getAccountNumbers();
        
        if (accountNumbers.empty()) {
            screen.displayMessageLine("\nNo accounts found in the system.");
            return;
        }
        
        screen.displayMessageLine("\nAll Accounts:");
        screen.displayMessageLine("----------------------------------------");
        screen.displayMessageLine("| Account # | Type     | Status    | Balance  |");
        screen.displayMessageLine("----------------------------------------");
        
        for (const auto& accNum : accountNumbers) {
            Account* account = bank.getAccount(accNum);
            if (account) {
                std::stringstream line;
                line << "| " << std::left << std::setw(10) << accNum 
                     << "| " << std::left << std::setw(9) << account->getTypeString()
                     << "| " << std::left << std::setw(10) << account->getStatusString()
                     << "| $" << std::right << std::setw(7) << std::fixed << std::setprecision(2) 
                     << account->getTotalBalance() << " |";
                screen.displayMessageLine(line.str());
            }
        }
        
        screen.displayMessageLine("----------------------------------------");
        screen.displayMessageLine("Total accounts: " + std::to_string(accountNumbers.size()));
    }
    
    void createNewAccount() {
        screen.displayMessageLine("\nCreate New Account:");
        
        // Get new account details
        screen.display("Enter new account number: ");
        std::string accountNumber = keypad.getStringInput();
        
        // Check if account already exists
        if (bank.getAccount(accountNumber)) {
            screen.displayMessageLine("Account number already exists. Please try again.");
            return;
        }
        
        screen.display("Enter PIN (4-6 digits): ");
        int pin;
        try {
            std::string pinStr = keypad.getSecurePin();
            pin = std::stoi(pinStr);
        } catch (const std::exception&) {
            screen.displayMessageLine("Invalid PIN. Operation cancelled.");
            return;
        }
        
        screen.display("Enter initial balance: $");
        double initialBalance;
        try {
            int input = keypad.getInput();
            initialBalance = static_cast<double>(input);
        } catch (const std::exception&) {
            screen.displayMessageLine("Invalid amount. Operation cancelled.");
            return;
        }
        
        // Select account type
        screen.displayMessageLine("\nSelect account type:");
        screen.displayMessageLine("1 - Checking");
        screen.displayMessageLine("2 - Savings");
        screen.displayMessageLine("3 - Investment");
        screen.displayMessageLine("4 - Credit");
        screen.displayMessageLine("5 - Loan");
        screen.display("Enter choice: ");
        
        int typeChoice = keypad.getInput();
        Account::Type accountType;
        
        switch (typeChoice) {
            case 1: accountType = Account::Type::Checking; break;
            case 2: accountType = Account::Type::Savings; break;
            case 3: accountType = Account::Type::Investment; break;
            case 4: accountType = Account::Type::Credit; break;
            case 5: accountType = Account::Type::Loan; break;
            default:
                screen.displayMessageLine("Invalid choice. Using Checking account by default.");
                accountType = Account::Type::Checking;
        }
        
        // Get customer ID (optional)
        screen.display("Enter customer ID (or leave blank): ");
        std::string customerId = keypad.getStringInput();
        
        // Create the account
        if (accountManager.createAccount(accountNumber, pin, initialBalance, accountType, customerId)) {
            screen.displayMessageLine("\nAccount created successfully!");
        } else {
            screen.displayMessageLine("\nFailed to create account. Please try again.");
        }
    }
    
    void viewAccountDetails() {
        screen.display("\nEnter account number: ");
        std::string accountNumber = keypad.getStringInput();
        
        Account* account = bank.getAccount(accountNumber);
        if (!account) {
            screen.displayMessageLine("Account not found.");
            return;
        }
        
        screen.displayMessageLine("\nAccount Details:");
        screen.displayMessageLine("Account Number: " + accountNumber);
        screen.displayMessageLine("Type: " + account->getTypeString());
        screen.displayMessageLine("Status: " + account->getStatusString());
        screen.displayMessageLine("Available Balance: " + 
                                TransactionUtil::formatCurrency(account->getAvailableBalance()));
        screen.displayMessageLine("Total Balance: " + 
                                TransactionUtil::formatCurrency(account->getTotalBalance()));
        
        if (account->getAccountType() == Account::Type::Savings || 
            account->getAccountType() == Account::Type::Investment) {
            screen.displayMessageLine("Interest Rate: " + 
                                    std::to_string(account->getInterestRate()) + "%");
        }
        
        if (account->getAccountType() == Account::Type::Checking) {
            screen.displayMessageLine("Overdraft Limit: " + 
                                    TransactionUtil::formatCurrency(account->getOverdraftLimit()));
        }
        
        screen.displayMessageLine("Customer ID: " + 
                                (account->getCustomerId().empty() ? "None" : account->getCustomerId()));
        screen.displayMessageLine("Open Date: " + account->getOpenDate());
        
        // Show recent transactions
        const auto& history = account->getTransactionHistory();
        screen.displayMessageLine("\nRecent Transactions:");
        
        if (history.empty()) {
            screen.displayMessageLine("No transactions found.");
        } else {
            int count = std::min(5, static_cast<int>(history.size()));
            for (int i = history.size() - 1; i >= history.size() - count; --i) {
                std::stringstream line;
                line << history[i].getTimestamp() << " - " 
                     << history[i].getTransactionType() << " - "
                     << TransactionUtil::formatCurrency(history[i].getAmount());
                screen.displayMessageLine(line.str());
            }
        }
    }
    
    void modifyAccount() {
        screen.display("\nEnter account number to modify: ");
        std::string accountNumber = keypad.getStringInput();
        
        Account* account = bank.getAccount(accountNumber);
        if (!account) {
            screen.displayMessageLine("Account not found.");
            return;
        }
        
        screen.displayMessageLine("\nModify Account Options:");
        screen.displayMessageLine("1 - Change PIN");
        screen.displayMessageLine("2 - Set Overdraft Limit");
        screen.displayMessageLine("3 - Set Interest Rate");
        screen.displayMessageLine("4 - Back");
        screen.display("Enter choice: ");
        
        int choice = keypad.getInput();
        
        switch (choice) {
            case 1: {
                // Change PIN
                screen.display("Enter new PIN (4-6 digits): ");
                try {
                    std::string pinStr = keypad.getSecurePin();
                    int newPin = std::stoi(pinStr);
                    accountManager.setAccountPin(accountNumber, newPin);
                    screen.displayMessageLine("PIN updated successfully.");
                } catch (const std::exception& e) {
                    screen.displayMessageLine("Error: " + std::string(e.what()));
                }
                break;
            }
            
            case 2: {
                // Set overdraft limit
                screen.display("Enter new overdraft limit: $");
                try {
                    int input = keypad.getInput();
                    double limit = static_cast<double>(input);
                    accountManager.setOverdraftLimit(accountNumber, limit);
                    screen.displayMessageLine("Overdraft limit updated successfully.");
                } catch (const std::exception& e) {
                    screen.displayMessageLine("Error: " + std::string(e.what()));
                }
                break;
            }
            
            case 3: {
                // Set interest rate
                screen.display("Enter new interest rate (%): ");
                try {
                    double rate = keypad.getInput();
                    accountManager.setInterestRate(accountNumber, rate);
                    screen.displayMessageLine("Interest rate updated successfully.");
                } catch (const std::exception& e) {
                    screen.displayMessageLine("Error: " + std::string(e.what()));
                }
                break;
            }
            
            case 4:
                // Go back
                break;
                
            default:
                screen.displayMessageLine("Invalid choice.");
        }
    }
    
    void freezeUnfreezeAccount() {
        screen.display("\nEnter account number: ");
        std::string accountNumber = keypad.getStringInput();
        
        Account* account = bank.getAccount(accountNumber);
        if (!account) {
            screen.displayMessageLine("Account not found.");
            return;
        }
        
        screen.displayMessageLine("Current account status: " + account->getStatusString());
        
        screen.displayMessageLine("\nOptions:");
        screen.displayMessageLine("1 - Freeze Account");
        screen.displayMessageLine("2 - Unfreeze Account");
        screen.displayMessageLine("3 - Back");
        screen.display("Enter choice: ");
        
        int choice = keypad.getInput();
        
        switch (choice) {
            case 1:
                if (accountManager.freezeAccount(accountNumber)) {
                    screen.displayMessageLine("Account frozen successfully.");
                } else {
                    screen.displayMessageLine("Failed to freeze account.");
                }
                break;
                
            case 2:
                if (accountManager.unfreezeAccount(accountNumber)) {
                    screen.displayMessageLine("Account unfrozen successfully.");
                } else {
                    screen.displayMessageLine("Failed to unfreeze account.");
                }
                break;
                
            case 3:
                // Go back
                break;
                
            default:
                screen.displayMessageLine("Invalid choice.");
        }
    }
    
    void closeAccountInterface() {
        screen.display("\nEnter account number to close: ");
        std::string accountNumber = keypad.getStringInput();
        
        Account* account = bank.getAccount(accountNumber);
        if (!account) {
            screen.displayMessageLine("Account not found.");
            return;
        }
        
        // Confirm closure
        screen.displayMessageLine("\nWARNING: This will permanently close the account.");
        screen.display("Are you sure? (1 for Yes, 0 for No): ");
        
        int confirm = keypad.getInput();
        if (confirm != 1) {
            screen.displayMessageLine("Operation cancelled.");
            return;
        }
        
        if (accountManager.closeAccount(accountNumber)) {
            screen.displayMessageLine("Account closed successfully.");
        } else {
            screen.displayMessageLine("Failed to close account.");
        }
    }
    
    void viewTransactionLogs() {
        screen.displayMessageLine("\nTransaction Logs:");
        
        // Get recent logs from the system
        auto logs = bank.getLogger().getRecentLogs(20);
        
        if (logs.empty()) {
            screen.displayMessageLine("No logs found.");
            return;
        }
        
        for (const auto& log : logs) {
            screen.displayMessageLine(log);
        }
    }
    
    void applyInterestToSavings() {
        // Confirm operation
        screen.displayMessageLine("\nThis will apply interest to all savings accounts.");
        screen.display("Enter interest rate (or 0 for default rates): ");
        
        double rate = -1.0;
        try {
            rate = keypad.getInput();
        } catch (const std::exception&) {
            screen.displayMessageLine("Invalid rate. Using default rates.");
            rate = -1.0;
        }
        
        bank.applyInterestToAllSavingsAccounts(rate);
        screen.displayMessageLine("Interest applied successfully to all eligible accounts.");
    }
    
    void refillCashDispenser(CashDispenser& cashDispenser) {
        screen.display("\nEnter number of bills to add: ");
        
        int bills;
        try {
            bills = keypad.getInput();
        } catch (const std::exception&) {
            screen.displayMessageLine("Invalid input. Operation cancelled.");
            return;
        }
        
        if (bills <= 0) {
            screen.displayMessageLine("Number of bills must be positive.");
            return;
        }
        
        try {
            cashDispenser.refill(bills);
            screen.displayMessageLine("Cash dispenser refilled successfully.");
            screen.displayMessageLine("New cash available: " + 
                                    TransactionUtil::formatCurrency(cashDispenser.getCashAvailable()));
        } catch (const std::exception& e) {
            screen.displayMessageLine("Error: " + std::string(e.what()));
        }
    }
    
    void viewSystemStatus(CashDispenser& cashDispenser, CardReader& cardReader,
                         DepositSlot& depositSlot, ReceiptPrinter& receiptPrinter) {
        screen.displayMessageLine("\nSystem Status:");
        
        // Hardware status
        screen.displayMessageLine("Hardware Components:");
        screen.displayMessageLine("- Screen: " + std::string(screen.isOperational() ? "Online" : "Offline"));
        screen.displayMessageLine("- Keypad: " + std::string(keypad.isOperational() ? "Online" : "Offline"));
        screen.displayMessageLine("- Cash Dispenser: " + std::string(cashDispenser.isOperational() ? "Online" : "Offline"));
        screen.displayMessageLine("- Card Reader: " + std::string(cardReader.isOperational() ? "Online" : "Offline"));
        screen.displayMessageLine("- Deposit Slot: " + std::string(depositSlot.isOperational() ? "Online" : "Offline"));
        screen.displayMessageLine("- Receipt Printer: " + std::string(receiptPrinter.isOperational() ? "Online" : "Offline"));
        
        // Cash status
        screen.displayMessageLine("\nCash Status:");
        screen.displayMessageLine("- Available Cash: " + 
                                TransactionUtil::formatCurrency(cashDispenser.getCashAvailable()));
        
        // Account stats
        auto accountNumbers = bank.getAccountNumbers();
        int activeAccounts = 0;
        int frozenAccounts = 0;
        int overdrawAccounts = 0;
        
        for (const auto& accNum : accountNumbers) {
            Account* account = bank.getAccount(accNum);
            if (account) {
                if (account->getStatus() == Account::Status::Active) {
                    activeAccounts++;
                } else if (account->getStatus() == Account::Status::Frozen) {
                    frozenAccounts++;
                } else if (account->getStatus() == Account::Status::Overdrawn) {
                    overdrawAccounts++;
                }
            }
        }
        
        screen.displayMessageLine("\nAccount Statistics:");
        screen.displayMessageLine("- Total Accounts: " + std::to_string(accountNumbers.size()));
        screen.displayMessageLine("- Active Accounts: " + std::to_string(activeAccounts));
        screen.displayMessageLine("- Frozen Accounts: " + std::to_string(frozenAccounts));
        screen.displayMessageLine("- Overdrawn Accounts: " + std::to_string(overdrawAccounts));
        
        // Security status
        auto lockedAccounts = bank.getSecurityManager().getLockedAccounts();
        screen.displayMessageLine("\nSecurity Status:");
        screen.displayMessageLine("- Locked Accounts: " + std::to_string(lockedAccounts.size()));
    }
    
public:
    AdminInterface(Screen& screen, Keypad& keypad, Bank& bank)
        : screen(screen), keypad(keypad), bank(bank), 
          accountManager(bank), currentAdmin(nullptr) {}
    
    bool authenticate() {
        screen.displayMessageLine("\nAdmin Authentication");
        
        screen.display("Username: ");
        std::string username = keypad.getStringInput();
        
        screen.display("Password: ");
        std::string password = keypad.getStringInput();
        
        if (bank.authenticateAdmin(username, password)) {
            auto user = bank.getUserByUsername(username);
            currentAdmin = std::dynamic_pointer_cast<Administrator>(user);
            return true;
        }
        
        screen.displayMessageLine("\nInvalid credentials. Access denied.");
        return false;
    }
    
    void run(CashDispenser& cashDispenser, CardReader& cardReader,
            DepositSlot& depositSlot, ReceiptPrinter& receiptPrinter) {
        if (!currentAdmin) {
            if (!authenticate()) {
                return;
            }
        }
        
        bool exitAdminMode = false;
        
        while (!exitAdminMode) {
            displayAdminMenu();
            
            int choice = keypad.getInput();
            
            switch (choice) {
                case 1: // View All Accounts
                    viewAllAccounts();
                    break;
                    
                case 2: // Account Management
                {
                    bool backToMainMenu = false;
                    
                    while (!backToMainMenu) {
                        displayAccountManagementMenu();
                        int subChoice = keypad.getInput();
                        
                        switch (subChoice) {
                            case 1: createNewAccount(); break;
                            case 2: modifyAccount(); break;
                            case 3: closeAccountInterface(); break;
                            case 4: freezeUnfreezeAccount(); break;
                            case 5: viewAccountDetails(); break;
                            case 6: backToMainMenu = true; break;
                            default: screen.displayMessageLine("Invalid choice.");
                        }
                    }
                    break;
                }
                
                case 3: // User Management
                {
                    bool backToMainMenu = false;
                    
                    while (!backToMainMenu) {
                        displayUserManagementMenu();
                        int subChoice = keypad.getInput();
                        
                        switch (subChoice) {
                            case 1: 
                                screen.displayMessageLine("Create New User - Not implemented in this demo");
                                break;
                            case 2: 
                                screen.displayMessageLine("Modify User - Not implemented in this demo");
                                break;
                            case 3: 
                                screen.displayMessageLine("Deactivate User - Not implemented in this demo");
                                break;
                            case 4: 
                                screen.displayMessageLine("Reset User Password - Not implemented in this demo");
                                break;
                            case 5: 
                                screen.displayMessageLine("View User Details - Not implemented in this demo");
                                break;
                            case 6: backToMainMenu = true; break;
                            default: screen.displayMessageLine("Invalid choice.");
                        }
                    }
                    break;
                }
                
                case 4: // System Maintenance
                {
                    bool backToMainMenu = false;
                    
                    while (!backToMainMenu) {
                        displaySystemMaintenanceMenu();
                        int subChoice = keypad.getInput();
                        
                        switch (subChoice) {
                            case 1: applyInterestToSavings(); break;
                            case 2: refillCashDispenser(cashDispenser); break;
                            case 3: 
                                screen.displayMessageLine("System restart function not implemented in this demo");
                                break;
                            case 4: viewSystemStatus(cashDispenser, cardReader, depositSlot, receiptPrinter); break;
                            case 5: bank.getLogger().clearLogs(); 
                                    screen.displayMessageLine("Logs cleared successfully.");
                                    break;
                            case 6: backToMainMenu = true; break;
                            default: screen.displayMessageLine("Invalid choice.");
                        }
                    }
                    break;
                }
                
                case 5: // View Transaction Logs
                    viewTransactionLogs();
                    break;
                    
                case 6: // Exit Admin Mode
                    exitAdminMode = true;
                    screen.displayMessageLine("\nExiting Admin Mode...");
                    break;
                    
                default:
                    screen.displayMessageLine("\nInvalid choice. Please try again.");
            }
        }
    }
};

// TransactionHistory class for viewing transaction history
class TransactionHistory {
private:
    Account* account;
    Screen& screen;
    Keypad& keypad;
    ReceiptPrinter& receiptPrinter;
    
    void displayTransactionDetails(const TransactionRecord& transaction) {
        screen.displayMessageLine("\nTransaction Details:");
        screen.displayMessageLine("ID: " + transaction.getTransactionId());
        screen.displayMessageLine("Type: " + transaction.getTransactionType());
        screen.displayMessageLine("Date/Time: " + transaction.getTimestamp());
        screen.displayMessageLine("Amount: " + TransactionUtil::formatCurrency(transaction.getAmount()));
        screen.displayMessageLine("Status: " + transaction.getStatus());
        
        if (!transaction.getDetails().empty()) {
            screen.displayMessageLine("Details: " + transaction.getDetails());
        }
    }
    
    void printTransactionReceipt(const TransactionRecord& transaction) {
        try {
            receiptPrinter.printReceipt(transaction.getReceiptText());
            screen.displayMessageLine("\nReceipt printed successfully.");
        } catch (const std::exception& e) {
            screen.displayMessageLine("\nFailed to print receipt: " + std::string(e.what()));
        }
    }
    
public:
    TransactionHistory(Account* account, Screen& screen, Keypad& keypad, 
                      ReceiptPrinter& receiptPrinter)
        : account(account), screen(screen), keypad(keypad), receiptPrinter(receiptPrinter) {}
    
    void execute() {
        if (!account) {
            screen.displayMessageLine("\nNo account is currently active.");
            return;
        }
        
        const auto& history = account->getTransactionHistory();
        
        if (history.empty()) {
            screen.displayMessageLine("\nNo transaction history found for this account.");
            return;
        }
        
        screen.displayMessageLine("\nTransaction History for Account " + account->getAccountNumber() + ":");
        
        int pageSize = 5;
        int currentPage = 0;
        int totalPages = (history.size() + pageSize - 1) / pageSize; // Ceiling division
        
        bool exitHistory = false;
        
        while (!exitHistory) {
            // Display transactions for current page
            int startIdx = currentPage * pageSize;
            int endIdx = std::min(startIdx + pageSize, static_cast<int>(history.size()));
            
            screen.displayMessageLine("\nShowing transactions " + std::to_string(startIdx + 1) + 
                                   " to " + std::to_string(endIdx) + 
                                   " of " + std::to_string(history.size()) + ":");
            
            for (int i = startIdx; i < endIdx; ++i) {
                std::stringstream line;
                line << (i + 1) << ". " << history[i].getTimestamp() << " - " 
                     << history[i].getTransactionType() << " - "
                     << TransactionUtil::formatCurrency(history[i].getAmount());
                screen.displayMessageLine(line.str());
            }
            
            // Display navigation options
            screen.displayMessageLine("\nOptions:");
            if (currentPage > 0) {
                screen.displayMessageLine("1 - Previous Page");
            }
            if (currentPage < totalPages - 1) {
                screen.displayMessageLine("2 - Next Page");
            }
            screen.displayMessageLine("3 - View Details");
            screen.displayMessageLine("4 - Print Receipt");
            screen.displayMessageLine("5 - Back to Main Menu");
            screen.display("Enter choice: ");
            
            int choice = keypad.getInput();
            
            switch (choice) {
                case 1: // Previous Page
                    if (currentPage > 0) {
                        currentPage--;
                    } else {
                        screen.displayMessageLine("Already on the first page.");
                    }
                    break;
                    
                case 2: // Next Page
                    if (currentPage < totalPages - 1) {
                        currentPage++;
                    } else {
                        screen.displayMessageLine("Already on the last page.");
                    }
                    break;
                    
                case 3: // View Details
                    {
                        screen.display("Enter transaction number to view details: ");
                        int transNum = keypad.getInput();
                        
                        if (transNum < 1 || transNum > static_cast<int>(history.size())) {
                            screen.displayMessageLine("Invalid transaction number.");
                        } else {
                            displayTransactionDetails(history[transNum - 1]);
                        }
                    }
                    break;
                    
                case 4: // Print Receipt
                    {
                        screen.display("Enter transaction number to print receipt: ");
                        int transNum = keypad.getInput();
                        
                        if (transNum < 1 || transNum > static_cast<int>(history.size())) {
                            screen.displayMessageLine("Invalid transaction number.");
                        } else {
                            printTransactionReceipt(history[transNum - 1]);
                        }
                    }
                    break;
                    
                case 5: // Exit
                    exitHistory = true;
                    break;
                    
                default:
                    screen.displayMessageLine("Invalid choice. Please try again.");
            }
        }
    }
};

// Enhanced ATM class with admin mode and expanded transaction types
class ATM {
private:
    bool userAuthenticated;
    std::string currentAccountNumber;
    Screen screen;
    Keypad keypad;
    CashDispenser cashDispenser;
    CardReader cardReader;
    DepositSlot depositSlot;
    ReceiptPrinter receiptPrinter;
    SecurityCamera securityCamera;
    Bank bank;
    Account* currentAccount;
    Logger& logger;
    
    // Private utility functions
    void authenticateUser() {
        screen.display("\nWelcome to the ATM System\n");
        
        // Start security camera recording
        try {
            securityCamera.startRecording();
        } catch (const HardwareException& e) {
            logger.warning("Security camera failed to start: " + std::string(e.what()));
        }
        
        // Loop until authentication is successful or user exits
        bool authenticated = false;
        
        while (!authenticated) {
            try {
                screen.display("\nPlease enter your account number (or 'admin' for Admin Mode): ");
                std::string input = keypad.getStringInput();
                
                // Check for admin login
                if (input == "admin") {
                    AdminInterface adminInterface(screen, keypad, bank);
                    adminInterface.run(cashDispenser, cardReader, depositSlot, receiptPrinter);
                    return;
                }
                
                // User can exit by entering a blank line
                if (input.empty()) {
                    screen.displayMessageLine("\nExiting...");
                    return;
                }
                
                std::string accountNumber = input;
                
                screen.display("Enter your PIN: ");
                int pin = keypad.getInput();
                
                // Set userAuthenticated to whether authentication succeeded
                authenticated = bank.authenticateUser(accountNumber, pin);
                
                if (authenticated) {
                    currentAccountNumber = accountNumber;
                    currentAccount = bank.getAccount(accountNumber);
                    userAuthenticated = true;
                    screen.displayMessageLine("\nLogin successful. Welcome!");
                    
                    // Log the successful login
                    logger.info("User authenticated for account " + accountNumber);
                } else {
                    screen.displayMessageLine("\nInvalid account number or PIN. Please try again.");
                    logger.warning("Failed authentication attempt for account " + accountNumber);
                }
            } catch (const InvalidInputException& e) {
                screen.displayMessageLine("\nError: " + std::string(e.what()));
                logger.warning("Input error during authentication: " + std::string(e.what()));
            } catch (const SecurityException& e) {
                screen.displayMessageLine("\nSecurity Error: " + std::string(e.what()));
                logger.error("Security exception during authentication: " + std::string(e.what()));
                return; // Exit on security exceptions
            } catch (const std::exception& e) {
                screen.displayMessageLine("\nSystem Error: " + std::string(e.what()));
                logger.error("Unexpected error during authentication: " + std::string(e.what()));
            }
        }
    }
    
    void performTransactions() {
        // Local variable to store the currently selected menu option
        bool userExited = false;
        
        // Loop while user has not chosen to exit
        while (!userExited) {
            try {
                // Show the main menu and get user's selection
                int mainMenuSelection = displayMainMenu();
                
                // Process based on user's menu selection
                switch (mainMenuSelection) {
                    case 1: // Balance inquiry
                    {
                        BalanceInquiry balanceInquiry(currentAccount, screen, keypad);
                        balanceInquiry.execute();
                        
                        // Print receipt option
                        offerReceipt(balanceInquiry);
                        break;
                    }
                    case 2: // Withdrawal
                    {
                        Withdrawal withdrawal(currentAccount, screen, keypad, cashDispenser);
                        withdrawal.execute();
                        
                        // Print receipt option
                        offerReceipt(withdrawal);
                        break;
                    }
                    case 3: // Deposit
                    {
                        Deposit deposit(currentAccount, screen, keypad);
                        deposit.execute();
                        
                        // Print receipt option
                        offerReceipt(deposit);
                        break;
                    }
                    case 4: // Transfer
                    {
                        TransferTransaction transfer(currentAccount, screen, keypad, bank);
                        transfer.execute();
                        
                        // Print receipt option
                        offerReceipt(transfer);
                        break;
                    }
                    case 5: // Bill Payment
                    {
                        BillPaymentTransaction billPayment(currentAccount, screen, keypad);
                        billPayment.execute();
                        
                        // Print receipt option
                        offerReceipt(billPayment);
                        break;
                    }
                    case 6: // Change PIN
                    {
                        ChangePINTransaction changePIN(currentAccount, screen, keypad);
                        changePIN.execute();
                        
                        // Print receipt option
                        offerReceipt(changePIN);
                        break;
                    }
                    case 7: // View Transaction History
                    {
                        TransactionHistory history(currentAccount, screen, keypad, receiptPrinter);
                        history.execute();
                        break;
                    }
                    case 8: // Exit
                        screen.displayMessageLine("\nExiting the system...");
                        userExited = true;
                        break;
                    default:
                        screen.displayMessageLine("\nInvalid selection. Try again.");
                        break;
                }
            } catch (const InvalidInputException& e) {
                screen.displayMessageLine("\nInput Error: " + std::string(e.what()));
                logger.warning("Input error during transaction: " + std::string(e.what()));
            } catch (const InsufficientFundsException& e) {
                screen.displayMessageLine("\nTransaction Failed: " + std::string(e.what()));
                logger.warning("Insufficient funds: " + std::string(e.what()));
            } catch (const SecurityException& e) {
                screen.displayMessageLine("\nSecurity Error: " + std::string(e.what()));
                logger.error("Security exception during transaction: " + std::string(e.what()));
                userExited = true; // Exit on security exceptions
            } catch (const HardwareException& e) {
                screen.displayMessageLine("\nHardware Error: " + std::string(e.what()));
                logger.error("Hardware exception: " + std::string(e.what()));
            } catch (const std::exception& e) {
                screen.displayMessageLine("\nSystem Error: " + std::string(e.what()));
                logger.error("Unexpected error during transaction: " + std::string(e.what()));
            }
        }
    }
    
    void offerReceipt(const Transaction& transaction) {
        screen.display("\nWould you like a receipt? (1 for Yes, 0 for No): ");
        int wantReceipt = keypad.getInput();
        
        if (wantReceipt == 1) {
            try {
                receiptPrinter.printReceipt(transaction.getReceiptText());
            } catch (const HardwareException& e) {
                screen.displayMessageLine("Could not print receipt: " + std::string(e.what()));
                logger.error("Receipt printer error: " + std::string(e.what()));
            }
        }
    }
    
    int displayMainMenu() const {
        screen.displayMessageLine("\nMain menu:");
        screen.displayMessageLine("1 - View my balance");
        screen.displayMessageLine("2 - Withdraw cash");
        screen.displayMessageLine("3 - Deposit funds");
        screen.displayMessageLine("4 - Transfer funds");
        screen.displayMessageLine("5 - Pay bills");
        screen.displayMessageLine("6 - Change PIN");
        screen.displayMessageLine("7 - View transaction history");
        screen.displayMessageLine("8 - Exit");
        screen.display("Enter a choice: ");
        return keypad.getInput();
    }
    
public:
    ATM() 
        : userAuthenticated(false),
          currentAccountNumber(""),
          currentAccount(nullptr),
          logger(bank.getLogger()) {}
    
    void run() {
        try {
            // Welcome message
            screen.displayMessageLine("Welcome to the Enhanced ATM Simulation!");
            logger.info("ATM system started");
            
            // Loop infinitely to serve multiple users
            while (true) {
                try {
                    // Loop while user is not authenticated
                    while (!userAuthenticated) {
                        authenticateUser(); // Authenticate user
                        
                        // If the user chose to exit without authenticating
                        if (!userAuthenticated) {
                            screen.displayMessageLine("\nThank you for using the ATM! Goodbye!");
                            // Stop security camera recording
                            securityCamera.stopRecording();
                            return; // Exit the application
                        }
                    }
                    
                    // User is authenticated, perform transactions
                    performTransactions();
                    
                    // Eject card if it's still inserted
                    if (cardReader.hasCard()) {
                        try {
                            cardReader.ejectCard();
                        } catch (const HardwareException& e) {
                            screen.displayMessageLine("Error ejecting card: " + std::string(e.what()));
                            logger.error("Card ejection error: " + std::string(e.what()));
                        }
                    }
                    
                    // User chose to exit, reset for next user
                    userAuthenticated = false;
                    currentAccount = nullptr;
                    currentAccountNumber = "";
                    
                    screen.displayMessageLine("\nThank you for using the ATM! Goodbye!");
                    
                    // Ask if another user wants to use the ATM
                    screen.display("\nWould a new user like to use the ATM? (1 for Yes, 0 for No): ");
                    int newUser = keypad.getInput();
                    if (newUser == 0) {
                        screen.displayMessageLine("\nShutting down the ATM. Goodbye!");
                        break; // Exit the application
                    }
                } catch (const std::exception& e) {
                    // Handle any unexpected exceptions
                    screen.displayMessageLine("\nSystem Error: " + std::string(e.what()));
                    logger.critical("Unexpected system error: " + std::string(e.what()));
                    
                    // Reset for next user
                    userAuthenticated = false;
                    currentAccount = nullptr;
                    currentAccountNumber = "";
                }
            }
            
            // Stop security camera recording before shutting down
            securityCamera.stopRecording();
            logger.info("ATM system shutdown");
            
        } catch (const std::exception& e) {
            // Fatal error handling
            screen.displayMessageLine("\nFATAL ERROR: " + std::string(e.what()));
            screen.displayMessageLine("The ATM system needs to be restarted.");
            logger.critical("Fatal system error: " + std::string(e.what()));
        }
    }
    
    // Method to allow accessing admin mode directly
    void enterAdminMode() {
        AdminInterface adminInterface(screen, keypad, bank);
        adminInterface.run(cashDispenser, cardReader, depositSlot, receiptPrinter);
    }
};

// Main function to start the ATM simulation
int main() {
    ATM atm;
    atm.run();
    return 0;
}
