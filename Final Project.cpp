//Jessica Turner
//Final Project
//Using doubly linked lists to store information about Star Trek: The Next Generation season 1
//Synopsis of episode, who is the antagonist of the episode, and who "saved the day"



#include <iostream>
#include <fstream>
#include <iomanip>
#include <queue>
#include<algorithm>
using namespace std;



//global variables to make my life easier
int picard, data, wesley, yar, beverly, riker, troi, love, jameson, forge, worf, communication;


//struct to create a node
struct node{


	string episode;
	string title;
	string synopsis;
	string antagonist;
	string savior;
	
	struct node *next;
	struct node *prev;
	
	
};



//function to find instances of character names and keep track of savior moments
void findNames(queue<string> &names){
	
	int value;
	
	string strPicard = "Picard"; //1
	string strData = "Data";     //2
	string strWes = "Wesley";    //3
	string strYar = "Yar";       //4
	string strBev = "Beverly";   //5
	string strRiker = "Riker";   //6
	string strTroi = "Troi";     //7
	string strLove = "Love";     //8
	string strJames = "Jameson"; //9
	string strForge = "Forge";   //10
	string strWorf = "Worf";     //11
	string strTalk = "Communication"; //12
	
	size_t found = names.front().find(strPicard);
	if (found != string::npos){
		picard++;
	}
	
	found = names.front().find(strData);
	if (found != string::npos){
		data++;
	}
	
	found = names.front().find(strWes);
	if (found != string::npos){
		wesley++;
	}
	
	found = names.front().find(strYar);
	if (found != string::npos){
		yar++;
	}
	
	found = names.front().find(strBev);
	if (found != string::npos){
		beverly++;
	}
	
	found = names.front().find(strRiker);
	if (found != string::npos){
		riker++;
	}
	
	found = names.front().find(strTroi);
	if (found != string::npos){
		troi++;
	}
	
	found = names.front().find(strLove);
	if (found != string::npos){
		love++;
	}
	
	found = names.front().find(strJames);
	if (found != string::npos){
		jameson++;
	}
	
	found = names.front().find(strForge);
	if (found != string::npos){
		forge++;
	}
	
	found = names.front().find(strWorf);
	if (found != string::npos){
		worf++;
	}
	
	
	found = names.front().find(strTalk);
	if (found != string::npos){
		communication++;
	}
	

}






///////////////////////////////

int main(){
	
	

	
	
	//pointers 
	struct node *start = NULL;
	struct node *current = NULL;

	
	
	//store file information line by line

	ifstream data_file;
	
	queue<string> test;
	
	string info;
	data_file.open("StarTrek.txt", ios::in);
	
	if (data_file.is_open()){
		string info;
		
		while (getline(data_file, info)){

			test.push(info);
		//	cout << info << "\n";

		}
		data_file.close();
	}
	

//take queue info and put into loop to create nodes and info
//testing
	
	struct node *newNode = new node;
	
	newNode->episode = test.front();
	test.pop();
	
	newNode->title = test.front();
	test.pop();
	
	newNode->synopsis = test.front();
	test.pop();
	
	newNode->antagonist = test.front();
	test.pop();
	
	newNode->savior = test.front();
	findNames(test);
	test.pop();
	
	start = newNode;
	current = newNode;
	
	
	//loop to create linked list
	while (!test.empty()){
		
		struct node *newNode = new node;
		
		newNode->episode = test.front();
		test.pop();
	
		newNode->title = test.front();
		test.pop();
		
		newNode->synopsis = test.front();
		test.pop();
		
		newNode->antagonist = test.front();
		test.pop();
		
		newNode->savior = test.front();
		findNames(test);
		test.pop();
		
		current->next = newNode;
		newNode->prev = current;
		current = newNode;
		
	}
	
	
	current = start;
	
	//test
	//cout<<start->next->next->prev->savior;
	
	int episode;
	int counter = 1;
	
	//setting temp to first episode to allow for traversal tracking
	int temp = 1;
	
	cout<<"\nThere are 25 episodes in the first season of Star Trek: The Next Generation.";
	cout<<"\nWhich episode would you like to view the information on?\nEpisode: ";
	cin>>episode;
	
	//fail clearing
	while (episode < 1 || cin.fail() || episode > 25){
		cin.clear();
		cin.ignore(100, '\n');
		cout<<"\n\nPlease enter a valid number 1-25: ";
		cin>>episode;
		
	}
	
	

	
	while (episode != 99){
		
		//for if the user chooses an episode that a larger number than the current episode
		if ((episode < temp) && counter != episode){
			
			while (counter != episode){
				current = current->prev;
				counter--;
				
			}
			
		}
		
		//for if the user chooses an episode that is a smaller number than the current episode
		if ((episode > temp) && counter != episode){
			
			while (counter != episode){
				current = current->next;
				counter++;
			}
			
		}
		
		temp = episode;
		
		cout<< "\n" << current->episode;
		cout<< "\n" << current->title;
		cout<< "\n" << current->synopsis;
		cout<< "\n" << current->antagonist;
		cout<< "\n" << current->savior;
		
		cout<<"\n\nWould you like to view another episode?\nType the episode number, or type 99 to exit: ";
		cin>>episode; 
		
		while (episode < 1 || (episode > 25 && episode != 99) || cin.fail()){
			
			cin.clear();
			cin.ignore(100,'\n');
			cout<<"\nPlease enter a number 1-25 or enter 99 to exit: ";
			cin>>episode;
			
		}
		
		
	}
	
	
	//picard, data, wesley, yar, beverly, riker, troi, love, jameson, forge, worf, communication
	
	cout<<"\n\nHow many times someone has saved the day:";
	cout<<"\nJean-Luc Picard: " << picard;
	cout<<"\nData: " << data;
	cout<<"\nWesley Crusher: " << wesley;
	cout<<"\nTasha Yar: " << yar;
	cout<<"\nBeverly Crusher: " << beverly;
	cout<<"\nWilliam Riker: " << riker;
	cout<<"\nDeanna Troi: " << troi;
	cout<<"\nThe concept of love: " << love;
	cout<<"\nMark Jameson: " << jameson;
	cout<<"\nGeordi La Forge: " << forge;
	cout<<"\nWorf: " << worf;
	cout<<"\nJust communicating: " << communication;
	
	cout<<"\n\nAnd the best character is.........";
	cout<<"\nData, because I like him the most";

}













