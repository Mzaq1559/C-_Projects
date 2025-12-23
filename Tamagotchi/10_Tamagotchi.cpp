#include<iostream>
#include<cstdlib>
#include<ctime>
#include<string>
using namespace std;
class Pet{
	protected:
		string name;
		int hunger;
		int energy;
		int cleanliness;
		int happiness;
	public:
	 Pet(string n){
	 	name=n;
	 	hunger=50;
	 	energy=50;
	 	cleanliness=50;
	 	happiness=50;
	 }
	 virtual void feed()=0;
	 virtual void play()=0;
	 virtual void mimic()=0;
	 virtual void clean(){
	 	cleanliness+=15;
	 	if(cleanliness>100){
	 		cleanliness=100;
		 }
		cout<<name<<" is clean now"<<endl;
	 }
	 void showstatus(){
	 	cout<<endl;
	 	cout<<"status of "<<name<<" is"<<endl;
	 	cout<<endl;
	 	cout<<"Hunger level :"<<hunger<<endl;
	 	cout<<"Energy level is :"<<energy<<endl;
	 	cout<<"Cleanliness level is :"<<cleanliness<<endl;
	 	cout<<"Happiness level is :"<<happiness<<endl;
	 	if (happiness<30|| energy<30){
	 		cout<<"your pet is dead"<<endl;
		 }
		 else{
		 	cout<<endl;
		 	cout<<name<<" is alive and kicking"<<endl;
		 }
	 }
	 virtual ~Pet(){}
};
class Dog:public Pet{
	public:
		Dog(string dogname):Pet(dogname){}
		void feed ()override{
			int choice;
			cout<<"what you want to feed you Pet. Choose from the following"<<endl;
			cout<<"1.meat (+20 points)"<<endl;
			cout<<"2.treat (+15 points)"<<endl;
			cout<<"3.random stuff (+5 points)"<<endl;
			cout<<"enter your choice "<<endl;
			cin>>choice;
				while(cin.fail()||choice!=1&&choice!=2&&choice!=3){
            		cout<<"Your entered the wrong choice pleaes enter again"<<endl;
            		cin.clear();
            		cin.ignore(50,'\n');
            		cout<<"your choice is "<<endl;
            		cin>>choice;
              }	
			if(choice==1){
				hunger+=20;
				energy+=25;
				happiness+=15;
			}
			 else if(choice==2){
				hunger+=15;
				energy+=10;
				happiness+=10;
			}
			else if(choice==3){
				hunger+=5;
				energy+=10;
				happiness+=10;
			}	
			else{
				cout<<"Invalid user choice"<<endl;
				return;
			}
			if(hunger>100){
				hunger=100;
			}
			if(energy>100){
				energy=100;
			}
			if(happiness>100){
				happiness=100;
			}
		cout<<name<<" had his meal"<<endl;
		}
		void play ()override{
			int choice;
			cout<<"Enter the choice of your game"<<endl;
			cout<<"1.Simple Running"<<endl;
			cout<<"2.Rock, Paper and scissors"<<endl;
			cin>>choice;
			if(choice==1){
				cout<<"You choose Simple Running"<<endl;
				hunger-=10;
				energy-=15;
				happiness+=15;
			}
			else if(choice==2){ 
			int n;
			do{
				n=1;
				int c;
				cout << "\nLet's play Rock, Paper, Scissors!" << endl;
        int user, petChoice;
        string exitGame;
        srand(time(0));
        string choice[] = {"Rock", "Paper", "Scissors"};
        cout << "ROCK PAPER SCISSORS! LET'S PLAY IT!\n";
        cout << "1. Rock \n2. Paper \n3. Scissors \n";
        cout << "Enter your choice (1,2,3): ";
        cin >> user; 
        while (cin.fail() || user < 1 || user > 3) {
            cout << "Invalid choice, enter a valid number: ";
            cin.clear();
            cin.ignore(50, '\n');
            cin >> user;
        }
        petChoice = (rand() % 3) + 1;
        cout << "The choice of user is: " << choice[user - 1] << endl;
        cout << "The choice of pet is: " << choice[petChoice - 1] << endl; 
        if (user == petChoice) {
            cout << "it's a tie\n";
            happiness += 10;
        } else if ((user == 1 && petChoice == 3) || (user == 2 && petChoice == 1) || (user == 3 && petChoice == 2)) {
            cout << "Congratulations! you won\n";
            happiness += 20;
        } else {
            cout << "Too Bad! the pet won\n";
            happiness += 5;
        }
        cout<<"if you want to end the game enter 1 "<<endl;
        cin>>c;
        
        if(c==1){
        	break;
		}
		n++;
			}while(n<=5);
			 energy -= 25;
        hunger += 20;
        cleanliness -= 15;
        if (happiness > 100){
        	happiness = 100;
		}
        if (energy < 0) {
        	energy = 0;
		}
        if (hunger > 100) {
        	hunger = 100;
		}
        if (cleanliness < 0) 
		{
		cleanliness = 0;	
		}}
		}
void mimic() override{
			int n;
		do{
		   int	c;
			n=1;
	     cin.ignore();
		 string userinput;
		 cout<<"Say anything you want"<<endl;
		 getline(cin,userinput);
		 cout<<name<<" says "<<userinput<<endl;
		 cout<<endl;
		 cout<<"if you want to exit enter 1 otherwise its okay"<<endl;
		 cin>>c;
		 while(cin.fail()||c!=1&&c!=0){
		 	cout<<"Invalis entry please enter valis entry"<<endl;
		 	cin.clear();
		 	cin.ignore(50,'\n');
		 	cin>>c;
		 }
		 if(c==1){
		 	break;
		 }
		}
		while(n<=5);
		happiness+=15;
		 energy+=10;
		 hunger-=10;
		 cleanliness-=10;
		}};
class cat:public Pet{
	public:
    cat(string catname):Pet(catname){}
    void feed ()override{
    	int choice;
    	cout<<"enter the choice of what you want to feed you cat"<<endl;
    	cout<<"1.Milk (+25 points)"<<endl;
    	cout<<"2.Fish (+30 points)"<<endl;
    	cout<<"3.treat (+20 points)"<<endl;
    	cin>>choice;
    		while(cin.fail()||choice!=1&&choice!=2&&choice!=3){
            		cout<<"Your entered the wrong choice pleaes enter again"<<endl;
            		cin.clear();
            		cin.ignore(50,'\n');
            		cout<<"your choice is "<<endl;
            		cin>>choice;
              }if(choice==1){
    		hunger+=25;
    		energy+=30;
    		happiness+=25;
		}
		else if(choice==2){
    		hunger+=30;
    		energy+=35;
    		happiness+=30;
		}
		else if(choice==3){
    		hunger+=20;
    		energy+=20;
    		happiness+=15;
		}
		else{
			cout<<"Invalid choice"<<endl;
			return;
		}
			if(hunger>100){
				hunger=100;
			}
			if(energy>100){
				energy=100;
			}
			if(happiness>100){
				happiness=100;
			}
		cout<<name<<" had his meal"<<endl;
	}
	void play ()override{
			int choice;
			string exitgame;
			cout<<"Enter the choice of your game"<<endl;
			cout<<"1.Playing with laser"<<endl;
			cout<<"2.Guessing the number"<<endl;
			cin>>choice;
			if(choice==1){
				cout<<"You choose playing with laser"<<endl;
				hunger-=10;
				energy-=15;
				happiness+=15;
			}
			else if(choice==2){
			int userGuess,petChoice;
	          cout<<"Welcome to the guessing game"<<endl;
            	cout<<"Enter any number you want from 1 to 50"<<endl;
           	int attempts=0;
	       srand(time(0));
		 petChoice = (rand() % 50) + 1;
         do{
      	cin>>userGuess;	
		attempts++;
      	while (cin.fail() || userGuess < 1 || userGuess > 50) {
            cout << "Invalid choice, enter a valid number: ";
            cin.clear();
            cin.ignore(50, '\n');
            cin >> userGuess;
        }    
        if(userGuess==petChoice){
        	cout<<"Yeah!!!! you guessed the correct number"<<endl;
        	cout<<"You guessed the corect number in "<<attempts<<" attempts"<<endl;
		}
		else if(userGuess>petChoice){
			cout<<"your number is greater than pet choice"<<endl;
			cout<<"Enter again"<<endl;
		}
       else{
       	cout<<"your number is less than pets choice"<<endl;
       	cout<<"Enter again"<<endl;
	   }
	  }
	  while(userGuess !=petChoice);
			}
			happiness+=30;
                                energy-=25;
		cleanliness-=10;
		hunger-=30;
	
        if (happiness > 100){
        	happiness = 100;
		}
        if (energy < 0) {
        	energy = 0;
		}
        if (hunger > 100) {
        	hunger = 100;
		}
        if (cleanliness < 0) 
		{
		cleanliness = 0;	
		}
			}
		void mimic() override{
			int n;
	    do{
	    	int c;
	    	n=1;
	     cin.ignore();
		 string userinput;
		 cout<<"Say anything you want"<<endl;
		 getline(cin,userinput);
		 cout<<name<<" says "<<userinput<<endl;
		 cout<<"If you don't want to play again eneter 1, otherwise it's okay"<<endl;
		 cin>>c;
		 while(cin.fail()||c!=1&&c!=0){
		 	cout<<"Invalid entry please enter valid input"<<endl;
		 	cin.clear();
		 	cin.ignore(50,'\n');
		 	cin>>c;
		 }
		 if(c==1){
		 	break;
		 }
		}
		while(n<=5);
		happiness+=15;
		 energy+=20;
		 hunger-=20;
		 cleanliness-=10;
		}	
};
int main() {
    bool playagain = true;

    while (playagain) {
        Pet* pet = NULL;
        int choice;
        cout << " Virtual Pet Simulator" << endl;
        cout << "Choose your pet:" << endl;
        cout << "1. Dog\n2. Cat" << endl;
        cout << "Enter your choice: ";
        cin >> choice;
        while(cin.fail()||choice!=1&&choice!=2){
        	cout<<"enter valid input"<<endl;
        	cin.clear();
        	cin.ignore(50,'\n');
        	cout<<"Enter your choice"<<endl;
        	cin>>choice;}
        cout << "Enter your pet's name: ";
        string petName;
        cin >> petName;
        if (choice == 1) {
            pet = new Dog(petName);
        }
        else if (choice == 2) {
            pet = new cat(petName);
        }
        else {
            cout << "Invalid pet choice. Exiting..." << endl;
            return 0;
        }
        pet->showstatus();
        bool game = true;
        while (game) {
            cout << "\nChoose an action:" << endl;
            cout << "1. Feed\n2. Play\n3. Clean\n4. mimic\n5. show status\n6. Exit" << endl;
            cout << "Enter your choice: ";
            int action;
            cin >> action;
            	while(cin.fail()||action!=1&&action!=2&&action!=3&&action!=4&&action!=5&&action!=6){
            		cout<<"Your entered the wrong choice please enter again"<<endl;
            		cin.clear();
            		cin.ignore(50,'\n');
            		cout<<"Your choice is "<<endl;
            		cin>>action;
              }
            switch (action) {
            case 1:
                pet->feed();
                pet->showstatus();
                break;
            case 2:
                pet->play();
                pet->showstatus();
                break;
            case 3:
                pet->clean();
                pet->showstatus();
                break;
            case 4:
            	pet->mimic();
            	pet->showstatus();
            	break;
            case 5:
                pet->showstatus();
                break;
            case 6:
                game = false;
                break;
            default:
                cout << "Invalid action choice." << endl;
            }
        }
        delete pet;
        cout << "\nDo you want to play again? Enter '1' for 'yes' and any other key for 'no': ";
        int again;
        cin >> again;
        if (again != 1) {
            playagain = false; }  
            }

    cout << "Thanks for playing Virtual Pet Simulator!" << endl;
    system("pause");
    return 0;
    }

