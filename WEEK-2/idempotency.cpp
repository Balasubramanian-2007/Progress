/*
Build an Idempotent Payment / Order Ledger Processor in C++/Java/Python:
Input: Sequential transfer events (txn_id, idempotency_key, from_acc, to_acc, amount)
Rules: If idempotency_key was already processed, skip execution and return the original result.
Reject if balance < amount, amount <= 0, or from_acc == to_acc.


// Test Case 1 :
101 1000
102 2000
103 1500
104 500
105 3000
4
1 1001 101 102 200
2 1002 102 103 500
3 1003 103 104 300
4 1004 105 101 1000

Output :
Enter the number of transactions :4
1 1001 101 102 200
1 Accepted 
2 1002 102 103 500
2 Accepted 
3 1003 103 104 300
3 Accepted 
4 1004 105 101 1000
4 Accepted 
Final amount present after all transactions
105 : 2000
101 : 1800
102 : 1700
103 : 1700
104 : 800

TEST CASE 2:
./idem.exe
$ ./idem.exe
Account ID and balance in account : 
101 100
102 500
103 1000
104 200
105 300
Transactions Started 
Enter the number of transactions :4
1 2001 101 102 150
1 Rejected 
2 2002 102 103 200
2 Accepted 
3 2003 104 105 500
3 Rejected 
4 2004 103 101 400
4 Accepted 
Final amount present after all transactions
105 : 300
101 : 500
102 : 300
103 : 800
104 : 200

TEST CASE 3: [ Negative value handling]
./idem.exe
$ ./idem.exe
Account ID and balance in account : 
101 1000
102 2000
103 1500
104 500
105 3000
Transactions Started 
Enter the number of transactions :4
1 4001 101 102 0
1 Rejected 
2 4002 101 102 -100
2 Rejected 
3 4003 101 102 1000
3 Accepted 
4 4004 101 102 1
4 Rejected 
Final amount present after all transactions
105 : 3000
101 : 0
102 : 3000
103 : 1500
104 : 500

TEST CASE 4 [Same account transfer]
./idem.exe
$ ./idem.exe
Account ID and balance in account : 
101 1000
102 2000
103 1500
104 500
105 3000
Transactions Started 
Enter the number of transactions :4
1 5001 101 101 100
1 Rejected 
2 5002 102 102 500
2 Rejected 
3 5003 103 104 200
3 Accepted 
4 5004 104 105 100
4 Accepted 
Final amount present after all transactions
105 : 3100
101 : 1000
102 : 2000
103 : 1300
104 : 600


*/

#include<iostream>
#include<vector>
#include<unordered_set>
#include<algorithm>
#include<unordered_map>

using namespace std;

struct transactions
{
    int txn_id;
    int idem_key;
    int from;
    int to;
    int amount;
};

int main(){
    
    int n; //no_of_transactions
    unordered_set<int> idemKeys;
    unordered_map<int,int> accounts; //acc_id,balance

    cout<<"Account ID and balance in account : "<<endl;
    for(int i=0;i<5;i++){ //For sample i took 5 account holders
        int acid; //Account ID
        int bal;
        cin>>acid>>bal;
        accounts[acid]=bal;
    }
    
    cout<<"Transactions Started "<<endl;
    cout<<"Enter the number of transactions :";
    cin>>n;
    vector<transactions> transaction(n);

    for(int i=0;i<n;i++){
        int txn_id;
        int idem_key;
        int fromac;
        int toac;
        int amt;

        cin>>txn_id>>idem_key>>fromac>>toac>>amt;
        transaction[i].txn_id=txn_id;
        transaction[i].idem_key=idem_key;
        transaction[i].from=fromac;
        transaction[i].to=toac;
        transaction[i].amount=amt;

        if(idemKeys.count(idem_key)==0){
            if(accounts[fromac]<amt){
                cout<<txn_id<< " Rejected "<<endl;
                continue;
            }
            if(amt<=0){
                cout<<txn_id<< " Rejected "<<endl;
                continue;
            }
            if(fromac==toac){
                cout<<txn_id<< " Rejected "<<endl;
                continue;
            }
            accounts[fromac]-=amt;
            accounts[toac]+=amt;
            cout<<txn_id<<" Accepted "<<endl;
            idemKeys.insert(idem_key);
        }
        else{
            cout<<txn_id<< " Rejected "<<endl;
        }
    }

    cout<<"Final amount present after all transactions"<<endl;
    for(const auto& it:accounts){
        cout<<it.first<<" : "<<it.second<<endl;
    }
}

/*
I didn't want to store the treansaction in a vector , but i initally started in that intution so i didn't removed it . But in genereal
i am precessing the transaction on time , so i don't want  a storage(struct).

If the input is passes as a paramter (transactions) the struct or other storage isn't requried
*/