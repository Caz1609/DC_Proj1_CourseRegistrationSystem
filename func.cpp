#include "class.h"
using namespace std;

int bfs(map<string, CR> Courses, string s, string e){
	if(Courses[s].Slot() == Courses[e].Slot())
		return -1;
	vector<string> pre, visited;
	vector<char> temp = {Courses[s].Slot(), Courses[e].Slot()};
	string c;
	queue<tuple<string, vector<char>, int>> q;
	int t, dis;
	q.push(make_tuple(s, temp, 2));
	while(!q.empty()){
		temp = get<1>(q.front());
		dis = get<2>(q.front());
		c = get<0>(q.front());
		visited.push_back(c);
		q.pop();
		pre = Courses[c].Pre();
		t = pre.size();
		for(int i = 0; i < t; i++){
			if(pre[i] == e)
				return dis;
			if(find(temp.begin(), temp.end(), Courses[pre[i]].Slot()) == temp.end() && find(visited.begin(), visited.end(), pre[i]) == visited.end()){
				temp.push_back(Courses[c].Slot());
				q.push(make_tuple(pre[i], temp, dis+1));
			}
		}
	}
	return -1;
}

void SR::addTocC(string s){
	int high = (this->cC).size()-1, low = 0, mid;
	if(high == -1){
		(this->cC).push_back(s);
		return;
	}
	while(high>low){
		mid = (high+low)/2;
		if((this->cC)[mid] > s)
			high = mid - 1;
		else
			low = mid + 1;
	}
	(this->cC).insert((this->cC).begin()+high, s);
}

void SR::addToeC(string s){
	int high = (this->eC).size()-1, low = 0, mid;
	if(high == -1){
		(this->eC).push_back(s);
		return;
	}
	while(high>low){
		mid = (high+low)/2;
		if((this->eC)[mid] > s)
			high = mid - 1;
		else
			low = mid + 1;
	}
	(this->eC).insert((this->eC).begin()+high, s);
}

void CR::addToPre(string s){
	int high = (this->prereq).size()-1, low = 0, mid;
	if(high == -1){
		(this->prereq).push_back(s);
		return;
	}
	while(high>low){
		mid = (high+low)/2;
		if((this->prereq)[mid] > s)
			high = mid - 1;
		else
			low = mid + 1;
	}
	(this->prereq).insert((this->prereq).begin()+high, s);
}

void CR::addToEnrolled(string s){
	int high = (this->enrolled).size()-1, low = 0, mid;
	if(high == -1){
		(this->enrolled).push_back(s);
		return;
	}
	while(high>low){
		mid = (high+low)/2;
		if((this->enrolled)[mid] > s)
			high = mid - 1;
		else
			low = mid + 1;
	}
	(this->enrolled).insert((this->enrolled).begin()+high, s);
}

void SR::addTowC(string s){
	int high = (this->eC).size()-1, low = 0, mid;
	if(high == -1){
		(this->wC).push_back(s);
		return;
	}
	while(high>low){
		mid = (high+low)/2;
		if((this->wC)[mid] > s)
			high = mid - 1;
		else
			low = mid + 1;
	}
	(this->wC).insert((this->wC).begin()+high, s);
}

void SR::addToSlot(char s){
	int high = (this->filledSlots).size()-1, low = 0, mid;
	if(high == -1){
		(this->filledSlots).push_back(s);
		return;
	}
	while(high>low){
		mid = (high+low)/2;
		if((this->filledSlots)[mid] > s)
			high = mid - 1;
		else
			low = mid + 1;
	}
	(this->filledSlots).insert((this->filledSlots).begin()+high, s);
}

void CR::print(){
	int  t = (this->enrolled).size();
	for(int i = 0; i < t; i++){
		cout << (this->enrolled)[i] << " ";
	}
	cout << endl;
}

int SR::checkSlot(char s){
	int high = (this->filledSlots).size()-1, low = 0, mid;
	if(high == -1)
		return 1;
	while(high > low){
		mid = (high+low)/2;
		if((this->filledSlots)[mid] > s)
			high = mid - 1;
		else
			low = mid + 1;
	}
	if(high == low)
		return 0;
	else return 1;
}

void CR::enroll(SR &stu){
	int flag = 0;
	if(!stu.checkSlot(this->slot))
		flag = 1;
	if(!this->checkPre(stu))
		flag = 1;
	if(flag)
		cout << "Student not enrolled in course" << endl;
	else{
		if(this->remCap){
			(this->remCap)--;
			this->addToEnrolled(stu.ID());
			stu.addToeC(this->id);
			stu.addToSlot(this->slot);
			cout << "Student enrolled in course successfully" << endl;
		}
		else{
			(this->waitList).push(stu.ID());
			stu.addTowC(this->id);
			cout << "Student added to course waitlist" <<  endl;
		}
	}
}

void SR::remove(string sID, char slot){
	int high = (this->eC).size(), low = 0, mid;
	while(high>=low){
		mid = (high+low)/2;
		if((this->eC)[mid] > sID)
			high = mid - 1;
		else if((this->eC)[mid] < sID)
			low = mid + 1;
		else
			break;
	}
	if(high == low)
		(this->eC).erase((this->eC).begin() + high);
	high = (this->filledSlots).size()-1;
	low = 0;
	while(high>=low){
		mid = (high+low)/2;
		if((this->filledSlots)[mid] > slot)
			high = mid - 1;
		else if((this->filledSlots)[mid] < slot)
			low = mid + 1;
		else
			break;
	}
	if(high == low)
		(this->filledSlots).erase((this->filledSlots).begin() + high);
}

void CR::drop(SR& stu){
	string sID = stu.ID(), cID = this->id;
	int high = (this->enrolled).size()-1, low = 0, mid;
	while(high>=low){
		mid = (high+low)/2;
		if((this->enrolled)[mid] > sID)
			high = mid - 1;
		else if((this->enrolled)[mid] < sID)
			low = mid + 1;
		else
			break;
	}
	if(high != low){
		cout << "Student not enrolled in Course" << endl;
		return;
	}
	(this->enrolled).erase((this->enrolled).begin() + high);
	stu.remove(cID, this->slot);
	this->remCap++;
}

bool CR::checkPre(SR& stu){
	if((this->prereq).size() > (stu.cC).size())
		return 0;
	int x = 0, t = (this->prereq).size(), u = (stu.cC).size();
	for(int i = 0; i < t;){
		if(x == u)
			return 0;
		if((stu.cC)[x] == (this->prereq)[i]){
			x++;
			i++;
		}
		else
			x++;
	}
	return 1;
}

bool b(map<string, SR> &Students, string sID){
	if(Students.find(sID) == Students.end())
		return 0;
	else return 1;
}

bool b(map<string, CR> &Courses, string cID){
	if(Courses.find(cID) == Courses.end())
		return 0;
	else return 1;
}
