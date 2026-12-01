#ifndef USER_CPP // defined to prevent multiple inclusions of this header file
#define USER_CPP
#include <string>
using namespace std;

class Account; // Forward declaration to avoid circular dependency

// User class represents a user in the banking system. It is an abstract base class that defines common attributes and methods for all types of users (e.g., Admin, Customer).
class User
{
protected:
    string userId, name, username, passwordHash;
    // makePasswordHash is a static method that generates a hash of the password using a simple deterministic FNV-1a hash algorithm. This is used for storing passwords securely (though not suitable for production use).
    static string makePasswordHash(const string &password)
    {
        // Simple deterministic FNV-1a hash for this project (not production security).
        unsigned long long hash = 14695981039346656037ULL;
        for (unsigned char ch : password)
        {
            hash ^= ch; // XOR the byte into the bottom of the hash
            hash *= 1099511628211ULL;
        }
        return to_string(hash);
    }

public:
    // The constructor initializes the User object with an ID, name, username, and password. If the password is already hashed, it uses it directly; otherwise, it hashes the provided password.

    User(const string &id, const string &n, const string &u, const string &p,
         bool alreadyHashed = false)
        : userId(id), name(n), username(u),
          passwordHash(alreadyHashed ? p : makePasswordHash(p)) {}
    //   virtual destructor ensures that derived class destructors are called correctly when deleting a User object through a base class pointer.
    virtual ~User() {}
    // Getter methods provide access to the user's ID, name, username, and password hash. The checkPassword method verifies if a given password matches the stored password hash.
    string getId() const { return userId; }
    string getName() const { return name; }
    string getUsername() const { return username; }
    string getPasswordHash() const { return passwordHash; }
    bool checkPassword(const string &p) const { return passwordHash == makePasswordHash(p); }
    virtual string getRole() const = 0;                     // Pure virtual method to get the role of the user (e.g., Admin, Customer).
    virtual bool canAccess(const string &action) const = 0; // Pure virtual method to check if the user has permission to perform a specific action (e.g., view, deposit, withdraw).
};
// Admin class represents an administrative user in the banking system. It inherits from the User class and provides specific implementations for the getRole and canAccess methods. Admin users have full access to all actions in the system.
class Admin : public User
{
public:
    // The constructor initializes the Admin object with an ID, name, username, and password. It calls the base class constructor to set these attributes. The getRole method returns the role of the user as "Admin", and the canAccess method always returns true, indicating that Admin users have permission to perform any action in the system.
    Admin(const string &id, const string &n, const string &u, const string &p,
          bool alreadyHashed = false)
        : User(id, n, u, p, alreadyHashed) {}

    string getRole() const override { return "Admin"; }
    bool canAccess(const string &) const override { return true; }
};

// Customer class represents a customer user in the banking system. It inherits from the User class and provides specific implementations for the getRole and canAccess methods. Customer users have limited access to actions related to their own accounts.
class Customer : public User
{
private:
    // The Customer class maintains an array of pointers to Account objects, representing the accounts owned by the customer. It also keeps track of the number of accounts the customer has. The addAccount method allows adding a new account to the customer's list, while the removeAccount method allows removing an account. The getAccountCount method returns the number of accounts owned by the customer. The getRole method returns "Customer", and the canAccess method checks if the customer has permission to perform specific actions related to their accounts.
    Account *accounts[1000];
    int accountCount;

public:
    // The constructor initializes the Customer object with an ID, name, username, and password. It calls the base class constructor to set these attributes and initializes the accountCount to zero. The accounts array is initialized to nullptr for all elements.
    Customer(const string &id, const string &n, const string &u, const string &p,
             bool alreadyHashed = false)
        : User(id, n, u, p, alreadyHashed), accountCount(0)
    {
        for (int i = 0; i < 1000; i++)
            accounts[i] = nullptr;
    }
    string getRole() const override { return "Customer"; }
    bool canAccess(const string &action) const override
    {
        return action == "view" || action == "deposit" ||
               action == "withdraw" || action == "transfer" || action == "history";
    }

    // The addAccount method adds a new account to the customer's list of accounts. It checks if the maximum limit of 1000 accounts has been reached and returns false if it has. If there is space, it adds the account to the array and increments the accountCount, returning true to indicate success. The removeAccount method removes an account from the customer's list by searching for it in the array. If found, it shifts the remaining accounts down to fill the gap and decrements the accountCount. The getAccountCount method returns the current number of accounts owned by the customer.
    bool addAccount(Account *account)
    {
        if (accountCount >= 1000)
            return false;
        accounts[accountCount++] = account; // Add the account to the array and increment the count
        return true;
    }

    // The removeAccount method removes an account from the customer's list of accounts. It searches for the specified account in the array, and if found, it shifts the remaining accounts down to fill the gap and decrements the accountCount. If the account is not found, the method does nothing. The getAccountCount method returns the current number of accounts owned by the customer.
    void removeAccount(Account *account)
    {
        for (int i = 0; i < accountCount; i++)
            if (accounts[i] == account)
            {
                for (int j = i; j < accountCount - 1; j++)
                    accounts[j] = accounts[j + 1];
                accounts[--accountCount] = nullptr; // Set the last account pointer to nullptr after shifting
                return;
            }
    }
    int getAccountCount() const { return accountCount; } // Returns the number of accounts owned by the customer
};
#endif
