#ifndef BRANCH_CPP
#define BRANCH_CPP
#include <string>
using namespace std;
class Account;
class Branch {
private:
    string id, name, location;
    Account* accounts[500];
    int accountCount;
public:
    Branch(const string& i, const string& n, const string& l)
        : id(i), name(n), location(l), accountCount(0) {
        for(int k=0;k<500;k++) accounts[k]=nullptr;
    }
    string getId() const { return id; }
    string getName() const { return name; }
    string getLocation() const { return location; }
    bool addAccount(Account* a) {
        if(accountCount>=500) return false;
        accounts[accountCount++]=a; return true;
    }
    void removeAccount(Account* a) {
        for(int i=0;i<accountCount;i++) if(accounts[i]==a) {
            for(int j=i;j<accountCount-1;j++) accounts[j]=accounts[j+1];
            accounts[--accountCount]=nullptr; return;
        }
    }
    int getAccountCount() const { return accountCount; }
};
#endif
