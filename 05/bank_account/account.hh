#ifndef ACCOUNT_HH
#define ACCOUNT_HH

#include <string>

using namespace std;


class Account
{
public:
    // Constructor
    Account(const std::string& owner, bool has_credit = false);

    void print();

    void set_credit_limit(const int& limit);

    void save_money(const int& sum);

    void take_money(const int& sum);

    void transfer_to(Account& owner, int sum);

private:
    // Generates IBAN (based on running_number_ below).
    // Allows no more than 99 accounts.
    void generate_iban();

    // Used for generating IBAN.
    // Static keyword means that the value of running_number_ is the same for
    // all Account objects.
    // In other words, running_number_ is a class-wide attribute, there is
    // no own copies of it for each object of the class.
    static int running_number_;

    string owner__;
    bool has_credit__;
    int limit__;
    int sum__;
    string iban__;

    // More attributes/methods
};

#endif // ACCOUNT_HH
