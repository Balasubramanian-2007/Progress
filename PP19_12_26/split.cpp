/*
- Build: Splitwise Expense Splitter in C++ / Java / Python supporting EQUAL, EXACT, and PERCENTAGE splits using the Strategy Pattern.
- Rule: No giant if/else blocks in main(). Adding a new split type later should only require adding a new class.
- Output: Push clean class-structured code to GitHub.
*/
#include<iostream>
#include<stdexcept>
#include<iomanip>
#include<vector>
#include<cmath>
#include<unordered_map>
#include<memory>
#include<algorithm>

using namespace std;


class SpliteExpense{
    private:
        int totalAmount;
    protected:
        int getTotalAmount() const{
            return totalAmount;
        } 
    public:
        SpliteExpense(int amount):totalAmount(amount){}
        virtual double split()=0;
        virtual ~SpliteExpense()=default;
};

class EqualSplit:public SpliteExpense{
    private:
        int no_of_people;
    public:
        EqualSplit(int amount,int n):SpliteExpense(amount),no_of_people(n){}

        double split() override{
            if(no_of_people<=0){
                cout<<"Number of People want to be atleast 2 !..."<<endl;
                return 0.0;
            }
            return ((double)getTotalAmount())/no_of_people;
        }
};

class ExactSplit:public SpliteExpense{
    private:
        int no_of_people;
        vector<int> amounts;
    public:
        ExactSplit(int totalAmt,int n,vector<int> &amounts):SpliteExpense(totalAmt),no_of_people(n),amounts(amounts){}

        double split() override{
            if(no_of_people<=0){
                cout<<"Number of People want to be atleast 2 !..."<<endl;
                return 0.0;
            }
            double currAmount=0.0;
            for(int amount:amounts){
                currAmount+=amount;
            }

            if(round(currAmount)==getTotalAmount()){
                return 0.0;
            }
            else if(round(currAmount)>getTotalAmount()){
                cout<<"Amount Exceeded the total ! ... Keep the remaining"<<endl;
                return round(currAmount)-getTotalAmount();
            }
            else{
                cout<<"More money needed..."<<endl;
                return getTotalAmount()-round(currAmount);
            }
        }
};

class PercentageSplit:public SpliteExpense{
    private:
        int no_of_people;
        unordered_map<string,int> percentages;
    public:
        PercentageSplit(int totalAmount,int n,unordered_map<string,int> &pert):SpliteExpense(totalAmount),no_of_people(n),percentages(pert){}

        double split() override{
            if(no_of_people<=0){
                cout<<"Number of People want to be atleast 2 !..."<<endl;
                return 0.0;
            }

            int totalPercent=0;
            for(const auto& it:percentages){
                totalPercent+=it.second;
            }
            if(totalPercent<100){
                cout<<"Add Some person or Increase the Percentage share of each individual"<<endl;
                cout<<"Still require "<<100-totalPercent<<"%"<<endl;
                return -1.0;
            }
            if(totalPercent>100){
                cout<<"Percentage Split exceeded 100% , make sure to enter within 100%"<<endl;
                return -1.0;
            }

            double PercentageTotal=0.0;
            double totalAmount=getTotalAmount();
            cout<<"Amount Each Individual want to Pay : "<<endl;

            for(const auto& it:percentages){
                double amount=(it.second/100.0)*totalAmount;
                cout<<it.first<<"  :  "<<fixed<<setprecision(2)<<amount<<endl;
                PercentageTotal+=amount;
            }
            cout<<"Remaining Amount required : "<<totalAmount-PercentageTotal<<endl;
            return 0.0;
        }
};

class SplitGateway{
    public:
        void split(){
            cout<<"Split Type :\n1)Equal Split\n2)Exact Split\n3)Percentage Split"<<endl;
            cout<<"Enter the type of split required :";
            int sptype;
            cin>>sptype;

            int tamount;
            int nofp;

            cout<<"Enter Total Amount and Number Of Persons :";
            cin>>tamount>>nofp;

            if(tamount<=0){
                cout<<"Amount must be greater than 0...";
                return;
            }

            switch(sptype){
                case 1:{
                    unique_ptr<SpliteExpense> ob1=make_unique<EqualSplit>(tamount,nofp);
                    cout<<"Everyone wants to Pay : $"<<ob1->split()<<endl;
                    break;
                }
                case 2:{
                    vector<int> amounts(nofp);
                    for(int i=0;i<nofp;i++){
                        cout<<"Enter the share of "<<i+1<<" : ";
                        cin>>amounts[i];
                        cout<<endl;
                    }
                    unique_ptr<SpliteExpense> ob2=make_unique<ExactSplit>(tamount,nofp,amounts);
                    cout<<ob2->split()<<endl;
                    break;
                }
                case 3:{
                    unordered_map<string,int> peopleWithShare; //Name , share percentage
                    cout<<"Percentages must be a whole number [Eg : 10,15 Allowed| 10.5,5.5 Not Allowed]"<<endl;
                    for(int i=0;i<nofp;i++){
                        cout<<"Enter the name of "<<i+1<<" Person :";
                        string tname;
                        cin>>tname;
                        cout<<"Enter "<<tname<<" share percentage :";
                        int tper;
                        cin>>tper;

                        if(peopleWithShare.count(tname)<=0){
                            peopleWithShare[tname]=tper;
                        }
                        else{
                            cout<<"Existing Share of "<<tname<<" is overwritten"<<endl;
                            peopleWithShare[tname]=tper;
                        }
                    }
                    
                    unique_ptr<SpliteExpense> ob3=make_unique<PercentageSplit>(tamount,nofp,peopleWithShare);
                    ob3->split();
                    break;
                }
                default:
                    cout<<"Choose a suitable Split type ...."<<endl;
            }
        }
};

int main(){
    SplitGateway s1;
    s1.split();
    return 0;
}