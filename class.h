#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <queue>
#include <tuple>
#include <algorithm>

using namespace std;

class SR{
	private:
		string name;
		string id;
		int year;
	public:
		vector<string> cC;
		vector<string> eC;
		vector<string> wC;
		vector<char> filledSlots;
		SR(string s = "", string id = "", int y = 0){
			this->name = s;
			this->id = id;
			this->year = y;
		}
		string ID(){
			return this->id;
		}
		void addTocC(string);
		void addTowC(string);
		void addToeC(string);
		void addToSlot(char);
		int checkSlot(char);
		void remove(string, char);

};

class CR{
	private:
		string name;
		string id;
		int cred;
		int cap;
		vector<string> prereq;
		char slot;
		int remCap;
		vector<string> enrolled;
		void addToEnrolled(string);
	public:
		queue<string>  waitList;
		CR(string s = "", string id = "", int cred = 0, int cap = 0, char slot = '\0'){
			this->name = s;
			this->id = id;
			this->cred = cred;
			this->cap = cap;
			this->slot = slot;
			this->remCap = cap;
		}
		string ID(){
			return this->id;
		}
		void addToPre(string);
		void enroll(SR&);
		void print();
		void drop(SR&);
		bool checkPre(SR&);
		vector<string> Pre(){
			return this->prereq;
		}
		char Slot(){
			return this->slot;
		}
};

bool b(map<string, SR>&, string);
bool b(map<string, CR>&, string);
