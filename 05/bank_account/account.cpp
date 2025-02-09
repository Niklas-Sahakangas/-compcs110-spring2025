#include "account.hh"
#include <iostream>

Account::Account(const std::string& owner, bool has_credit):
    owner__(owner), has_credit__(has_credit), sum__(0)
{
    generate_iban();
}

void Account::print()
{
    cout << owner__ << " : "<< iban__ << " : "<< sum__ << " euros"<< endl;
}

void Account::set_credit_limit(const int &limit)
{
    if (not has_credit__){
        cout << "Cannot set credit limit: the account has no credit card" << endl;
        return;
    }
    limit__ = -limit;
}

void Account::save_money(const int &sum)
{
    sum__ += sum;
    return;
}

void Account::take_money(const int &sum)
{
    if (sum__ < sum and not has_credit__){
        cout << "Cannot take money: balance underflow"<< endl;
        return;
    }
    if (has_credit__ and sum__-sum < limit__){
        cout << "Cannot take money: credit limit overflow" << endl;
        return;
    }
    cout << sum << " euros taken: new balance of "<< iban__ << " is " << sum__-sum << " euros"<< endl;
    sum__ -= sum;

    return;
}

void Account::transfer_to(Account &owner, int sum)
{

    if (sum__ >= sum and not has_credit__) {
        sum__ -= sum;
        owner.save_money(sum);
        std::cout << sum << " euros taken: " << "new balance of " <<iban__ << " is " << sum__<< " euros" << std::endl;
        return;
    }if (sum__-sum > limit__ and has_credit__) {
        sum__ -= sum;
        owner.save_money(sum);
        std::cout << sum << " euros taken: " << "new balance of " <<iban__ << " is " << sum__<< " euros" << std::endl;
        return;
    }
    else if (not has_credit__){
        std::cout << "Cannot take money: balance underflow" << std::endl;
        std::cout << "Transfer from " << iban__ << " failed"<< std::endl;
    }
    else{
        std::cout << "Cannot take money: credit limit overfloww" << std::endl;
        std::cout << "Transfer from " << iban__ << " failed"<< std::endl;
    }
}

// Setting initial value for the static attribute running_number_
int Account::running_number_ = 0;

void Account::generate_iban()
{
    ++running_number_;
    std::string suffix = "";
    if(running_number_ < 10)
    {
        suffix.append("0");
    }
    else if(running_number_ > 99)
    {
        std::cout << "Too many accounts" << std::endl;
    }
    suffix.append(std::to_string(running_number_));

    iban__ = "FI00 1234 ";
    iban__.append(suffix);
}
