#include<iostream>
#include<fstream>
#include<cstdlib>
#include<map>
#include<string>
#include<vector>

#define MIN_BALANCE 500 



using namespace std;

class InsuffecientFunds{};
class Account
{
    private:
        long accountNumber;
        string firstName;
        string lastName;
        float balance;
        static long nextAccountNumber;
    public:
        Account(){}
        Account(string fname,string lname,float balance);
        long getAccountNo()const{return accountNumber;};
        string getFirstName()const{return firstName;};
        string getLastName()const{return lastName;};
        float getBalance()const{return balance;};
        void deposit(float amount);
        void withdraw(float amount);
        static void setLastAccountNo(long accountno);
        static long getLastAccountNo();
        friend ofstream & operator<<(ofstream&ofs,Account &account);
        friend ifstream & operator>>(ifstream&ifs,Account &account);
        friend ostream  & operator<<( ostream&out,Account &account);


      
};
long Account::nextAccountNumber=0;


class Bank
{
    private:
        map<long,Account> accounts;
    public:
        Bank();
        Account openAccount(string fname,string lname,float balance);
        Account balanceEnquiry(long accountno);
        Account Deposit(long accountno,float amount);
        Account Withdraw(long accountno,float amount);
        void closeAccount(long accountno);
        void showAllAccounts();
        ~Bank();
        
};
int main() 
{
    Bank b;
    Account acc;
    int chioce;
    string fname,lname;
    float balance;
    float amount;
    long accountno;
    cout<<"****|****BANKING SYSTEM****|****"<<'\n';
    do{
        cout<<"\n\tSelect one option below ";
        cout<<"\n\t1 Open an Account";
        cout<<"\n\t2 Balance Enquiry";
        cout<<"\n\t3 Deposit";
        cout<<"\n\t4 Withdrawal";
        cout<<"\n\t5 Close an Account";
        cout<<"\n\t6 Show All Accounts";
        cout<<"\n\t7 Quit";
        cout<<"\nEnter your choice: ";
        cin>>chioce;
        switch (chioce)
        {
        case 1:
            cout<<"Enter First Name: ";
            cin>>fname;
            cout<<"Enter Last Name: ";
            cin>>lname;
            cout<<"Enter initil Balance: ";
            cin>>balance;
            acc=b.openAccount(fname,lname,balance);
            cout<<endl<<"Congratulation Account is Created"<<endl;
            cout<<acc;
            break;
        case 2:
                cout<<"Enter Account Number:";
                cin>>accountno;
                acc=b.balanceEnquiry(accountno);
                cout<<endl<<"Your Account Details"<<endl;
                cout<<acc;
                break;
            case 3:
                cout<<"Enter Account Number:";
                cin>>accountno;
                cout<<"Enter Balance:";
                cin>>amount;
                acc=b.Deposit(accountno, amount);
                cout<<endl<<"Amount is Deposited"<<endl;
                cout<<acc;
                
                break;
            case 4:
                cout<<"Enter Account Number:";
                cin>>accountno;
                cout<<"Enter Balance:";
                cin>>amount;
                acc=b.Withdraw(accountno, amount);
                cout<<endl<<"Amount Withdrawn"<<endl;
                cout<<acc;
                break;
            case 5:
                cout<<"Enter Account Number:";
                cin>>accountno;
                b.closeAccount(accountno);
                cout<<endl<<"Account is Closed"<<endl;
                cout<<acc;
            case 6:
                b.showAllAccounts();
                break;
            case 7: 
                break;
        
        default:
            cout<<"enter valid data "<<'\n';
            exit(0);
        }

    }while(chioce!=7);
    return 0;
    
}
//Account::Account(){}
Account::Account(string fname,string lname, float balance)
:firstName(fname),lastName(lname),balance(balance)
{
    nextAccountNumber++;
    accountNumber=nextAccountNumber;
}
void Account::deposit(float amount)
{
    balance+=amount;
}
void Account::withdraw(float amount)
{
    if(balance-amount<MIN_BALANCE)
        throw InsuffecientFunds();
    balance-=amount;
}
void Account::setLastAccountNo(long accountno)
{
    nextAccountNumber=accountno;
}
long Account::getLastAccountNo()
{
    return nextAccountNumber;
}
ofstream & operator<<(ofstream&ofs,Account &account)
{
    ofs<<account.accountNumber<<'\n';
    ofs<<account.firstName<<'\n';
    ofs<<account.lastName<<'\n';
    ofs<<account.balance<<'\n';
    return ofs;
}
ifstream & operator>>(ifstream&ifs,Account &account)
{
    ifs>>account.accountNumber;
    ifs>>account.firstName;
    ifs>>account.lastName;
    ifs>>account.balance;
    return ifs;

}
ostream  & operator<<( ostream&out,Account &account)
{   
    out<<"Account No: "<<account.accountNumber<<'\n';
    out<<"First Name: "<<account.firstName<<'\n';
    out<<"Last  Name: "<<account.lastName<<'\n';
    out<<"Balance   : "<<account.balance<<'\n';
    return out;
}
Bank::Bank()
{

    Account account;
    ifstream infile;
    infile.open("Bank.data");
    if(!infile)
    {
        cout<<"file not found"<<'\n';
        return;
    }
    while(infile >> account)
    {
        accounts.insert({account.getAccountNo(), account});
    }
    Account::setLastAccountNo(account.getAccountNo());//sets static accountno
    infile.close();
}   
Account Bank::openAccount(string fname,string lname, float balance)
{
    ofstream outfile;
    Account account(fname,lname,balance);
    accounts.insert(pair<long,Account>(account.getAccountNo(),account));
    outfile.open("Bank.data",ios::trunc);
    map<long,Account>::iterator itr;
    for(itr=accounts.begin();itr!=accounts.end();itr++)
    {
        outfile<<itr->second;
    }
    outfile.close();
    return account;
    
}   
Account Bank::balanceEnquiry(long accountno)
{
    map<long,Account>::iterator itr=accounts.find(accountno);
    return itr->second;
}
Account Bank::Deposit(long accountno,float amount)
{
    map<long,Account>::iterator itr=accounts.find(accountno);
    itr->second.deposit(amount);
    return itr->second;
}
Account Bank::Withdraw(long accountno,float amount)
{
    map<long,Account>::iterator itr=accounts.find(accountno);
    itr->second.withdraw(amount);
    return itr->second;
}
void Bank::closeAccount(long accountno)
{
    map<long,Account>::iterator itr=accounts.find(accountno);
    cout<<"ACCOUNT DELETED"<<itr->second;
    accounts.erase(accountno);
}
void Bank::showAllAccounts()
{
    map<long,Account>::iterator itr;
    for(itr = accounts.begin();itr!=accounts.end();itr++)
    {
        cout<<"ACCOUNT:"<<itr->first<<'\n'<<itr->second<<'\n';
    }
}
Bank::~Bank()
{
    ofstream outfile;
    outfile.open("Bank.data",ios::trunc);
    map<long,Account>::iterator itr;
    for(itr=accounts.begin();itr!=accounts.end();itr++)
    {
        outfile<<itr->second;
    }
    outfile.close();

}
