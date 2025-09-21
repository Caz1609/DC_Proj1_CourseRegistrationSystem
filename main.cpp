#include "func.cpp"

int main(){
	int q, temp;
	string temp2, op;
	map<string, SR> Students;
	map<string, CR> Courses;
	cin >> q;
	while(q--){
		cin >> op;
		if(op == "add_student"){
			int year;
			string sID, sName;
			cin >> sID >> sName >> year >> temp;
			SR student(sName, sID, year);
			for(int i = 0; i < temp; i++){
				cin >> temp2;
				student.addTocC(temp2);
			}
			Students[sID] = student;
		}
		else if(op == "add_course"){
			int cred, cap;
			string cID, cName;
			char slot;
			cin >> cID >> cName >> cred >> cap >> slot >> temp;
			CR course(cName, cID, cred, cap, slot);
			for(int i = 0; i < temp; i++){
				cin >> temp2;
				if(!b(Courses, temp2))
						continue;
				course.addToPre(temp2);
			}
			Courses[cID] = course;
		}
		else if(op == "enroll"){
			string sID, cID;
			cin >> sID >> cID;
			if(b(Students, sID) && b(Courses, cID)){
					Courses[cID].enroll(Students[sID]);
			}
			else
				cout << "Student or Course does not exist" << endl;
		}
		else if(op == "print"){
			string cID;
			cin >> cID;
			if(b(Courses, cID))
				Courses[cID].print();
			else
				cout << "Course does not exit" << endl;
		}
		else if(op == "drop"){
			string sID, cID;
			cin >> sID >> cID;
			if(b(Students, sID) && b(Courses, cID)){
				Courses[cID].drop(Students[sID]);	
				if(!(Courses[cID].waitList).empty()){
					sID = ((Courses[cID]).waitList).front();
					Courses[cID].waitList.pop();
					(Courses[cID]).enroll(Students[sID]);
				}
			}
			else
				cout << "Student or Course does not exist" << endl;
		}
		else if(op ==  "minEligiblePathlen"){
			string cID1, cID2;
			cin >> cID1 >> cID2;
			cout << bfs(Courses, cID2, cID1);	
		}
		cout << "\n";
	}
}
