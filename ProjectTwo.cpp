/*
 * Arvin Agas
 * Southern New Hampshire University
 * CS300: Data Structures and Algorithms: Analysis and Design
 * April 19, 2026
*/

#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <limits>

using namespace std;

// Structure to hold course information
struct Course {
	string courseNumber;
	string courseName;
	vector<string> prereqsList;

	// Default constructor
	Course() {
		courseNumber = "";
		courseName = "";
		prereqsList.resize(0);
	}
};

class HashTable {
private:
	// Holds course object, key, and next pointer
	struct Node {
		Course course;
		unsigned int key;
		Node* next;

		// Default constructor
		Node() {
			key = UINT_MAX;
			next = nullptr;
		}

		// Initialize with a course
		Node(Course aCourse) : Node() {
			course = aCourse;
		}

		// Initialize with a course and key
		Node(Course aCourse, unsigned int aKey) : Node(aCourse) {
			key = aKey;
		}
	};

	vector<Node> nodes;

	// Expected elements (8) * 1.5, rounded up to the nearest prime number to prevent collision
	unsigned int tableSize = 13;

	unsigned int hash(string key);

public:
	HashTable();
	HashTable(unsigned int size);
	virtual ~HashTable();
	void Insert(Course course);
	void SortAlphanumeric(vector<string>& courseList);
	void PrintAlphanumericOrder();
	Course Search(string courseNumber);
};

// Default constructor
HashTable::HashTable() {
	// Initalize node structure by resizing tableSize
	nodes.resize(tableSize);
}

// Constructor with specific sizing
HashTable::HashTable(unsigned int size) {
	// Assign local tableSize to size
	this->tableSize = size;

	// Resize nodes
	nodes.resize(size);
}

// Destructor
HashTable::~HashTable() {
	nodes.erase(nodes.begin());
}

// Calculate hash value from given string - polynomial rolling hash
unsigned int HashTable::hash(string key) {
	int keyValue = 0;

	// convert each character of the string into an integer and add
	for (char c : key) {
		keyValue += static_cast<int>(c);
	}

	return keyValue % tableSize;
}

// Insert new course to table
void HashTable::Insert(Course course) {

	// Create key for given course
	unsigned int key = hash(course.courseNumber);

	// Retrieve specific node using key
	Node* node = &nodes.at(key);

	// If no entry found with given key
	if (node == nullptr) {
		// Create new node and assign it to key
		Node* newNode = new Node(course, key);
		nodes.insert(nodes.begin() + key, *newNode);
	}
	else if (node->key == UINT_MAX) { // Else if node is unused (due to removal)
		// Update the node
		node->key = key;
		node->course = course;
		node->next = nullptr;
	}
	else { // Append to the end of the chain
		// Loop until next pointer is null pointer
		while (node->next != nullptr) {
			node = node->next;
		}

		// Add new node to the end of the chain
		node->next = new Node(course, key);
	}
}

// Sorts list into alphanumeric order
void HashTable::SortAlphanumeric(vector<string>& courseList) {
	for (int i = 0; i < courseList.size(); i++) {
		for (int j = i + 1; j < courseList.size(); j++) {
			if (stoi(courseList.at(j).substr(4, 3)) < stoi(courseList.at(i).substr(4, 3))) { // Check last three numbers
				swap(courseList.at(j), courseList.at(i));
			}
			if (courseList.at(j).substr(0, 4) < courseList.at(i).substr(0, 4)) { // Check the first four letters
				swap(courseList.at(j), courseList.at(i));
			}
		}
	}
}

void HashTable::PrintAlphanumericOrder() {
	// Vector to store course numbers
	vector<string> courseSort;

	// For every node in the table
	for (auto node = nodes.begin(); node != nodes.end(); node++) {
		if (node->key != UINT_MAX) {
			// Append node's course number, course name to courseSort
			courseSort.push_back(node->course.courseNumber + ", " + node->course.courseName);

			// nextNode is assigned to node's next pointer for possible chaining occurences
			Node* nextNode = node->next;

			// Loop until next pointer is null pointer
			while (nextNode != nullptr) {
				// Append nextNode's course numberm course name to courseSort
				courseSort.push_back(nextNode->course.courseNumber + ", " + nextNode->course.courseName);

				// Assign nextNode to it's next pointer
				nextNode = nextNode->next;
			}
		}
	}

	SortAlphanumeric(courseSort);

	// Display each course in sorted order
	for (auto& course : courseSort) {
		cout << course << endl;
	}
}

Course HashTable::Search(string courseNumber) {
	Course course;
	
	// Create key for given courseNumber
	unsigned int key = hash(courseNumber);

	// Retrieve specific node using key
	Node* node = &nodes.at(key);

	// If no entry is found (unused or removed prior), return empty course
	if (node == nullptr || node->key == UINT_MAX) {
		return course;
	}

	// If entry is found, return the course
	if (node->course.courseNumber.compare(courseNumber) == 0) {
		return node->course;
	}

	// Check entire chain
	while (node != nullptr) {
		// Return the course if it matches
		if (node->course.courseNumber.compare(courseNumber) == 0) {
			return node->course;
		}

		// Move on to the next chain
		node = node->next;
	}

	// If nothing, return empty course
	return course;
}

// ==========================================

// Display course information
void displayCourse(Course course) {
	cout << course.courseNumber << ", " << course.courseName << endl;
}

bool loadCourses(string csvPath, HashTable* hashTable) {
	// Open file at given path
	ifstream infile(csvPath);
	vector<Course> allCourses;
	HashTable tempHashTable = HashTable();

	// Check to see if file opens successfully
	if (!infile) {
		// Display error message
		cout << "File " << csvPath << " not found." << endl;

		// End function
		return false;
	}

	// Attempt to loop through the entire file
	try {
		string line; // Store row line from file

		// Loop over each line
		while (getline(infile, line)) {
			istringstream ss(line); // Only read the line
			vector<string> splitTokens; // Vector to hold separate strings
			string token;

			// Populate vector with separated strings
			while (getline(ss, token, ',')) {
				// Make sure no empty/ghost strings are added
				if (!token.empty()) {
					splitTokens.push_back(token);
				}
			}

			// Checking vector size for correct parameter amount
			if (splitTokens.empty() || splitTokens.size() < 2) {
				cout << "Line is missing parameters." << endl;

				return false;
			}

			// Create and populate a new course object
			Course newCourse;
			newCourse.courseNumber = splitTokens.at(0);
			newCourse.courseName = splitTokens.at(1);

			// Populate prereqsList if extra tokens found
			if (splitTokens.size() > 2) {
				for (unsigned int i = 2; i < splitTokens.size(); i++) {
					newCourse.prereqsList.push_back(splitTokens.at(i));
				}
			}

			// Insert into temporary hash table for validation later
			tempHashTable.Insert(newCourse);

			// Append for validation later
			allCourses.push_back(newCourse);
		}

		infile.close();
	}
	catch (...) { // Catchall
		// Display error message
		cout << "An unknown exception has occured." << endl;

		// End function
		return false;
	}

	// Validate prereqs
	for (auto& course : allCourses) {
		for (auto& prereq : course.prereqsList) {
			Course isValidCourse = tempHashTable.Search(prereq);

			if (isValidCourse.courseNumber.compare("") == 0 && isValidCourse.courseName.compare("") == 0) {
				cout << "Prerequisite " << prereq << " does not exist in the table." << endl;

				return false;
			}
		}
	}

	// Finally insert into passed hash table since everything is verified
	for (auto& course : allCourses) {
		// Insert course into the hash table
		hashTable->Insert(course);
	}

	cout << "File has been successfully loaded!" << endl;

	return true;
}

// ==========================================

// Program point of entry
int main(int argc, char* argv[]) {
	// Will hold all courses in hash table
	HashTable* courseTable = new HashTable();
	Course course;
	int userChoice = 0;
	string userInput = "";
	bool validTable = false;

	cout << "Welcome to the course planner." << endl;

	while (userChoice != 9) {
		cout << endl << "  1. Load Data Structure." << endl;
		cout << "  2. Print Course List." << endl;
		cout << "  3. Print Course." << endl;
		cout << "  9. Exit" << endl;
		cout << endl << "What would you like to do? ";
		cin >> userChoice;

		// Clear input buffer
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');

		switch (userChoice) {
		case 1:
			// Check if courses have already been loaded
			if (validTable) {
				cout << "Courses have been loaded already." << endl;

				break;
			}

			cout << "Please input the exact filename: ";
			// Grab entire line in case there are spaces in the filename
			getline(cin, userInput);

			validTable = loadCourses(userInput, courseTable);

			break;

		case 2:
			// Check if courses have been loaded
			if (!validTable) {
				cout << "Courses must be loaded first." << endl;

				break;
			}

			cout << "Here is a sample schedule:" << endl << endl;

			courseTable->PrintAlphanumericOrder();

			break;

		case 3:
			// Check if courses have been loaded
			if (!validTable) {
				cout << "Courses must be loaded first." << endl;

				break;
			}

			cout << "What course do you want to know about? ";
			cin >> userInput;

			// Ensure letters are capitalized
			for (auto& c : userInput) {
				c = (unsigned char)toupper(c);
			}

			course = courseTable->Search(userInput);

			// Check to see if returned course is empty
			if (course.courseNumber.compare("") == 0 && course.courseName.compare("") == 0) {
				cout << userInput << " does not exist." << endl;
			}
			else {
				displayCourse(course);

				// Display prereqs if available
				if (!course.prereqsList.empty()) {
					for (bool isFirst = true; const auto& prereq : course.prereqsList) {
						// Run only for the first element
						if (isFirst) {
							cout << "Prerequisites: " << prereq;

							// Change flag afterwards
							isFirst = false;
						}
						else {
							cout << ", " << prereq;
						}
					}

					cout << endl;
				}
			}

			break;

		case 9:
			cout << "Thank you for using the course planner!" << endl;

			break;

		default:
			cout << userChoice << " is not a valid option." << endl;

			break;
		}
	}
	return 0;
}