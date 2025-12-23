#include<iostream>
#include<vector>
#include<conio.h>
#include<string>
#include<fstream>
#include<sstream>
using namespace std;
class Account{
    protected:
        string cnic;
        string name;
        string city;
        long int phone;
        string account_num;
        double amount;
        string pin;
    public:
        void setcnic()
        {
            cout<<"Enter CNIC:";
            cin>>cnic;
        }
        void setname()
        {
            cout<<"Enter Name:";
            cin>>name;
        }
        void setcity()
        {
            cout<<"Enter City:";
            cin>>city;
        }
        void setaccount_num()
        {
            cout<<"Enter Account Number:";
            cin>>account_num;
        }
        void setamount()
        {
            int a;
            cout<<"Enter amount(more than 1000):";
            cin>>a;
            if(a>1000)
            {
            amount=a;
            }
            else {
                cout<<"Enter amount greater than 1000\n";
                setamount();
            }            
        }
        void setphone()
        {
            cout<<"Enter Phone Number:";
            cin>>phone;
        }
        void setpin()
		{
		    char c;
		    pin="";  
		    cout<<"Enter PIN (4 digits): ";
		    while(pin.length()<4)
		    {
		        c=getch();
		        if(isdigit(c))
			 	{
		            pin+=c;
		            cout<<"*";
		        }
		    }
		    cout<<endl;
		}
        Account()
        {
            
        }
        };
class SavAcc:public Account{
    private:
        string type;
    public:
        SavAcc():Account()
        {
            type="Savings Account";
            p:
            	setname();
            	setcnic();
            	setaccount_num();
            	setcity();
            	setphone();
            	setamount();
            	setpin();
            	system("cls");
            	display();
            cout<<"Review the information carefully\n";
            char c;
            cout<<"Enter 1 to proceed and 0 to Re-enter\n";
            cin>>c;
            if(c=='1')
            {
			}
			else if(c=='0')
			{
				system("cls");
				goto p;	
			}
			else
			{
				system("cls");
				cout<<"Invalid Input!";
				goto p;
			}
        }
        void deposit()
        {
        	double dep;
        	cout<<"Enter Amount=";
        	cin>>dep;
        	if(dep>0)
        	{
        		amount+=dep;
        		cout<<"Tranaction Successfully done\n";
			}
			else
			{
				cout<<"Invalid amount!\n";
				deposit();
			}
		}
		void withdraw()
		{
			double a;
			cout<<"Enter Amount=";
			cin>>a;
			if(a>0)
			{
				if(a<amount&&amount-a>5000)
				{
				amount-=a;
				cout<<"Tranaction Successfully done\n";
				}
				else
				{
					cout<<"Insufficent Amount For This Transaction!\n";
					withdraw();
				}
			}
			else
			{
				cout<<"Invalid amount!\n";
				withdraw();
			}
		}
		void display()
		{
			system("cls");
			cout<<"Account Info:\n";
			cout<<"Account Number= "<<account_num<<endl;
			cout<<"Account Type= "<<type<<endl;
			cout<<"Name= "<<name<<endl;
			cout<<"CNIC= "<<cnic;
			cout<<"Amount= "<<amount<<endl;
			cout<<"Phone Number= "<<phone<<endl;
			cout<<"City= "<<city<<endl;
		}
	friend int checksav(vector<SavAcc>sav,string a,string p);
	friend bool del_savacc(vector<SavAcc>&sav,string a);
	friend void writesavacc(vector<SavAcc>sav);
	friend bool searchsavacc(vector<SavAcc>sav,string a);
};
int checksav(vector<SavAcc>sav,string a,string p)
{
	int index=-1;
	for(int i=0;i<sav.size();i++)
	{
		if(sav[i].account_num==a&&sav[i].pin==p)
		{
			index=i;
		}
	}
	return index;
}
bool del_savacc(vector<SavAcc>&sav,string a)
{
	bool found=false;
	for(int i=0;i<sav.size();i++)
	{
		if(sav[i].account_num==a)
		{
			sav.erase(sav.begin()+i);
			found=true;
			break;
		}
	}
	return found;
}
void writesavacc(vector<SavAcc>sav)
{
	ofstream outfile("Accounts.txt");
	for(int i=0;i<sav.size();i++)
	{
		
		outfile<<"Account Number= "<<sav[i].account_num<<endl;
		outfile<<"Account Type= "<<sav[i].type<<endl;
		outfile<<"Name= "<<sav[i].name<<endl;
		outfile<<"CNIC= "<<sav[i].cnic<<endl;
		outfile<<"Amount= "<<sav[i].amount<<endl;
		outfile<<"Phone Number= "<<sav[i].phone<<endl;
		outfile<<"City= "<<sav[i].city<<endl<<endl;
		outfile<<"PIN= "<<sav[i].pin<<endl<<endl;
	}
	outfile.close();
}
bool searchsavacc(vector<SavAcc>sav,string a){
	bool found=false;
	for(int i=0;i<sav.size();i++)
	{
		if(a==sav[i].account_num)
		{
			sav[i].display();
			found=true;
			break;
		}
	}
	return found;
}
class CurAcc:public Account{
    private:
        string type;
    public:
        CurAcc():Account()
        {
            type="Current Account";
            p:
            	setname();
            	setcnic();
            	setaccount_num();
            	setcity();
            	setphone();
            	setamount();
            	setpin();
            	system("cls");
            	display();
            cout<<"Review the information carefully\n";
            char c;
            cout<<"Enter 1 to proceed and 0 to Re-enter\n";
            cin>>c;
            if(c=='1')
            {
			}
			else if(c=='0')
			{
				system("cls");
				goto p;
			}
			else
			{
				cout<<"Invalid Input!";
				goto p;
			}
        }
        void deposit()
        {
        	double dep;
        	cout<<"Enter Amount=";
        	cin>>dep;
        	if(dep>0)
        	{
        		amount+=dep;
        		cout<<"Tranaction Successfully done\n";
			}
			else
			{
				cout<<"Invalid amount!\n";
				deposit();
			}
		}
		void withdraw()
		{
			double a;
			cout<<"Enter Amount=";
			cin>>a;
			if(a<amount&&a>0&&amount-a>10000)
			{
				amount-=a;
				cout<<"Tranaction Successfully done\n";
			}
			else
			{
				cout<<"Invalid amount!\n";
				withdraw();
			}
		}
		void display()
		{
			cout<<"Account Info:\n";
			cout<<"Account Number= "<<account_num<<endl;
			cout<<"Account Type= "<<type<<endl;
			cout<<"Name= "<<name<<endl;
			cout<<"CNIC= "<<cnic;
			cout<<"Amount= "<<amount<<endl;
			cout<<"Phone Number= "<<phone<<endl;
			cout<<"City= "<<city<<endl;
		}
friend int checkcur(vector<CurAcc>cur,string a,string p);
friend bool del_curacc(vector<CurAcc>&cur,string a);
friend void writecuracc(vector<CurAcc>cur);
friend bool searchcuracc(vector<CurAcc>cur,string a);
};
int checkcur(vector<CurAcc>cur,string a,string p)
{
	int index=-1;
	for(int i=0;i<cur.size();i++)
	{
		if(cur[i].account_num==a&&cur[i].pin==p)
		{
			index=i;
		}
	}
	return index;
}
bool del_curacc(vector<CurAcc>&cur,string a)
{
	bool found=false;
	for(int i=0;i<cur.size();i++)
	{
		if(cur[i].account_num==a)
		{
			cur.erase(cur.begin()+i);
			found=true;
			break;
		}
	}
	return found;
}
void writecuracc(vector<CurAcc>cur)
{
	ofstream outfile("Accounts.txt",ios::app);
	for(int i=0;i<cur.size();i++)
	{
		outfile<<"Account Number= "<<cur[i].account_num<<endl;
		outfile<<"Account Type= "<<cur[i].type<<endl;
		outfile<<"Name= "<<cur[i].name<<endl;
		outfile<<"CNIC= "<<cur[i].cnic<<endl;
		outfile<<"Amount= "<<cur[i].amount<<endl;
		outfile<<"Phone Number= "<<cur[i].phone<<endl;
		outfile<<"City= "<<cur[i].city<<endl;
		outfile<<"PIN= "<<cur[i].pin<<endl<<endl;
	}
	outfile.close();
}
bool searchcuracc(vector<CurAcc>cur,string a){
	bool found=false;
	for(int i=0;i<cur.size();i++)
	{
		if(a==cur[i].account_num)
		{
			cur[i].display();
			found=true;
			break;
		}
	}
	return found;
}
class Admin
{
	private:
		string email;
		string admin_pin;
	public:
		void setemail()
		{
			cout<<"Enter Email:";
			cin>>email;
		}
		void setadmin_pin()
		{
			char c;
			cout<<"Enter PIN:";
			admin_pin="";
			p:
				c=getch();
				cout<<"*";
				admin_pin+=c;
				if(admin_pin.length()!=4)
				{
					goto p;
				}
		}
		void modify_admin()
		{
			setemail();
			setadmin_pin();
		}
		Admin()
		{
			email="Admin@gmail.com";
			admin_pin="3434";
		}
		bool adminauthen(string p,string e)
		{
			if(email==e&&admin_pin==p)
			{
				return true;
			}
			else
			{
				return false;
			}
		}
};
class ATM{
	private:
		vector<SavAcc>savacc;
		Admin admin;
		vector<CurAcc>curacc;
	public:
		ATM(){}	
		void customer_service(int,string);
		int authenticate();
		void admin_service();
		void process()
		{
			char c;
			system("cls");
			cout<<"\n\t\t\t\t\t\tWELCOME TO THE ATM ";
			cout<<"MAINMENU\n\n";
			cout<<"_________________________________________\n";
			cout<<"1. Customer Login\n2. Admin Login\n3. Exit ATM\n";
			cout<<"_________________________________________\n";
			cout<<"Enter the Service:";
			cin>>c;
			switch(c)
			{
				case '1':
					{
						system("cls");
						int sav_index,cur_index,index=-1;
						string a,p,typ="";
						char c;
						while(true)
						{
							cout<<"Enter Account number= ";
						    cin>>a;
						    cout<<"Enter PIN (4 digits): ";
						    p=""; 
						    while(p.length()<4)
						    {
						        c=getch();
						        if(isdigit(c)){
						            p+=c;
						            cout<<"*";
						        }
						    }
						    cout<<endl;
							sav_index=checksav(savacc,a,p);
							cur_index=checkcur(curacc,a,p);
							if(sav_index!=-1)
							{
								index=sav_index;
								typ="savings";
							}
							if(cur_index!=-1)
							{
								index=cur_index;
								typ="current";
							}
							if(index!=-1)
							{
								system("cls");
								customer_service(index,typ);
							}
							else
							{
								system("cls");
								cout<<"\nInvalid Account Number or PIN.Please Try Again\n";
								continue;
							}
						}
						break;
					}
				case '2':
				{
					bool verification=true;
					char c;
					system("cls");
					string e,p;
					do{
						cout<<"Enter Email: ";
						cin>>e;
						cout<<"Enter PIN: ";
						p="";
						do{
							c=getch();
							p+=c;
							cout<<"*";
						}while(p.length()!=4);
						if(admin.adminauthen(p,e)){
						admin_service();
						}
						else{
							cout<<"\nInvalid Email or PIN.Please Try Again\n";
							verification=false;
						}
					}while(verification==false);
					break;
				}
				case '3':
				{
					writesavacc(savacc);
					writecuracc(curacc);
					system("cls");
					cout<<"ATM Exited!\n";
					exit(0);
					break;
				}
				default:
				{
					system("cls");
					cout<<"Invalid Input!\n";
					process();
				}
			}
		}
};
void ATM::admin_service()
{
	char c;
	do{
	system("cls");
	cout<<"\t\t\t\tWelcome to Admin Menu\n";
	cout<<"___________________________________\n";
	cout<<"1. Add Account\n2. Delete Account\n3. View Accounts\n4. Search an Account\n5. Change Admin Details\n6. Back To MainMenu\n";
	cout<<"___________________________________\n";
	cout<<"Enter the Service you Need:";
	cin>>c;
	switch(c)
	{
		case '1':{
			char acc;
			start:
			system("cls");
			cout<<"1. Current Account\n2. Savings Account\n";
			cin>>acc;
			if(acc=='2')
			{
				savacc.push_back(SavAcc());
				
			}
			else if(acc=='1')
			{
				curacc.push_back(CurAcc());
			}
			else
			{
				cout<<"Invalid Input!Please Try Again"<<endl;
				goto start;
			}
			system("cls");
			cout<<"Account Added Successfully\n";
			cout<<"Press any Key To continue\n";
			getch();
			break;
		}
		case '2':{
			system("cls");
			string acc;
			cout<<"Enter Account Number to Delete:";
			cin>>acc;
			if(del_curacc(curacc,acc))
			{
				cout<<"Account Deleted Suceesfully!\n";
			}
			else if(del_savacc(savacc,acc))
			{
				cout<<"Account Deleted Suceesfully!\n";	
			}
			else
			{
				cout<<"Account Not Found!\n";
			}
			cout<<"Press any key to continue\n";
			getch();
			break;
		}
		case '3':{
			for(int i=0;i<savacc.size();i++)
			{
				savacc[i].display();
			}
			for(int i=0;i<curacc.size();i++)
			{
				curacc[i].display();
			}
			getch();
			break;
		}
		case '4':{
			system("cls");
			string a;
			cout<<"Enter Accounts to search: ";
			cin>>a;
			if(searchsavacc(savacc,a)||searchcuracc(curacc,a))
			{
				cout<<"Press any key to go back\n";
				getch();
				system("cls");
			}
			else
			{
				cout<<"Account Not Found!\n";
				getch();
				system("cls");
			}
			break;
		}
		case '5':
			{
				admin.modify_admin();
				system("cls");
			}
		case '6':
		{
			process();
			break;
		}
		default:{
			cout<<"\nInvalid input!Please Try again\n";
		}
	}
	}while(c!='6');	
}
void ATM::customer_service(int index,string typ)
{
	char c;
	system("cls");
	cout<<"\t\t\t\t\t\tWelcome to Customer Login\n";
	cout<<"___________________________________\n";
	cout<<"1. Deposit Amount\n2. Withdraw Amount\n3. View Account Details\n4. Back To MainMenu\n";
	cout<<"___________________________________\n";
	cout<<"Enter the Service you Need: ";
	cin>>c;
	switch(c)
	{
		case '1':{
			if(typ=="Savings")
			{
				savacc[index].deposit();
			}
			else
			{
				curacc[index].deposit();
			}
			customer_service(index,typ);
			break;
		}
		case '2':{
			if(typ=="Savings")
			{
				savacc[index].withdraw();
			}
			else
			{
				curacc[index].withdraw();
			}
			customer_service(index,typ);
			break;
		}
		case '3':{
			if(typ=="Savings")
			{
				savacc[index].display();
			}
			else
			{
				curacc[index].display();
			}
			break;
			customer_service(index,typ);
		}
		case '4':{
			process();
			break;
		}
		default:{
			cout<<"Invalid Input!Please try again\n";
			customer_service(index,typ);
			break;
		}
	}
}
int main()
{
	system("color A");
    ATM a;
    a.process();
    return 0;
}

