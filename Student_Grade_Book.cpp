#include <iostream>
#include <vector>
#include <fstream>
#include <string> 

using namespace std;

class Node
{
	string Subject;
	char Grade;

public:
	Node() : Subject(" "), Grade(' ') {};
	Node(string subj, char grad) : Subject(subj), Grade(grad) {};

	void shownode() const
	{
		cout << "  - Subject: " << Subject << ", Grade: " << Grade << endl;
	}

	char getgrade() const { return Grade; }
	string getsubject() const { return Subject; }

	void setgrade(char grad) { Grade = grad; }
	void setsubject(string subj) { Subject = subj; }
};

class Student
{
public:
	int studid;
	string studname;
	vector<Node> Score;

	Student() : studid(0), studname("") {}
	Student(int id, string name) : studid(id), studname(name) {}

	void calculateavg() const
	{
		if (Score.empty())
		{
			cout << "  No Records to calculate GPA!" << endl;
			return;
		}

		double total = 0;
		int count = 0;

		for (int i = 0; i < Score.size(); i++)
		{
			char g = Score[i].getgrade();

			if (g == 'A' || g == 'a') total += 4.0;
			else if (g == 'B' || g == 'b') total += 3.0;
			else if (g == 'C' || g == 'c') total += 2.0;
			else if (g == 'D' || g == 'd') total += 1.0;
			else if (g == 'F' || g == 'f') total += 0.0;
			else
			{
				cout << "  Unknown Grade (" << g << ") ignored in calculation." << endl;
				continue;
			}
			count++;
		}

		if (count == 0) return;

		double avg = total / count;

		cout << "  GPA: " << avg << " -> ";
		if (avg >= 3.5) cout << "A" << endl;
		else if (avg >= 2.5) cout << "B" << endl;
		else if (avg >= 1.5) cout << "C" << endl;
		else if (avg >= 0.5) cout << "D" << endl;
		else cout << "F" << endl;
	}
};

class StudentManager
{
	vector<Student> list;

public:
	void addstudent()
	{
		string name;
		int id;
		cout << "Enter Student Name(First Name Only): ";
		cin >> name;
		cout << "Enter Student ID: ";
		cin >> id;

		for (int i = 0; i < list.size(); i++)
		{
			if (list[i].studid == id)
			{
				cout << "Error: A student with this ID is already in the record!" << endl;
				return;
			}
		}

		list.push_back(Student(id, name));
		cout << "Student added successfully!\n";
	}

	void addgrades()
	{
		int id;
		cout << "Enter Student ID to add grades: ";
		cin >> id;

		for (int i = 0; i < list.size(); i++)
		{
			if (list[i].studid == id)
			{
				string subj;
				char grad;

				cout << "Enter the Subject: ";
				cin >> subj;
				cout << "Enter the Grade (A/B/C/D/F): ";
				cin >> grad;

				list[i].Score.push_back(Node(subj, grad));
				cout << "Grade added successfully!\n";
				return;
			}
		}
		cout << "Record not found!" << endl;
	}

	void showallrecords()
	{
		if (list.empty())
		{
			cout << "No Records available!" << endl;
			return;
		}

		for (int i = 0; i < list.size(); i++)
		{
			cout << "\n-----------------------------------\n";
			cout << "Name: " << list[i].studname << " | ID: " << list[i].studid << endl;

			for (int j = 0; j < list[i].Score.size(); j++)
			{
				list[i].Score[j].shownode();
			}


			list[i].calculateavg();
		}
		cout << "-----------------------------------\n";
	}

	void savetofile()
	{
		ofstream file("Data.txt");
		if (!file) {
			cout << "Error opening file for writing!" << endl;
			return;
		}

		for (int i = 0; i < list.size(); i++)
		{
		
			file << list[i].studid << " " << list[i].studname << " " << list[i].Score.size() << " ";

			for (int j = 0; j < list[i].Score.size(); j++)
			{
				file << list[i].Score[j].getsubject() << " " << list[i].Score[j].getgrade() << " ";
			}
			file << endl;
		}
		cout << "Data saved to file successfully.\n";
	}

	void loadfromfile()
	{
		ifstream file("Data.txt");
		if (!file) {
			cout << "No existing data file found. Starting fresh." << endl;
			return;
		}

		list.clear();
		int id, numScores;
		string name, subj;
		char grad;

		while (file >> id >> name >> numScores)
		{
			Student s(id, name);
			for (int j = 0; j < numScores; j++)
			{
				file >> subj >> grad;
				s.Score.push_back(Node(subj, grad));
			}
			list.push_back(s);
		}
		cout << "Data loaded from file successfully.\n";
	}
};

int main()
{
	StudentManager manager;
	manager.loadfromfile(); 

	int choice;
	do
	{
		cout << "\n=== Student Record System ===\n";
		cout << "1. Add Student\n";
		cout << "2. Add Grade for Student\n";
		cout << "3. Show All Records\n";
		cout << "4. Save Data\n";
		cout << "5. Exit\n";
		cout << "Enter choice: ";
		cin >> choice;

		switch (choice)
		{
		case 1: manager.addstudent(); break;
		case 2: manager.addgrades(); break;
		case 3: manager.showallrecords(); break;
		case 4: manager.savetofile(); break;
		case 5:
			manager.savetofile(); 
			cout << "Exiting system...\n";
			break;
		default: cout << "Invalid choice! Try again.\n";
		}
	} while (choice != 5);

	return 0;
}
