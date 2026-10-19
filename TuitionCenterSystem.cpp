#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <limits>
#include <stdexcept>
#include <cctype>
#include <cstdlib>
#include <ctime>

using namespace std;

const int UI_WIDTH = 78;
const double MULTI_COURSE_DISCOUNT = 0.10;
const string REVIEW_FILE = "student_reviews.txt";

struct Student {
	string studentID;
	string name;
	int age;
	char gender;
	string contactNumber;
	string email;
};

struct Course {
	string courseCode;
	string courseName;
	double courseFee;
};

struct Registration {
	string studentID;
	string courseCode;
	string courseName;
	double courseFee;
	string registrationStatus;
};

struct Schedule {
	string courseCode;
	string courseName;
	string day;
	string time;
	string classroom;
	string lecturer;
};

struct Payment {
	string studentID;
	string paymentID;
	double tuitionFee;
	double amountPaid;
	double balanceAfterPayment;
	string paymentStatus;
};

struct Attendance {
	string studentID;
	string courseCode;
	string date;
	char status;
};

struct Review {
	string studentID;
	int behaviour;
	int classPerformance;
	int participation;
	int punctuality;
	string comment;
};

void clearScreen() {
#ifdef _WIN32
	system("cls");
#else
	system("clear");
#endif
}

void printLine(char character = '=') {
	cout << string(UI_WIDTH, character) << "\n";
}

void printCentered(const string& text) {
	if (text.length() >= UI_WIDTH) {
		cout << text.substr(0, UI_WIDTH) << "\n";
		return;
	}

	int leftSpace = (UI_WIDTH - static_cast<int>(text.length())) / 2;
	cout << string(leftSpace, ' ') << text << "\n";
}

void printBoxLine(const string& text = "") {
	string displayText = text;

	if (displayText.length() > UI_WIDTH - 4) {
		displayText = displayText.substr(0, UI_WIDTH - 4);
	}

	cout << "| "
		<< left << setw(UI_WIDTH - 3)
		<< displayText
		<< "|\n";
}

void printHeader(const string& title, const string& subtitle = "") {
	printLine('=');
	printCentered(title);

	if (!subtitle.empty()) {
		printCentered(subtitle);
	}

	printLine('=');
}

void printSection(const string& title) {
	cout << "\n";
	printLine('=');
	printCentered(title);
	printLine('=');
}

void pauseScreen() {
	cout << "\n";
	printLine('-');
	cout << "Press ENTER to continue...";
	string temp;
	getline(cin, temp);
}

void printMainMenu() {
	printHeader("TUITION CENTER MANAGEMENT SYSTEM");

	printBoxLine();
	printBoxLine("MAIN MENU");
	printBoxLine();
	printBoxLine("1. Student Management");
	printBoxLine("2. Course Registration");
	printBoxLine("3. Schedule Management");
	printBoxLine("4. Billing & Reporting");
	printBoxLine("5. Attendance Tracking");
	printBoxLine("6. Student Reviews");
	printBoxLine("7. Exit System");
	printBoxLine();
	printBoxLine("Please select an option from 1 to 7.");
	printBoxLine();

	printLine('=');
}

string trim(const string& text) {
	size_t start = text.find_first_not_of(" \t\r\n");
	size_t end = text.find_last_not_of(" \t\r\n");

	if (start == string::npos) {
		return "";
	}

	return text.substr(start, end - start + 1);
}

bool isAllDigits(const string& text) {
	if (text.empty()) {
		return false;
	}

	for (char c : text) {
		if (!isdigit(static_cast<unsigned char>(c))) {
			return false;
		}
	}

	return true;
}

int readInt(const string& prompt, int minimum, int maximum) {
	while (true) {
		cout << prompt;

		string input;
		getline(cin, input);

		input = trim(input);

		if (input.empty()) {
			cout << "Invalid input. Please enter a number.\n";
			continue;
		}

		bool valid = true;

		for (char c : input) {
			if (!isdigit(static_cast<unsigned char>(c)) && c != '-') {
				valid = false;
				break;
			}
		}

		if (!valid) {
			cout << "Invalid input. Please enter a number between "
				<< minimum << " and " << maximum << ".\n";
			continue;
		}

		try {
			size_t position = 0;
			int value = stoi(input, &position);

			if (position != input.length()) {
				throw invalid_argument("Invalid");
			}

			if (value < minimum || value > maximum) {
				cout << "Invalid choice. Please enter a number between "
					<< minimum << " and " << maximum << ".\n";
				continue;
			}

			return value;
		}
		catch (...) {
			cout << "Invalid input. Please enter a valid number.\n";
		}
	}
}

double readDouble(const string& prompt, double minimum, double maximum) {
	while (true) {
		cout << prompt;

		string input;
		getline(cin, input);

		input = trim(input);

		if (input.empty()) {
			cout << "Invalid input. Please enter a number.\n";
			continue;
		}

		try {
			size_t position = 0;
			double value = stod(input, &position);

			if (position != input.length()) {
				throw invalid_argument("Invalid");
			}

			if (value < minimum || value > maximum) {
				cout << "Invalid amount. Please enter a value between "
					<< fixed << setprecision(2)
					<< minimum << " and " << maximum << ".\n";
				continue;
			}

			return value;
		}
		catch (...) {
			cout << "Invalid input. Please enter a valid number.\n";
		}
	}
}

string readNonEmptyText(const string& prompt) {
	while (true) {
		cout << prompt;

		string input;
		getline(cin, input);

		input = trim(input);

		if (input.empty()) {
			cout << "Input cannot be empty. Please try again.\n";
			continue;
		}

		return input;
	}
}

string readStudentID() {
	while (true) {
		cout << "Enter Student ID (7 digits, e.g. 2504829): ";

		string id;
		getline(cin, id);

		id = trim(id);

		if (!isAllDigits(id)) {
			cout << "ERROR: Student ID must contain numbers only.\n";
			cout << "Example: 2504829\n\n";
			continue;
		}

		if (id.length() != 7) {
			cout << "ERROR: Student ID must contain exactly 7 digits.\n";
			cout << "Example: 2504829\n\n";
			continue;
		}

		return id;
	}
}

string readPhoneNumber() {
	while (true) {
		cout << "Enter Contact Number (10-11 digits, e.g. 0123456789): ";

		string phone;
		getline(cin, phone);

		phone = trim(phone);

		if (!isAllDigits(phone)) {
			cout << "ERROR: Contact number must contain numbers only.\n";
			cout << "Example: 0123456789\n\n";
			continue;
		}

		if (phone.length() < 10 || phone.length() > 11) {
			cout << "ERROR: Contact number must contain 10 or 11 digits.\n";
			cout << "Example: 0123456789\n\n";
			continue;
		}

		return phone;
	}
}

bool validEmail(const string& email) {
	size_t atPosition = email.find('@');
	size_t dotPosition = email.find('.', atPosition);

	if (atPosition == string::npos) {
		return false;
	}

	if (dotPosition == string::npos) {
		return false;
	}

	if (atPosition == 0) {
		return false;
	}

	if (dotPosition <= atPosition + 1) {
		return false;
	}

	if (dotPosition == email.length() - 1) {
		return false;
	}

	return true;
}

string readEmail() {
	while (true) {
		cout << "Enter Email (e.g. ryan@gmail.com): ";

		string email;
		getline(cin, email);

		email = trim(email);

		if (!validEmail(email)) {
			cout << "ERROR: Invalid email format.\n";
			cout << "Example: ryan@gmail.com\n\n";
			continue;
		}

		return email;
	}
}

char readGender() {
	cout << "\n";
	cout << "1. Male\n";
	cout << "2. Female\n";

	int choice = readInt("Select Gender (1-2): ", 1, 2);

	if (choice == 1) {
		return 'M';
	}

	return 'F';
}

string readDay() {
	cout << "\n";
	cout << "1. Monday\n";
	cout << "2. Tuesday\n";
	cout << "3. Wednesday\n";
	cout << "4. Thursday\n";
	cout << "5. Friday\n";
	cout << "6. Saturday\n";
	cout << "7. Sunday\n";

	int choice = readInt("Select Day (1-7): ", 1, 7);

	switch (choice) {
	case 1: return "Monday";
	case 2: return "Tuesday";
	case 3: return "Wednesday";
	case 4: return "Thursday";
	case 5: return "Friday";
	case 6: return "Saturday";
	default: return "Sunday";
	}
}

vector<Course> createCourseCatalog() {
	vector<Course> courses;

	courses.push_back({ "JAVA101", "Java Programming", 150.00 });
	courses.push_back({ "CPP101", "C++ Programming", 150.00 });
	courses.push_back({ "KOT101", "Kotlin Programming", 150.00 });
	courses.push_back({ "WEB101", "Web Development", 180.00 });
	courses.push_back({ "DB101", "Database Management", 180.00 });
	courses.push_back({ "PY101", "Python Programming", 160.00 });

	return courses;
}

int findCourseIndex(
	const vector<Course>& courseCatalog,
	const string& courseCode
) {
	for (size_t i = 0; i < courseCatalog.size(); i++) {
		if (courseCatalog[i].courseCode == courseCode) {
			return static_cast<int>(i);
		}
	}

	return -1;
}

void displayCourseCatalog(const vector<Course>& courseCatalog) {
	cout << "\n";
	printLine('-');

	cout << left
		<< setw(5) << "No."
		<< setw(12) << "Code"
		<< setw(30) << "Course Name"
		<< right << setw(12) << "Fee (RM)"
		<< "\n";

	printLine('-');

	for (size_t i = 0; i < courseCatalog.size(); i++) {
		cout << left
			<< setw(5) << i + 1
			<< setw(12) << courseCatalog[i].courseCode
			<< setw(30) << courseCatalog[i].courseName
			<< right << setw(12)
			<< fixed << setprecision(2)
			<< courseCatalog[i].courseFee
			<< "\n";
	}

	printLine('-');
}

int selectCourse(const vector<Course>& courseCatalog) {
	displayCourseCatalog(courseCatalog);

	return readInt(
		"Enter Course Number: ",
		1,
		static_cast<int>(courseCatalog.size())
	) - 1;
}

int findStudentIndex(
	const vector<Student>& studentList,
	const string& studentID
) {
	for (size_t i = 0; i < studentList.size(); i++) {
		if (studentList[i].studentID == studentID) {
			return static_cast<int>(i);
		}
	}

	return -1;
}

void displayStudentInformation(const Student& student) {
	printSection("STUDENT INFORMATION");

	printBoxLine("Student ID      : " + student.studentID);
	printBoxLine("Student Name    : " + student.name);
	printBoxLine("Age             : " + to_string(student.age));
	printBoxLine(string("Gender          : ") + student.gender);
	printBoxLine("Contact Number  : " + student.contactNumber);
	printBoxLine("Email           : " + student.email);

	printLine('=');
}

int selectStudent(const vector<Student>& studentList) {
	if (studentList.empty()) {
		cout << "\nNo student records available.\n";
		return -1;
	}

	printSection("SELECT STUDENT");

	cout << left
		<< setw(5) << "No."
		<< setw(15) << "Student ID"
		<< setw(35) << "Student Name"
		<< setw(8) << "Age"
		<< "\n";

	printLine('-');

	for (size_t i = 0; i < studentList.size(); i++) {
		cout << left
			<< setw(5) << i + 1
			<< setw(15) << studentList[i].studentID
			<< setw(35) << studentList[i].name
			<< setw(8) << studentList[i].age
			<< "\n";
	}

	printLine('-');

	int choice = readInt(
		"Enter Student Number: ",
		1,
		static_cast<int>(studentList.size())
	);

	return choice - 1;
}

void addStudent(vector<Student>& studentList) {
	clearScreen();

	printHeader("ADD NEW STUDENT");

	Student newStudent;

	newStudent.studentID = readStudentID();

	if (findStudentIndex(studentList, newStudent.studentID) != -1) {
		cout << "\nERROR: This Student ID already exists.\n";
		cout << "Please use a different Student ID.\n";
		pauseScreen();
		return;
	}

	newStudent.name = readNonEmptyText("Enter Student Name: ");

	newStudent.age = readInt(
		"Enter Age (15-100): ",
		15,
		100
	);

	cout << "\nSelect Gender:\n";
	newStudent.gender = readGender();

	newStudent.contactNumber = readPhoneNumber();
	newStudent.email = readEmail();

	studentList.push_back(newStudent);

	cout << "\n";
	printLine('=');
	printCentered("STUDENT SUCCESSFULLY REGISTERED");
	printLine('=');

	displayStudentInformation(newStudent);

	pauseScreen();
}

void displayStudents(const vector<Student>& studentList) {
	clearScreen();

	printHeader("REGISTERED STUDENTS");

	if (studentList.empty()) {
		cout << "No student records found.\n";
		pauseScreen();
		return;
	}

	cout << left
		<< setw(5) << "No."
		<< setw(15) << "Student ID"
		<< setw(30) << "Name"
		<< setw(8) << "Age"
		<< setw(10) << "Gender"
		<< "\n";

	printLine('-');

	for (size_t i = 0; i < studentList.size(); i++) {
		cout << left
			<< setw(5) << i + 1
			<< setw(15) << studentList[i].studentID
			<< setw(30) << studentList[i].name
			<< setw(8) << studentList[i].age
			<< setw(10) << studentList[i].gender
			<< "\n";
	}

	printLine('-');

	pauseScreen();
}

void searchStudent(const vector<Student>& studentList) {
	clearScreen();

	printHeader("SEARCH STUDENT");

	if (studentList.empty()) {
		cout << "No students available.\n";
		pauseScreen();
		return;
	}

	int index = selectStudent(studentList);

	if (index != -1) {
		displayStudentInformation(studentList[index]);
	}

	pauseScreen();
}

void updateStudent(vector<Student>& studentList) {
	clearScreen();

	printHeader("UPDATE STUDENT");

	int index = selectStudent(studentList);

	if (index == -1) {
		pauseScreen();
		return;
	}

	Student& student = studentList[index];

	displayStudentInformation(student);

	cout << "\nEnter updated information.\n\n";

	student.name = readNonEmptyText("Enter New Name: ");

	student.age = readInt(
		"Enter New Age (15-100): ",
		15,
		100
	);

	cout << "\nSelect New Gender:\n";
	student.gender = readGender();

	student.contactNumber = readPhoneNumber();
	student.email = readEmail();

	cout << "\n";
	printLine('=');
	printCentered("STUDENT INFORMATION UPDATED");
	printLine('=');

	pauseScreen();
}

void deleteStudent(
	vector<Student>& studentList,
	vector<Registration>& registrationList,
	vector<Attendance>& attendanceList,
	vector<Review>& reviewList
) {
	clearScreen();

	printHeader("DELETE STUDENT");

	int index = selectStudent(studentList);

	if (index == -1) {
		pauseScreen();
		return;
	}

	string studentID = studentList[index].studentID;
	string studentName = studentList[index].name;

	cout << "\nStudent selected:\n";
	cout << "Name : " << studentName << "\n";
	cout << "ID   : " << studentID << "\n";

	cout << "\nWARNING: Deleting this student will also remove:\n";
	cout << "- Course registration records\n";
	cout << "- Attendance records\n";
	cout << "- Student review records\n";

	cout << "\n1. Confirm Delete\n";
	cout << "2. Cancel\n";

	int confirmation = readInt("Enter choice: ", 1, 2);

	if (confirmation == 1) {
		for (size_t i = 0; i < registrationList.size();) {
			if (registrationList[i].studentID == studentID) {
				registrationList.erase(registrationList.begin() + i);
			}
			else {
				i++;
			}
		}

		for (size_t i = 0; i < attendanceList.size();) {
			if (attendanceList[i].studentID == studentID) {
				attendanceList.erase(attendanceList.begin() + i);
			}
			else {
				i++;
			}
		}

		for (size_t i = 0; i < reviewList.size();) {
			if (reviewList[i].studentID == studentID) {
				reviewList.erase(reviewList.begin() + i);
			}
			else {
				i++;
			}
		}

		studentList.erase(studentList.begin() + index);

		cout << "\n";
		printLine('=');
		printCentered("STUDENT SUCCESSFULLY DELETED");
		printLine('=');
	}
	else {
		cout << "\nDeletion cancelled.\n";
	}

	pauseScreen();
}

void studentManagementMenu(
	vector<Student>& studentList,
	vector<Registration>& registrationList,
	vector<Attendance>& attendanceList,
	vector<Review>& reviewList
) {
	while (true) {
		clearScreen();

		printHeader("STUDENT MANAGEMENT MODULE");

		printBoxLine("1. Add New Student");
		printBoxLine("2. Update Student Information");
		printBoxLine("3. Delete Student");
		printBoxLine("4. Search Student");
		printBoxLine("5. Display Student List");
		printBoxLine("6. Return to Main Menu");

		printLine('=');

		int choice = readInt("Enter your choice (1-6): ", 1, 6);

		switch (choice) {
		case 1:
			addStudent(studentList);
			break;

		case 2:
			updateStudent(studentList);
			break;

		case 3:
			deleteStudent(
				studentList,
				registrationList,
				attendanceList,
				reviewList
			);
			break;

		case 4:
			searchStudent(studentList);
			break;

		case 5:
			displayStudents(studentList);
			break;

		case 6:
			return;
		}
	}
}

bool isCourseActiveForStudent(
	const vector<Registration>& registrationList,
	const string& studentID,
	const string& courseCode
) {
	for (const Registration& registration : registrationList) {
		if (registration.studentID == studentID &&
			registration.courseCode == courseCode &&
			registration.registrationStatus == "Active") {
			return true;
		}
	}

	return false;
}

void displayStudentCourses(
	const string& studentID,
	const vector<Registration>& registrationList,
	bool activeOnly = true
) {
	bool found = false;
	int number = 1;

	for (const Registration& registration : registrationList) {
		if (registration.studentID == studentID) {

			if (activeOnly &&
				registration.registrationStatus != "Active") {
				continue;
			}

			cout << number << ". "
				<< registration.courseName
				<< " (" << registration.courseCode << ")"
				<< " - RM "
				<< fixed << setprecision(2)
				<< registration.courseFee
				<< "\n";

			number++;
			found = true;
		}
	}

	if (!found) {
		cout << "No registered courses found.\n";
	}
}

vector<int> getActiveRegistrationIndexes(
	const vector<Registration>& registrationList,
	const string& studentID
) {
	vector<int> indexes;

	for (size_t i = 0; i < registrationList.size(); i++) {
		if (registrationList[i].studentID == studentID &&
			registrationList[i].registrationStatus == "Active") {
			indexes.push_back(static_cast<int>(i));
		}
	}

	return indexes;
}

void registerCourse(
	vector<Registration>& registrationList,
	const vector<Student>& studentList,
	const vector<Course>& courseCatalog
) {
	clearScreen();

	printHeader("REGISTER COURSE");

	int studentIndex = selectStudent(studentList);

	if (studentIndex == -1) {
		pauseScreen();
		return;
	}

	const Student& student = studentList[studentIndex];

	printSection("STUDENT SELECTED");
	printBoxLine("Student Name : " + student.name);
	printBoxLine("Student ID   : " + student.studentID);
	printLine('=');

	cout << "\nCurrent Active Courses:\n";
	displayStudentCourses(
		student.studentID,
		registrationList,
		true
	);

	cout << "\n";
	printSection("AVAILABLE COURSES");

	vector<int> availableCourses;

	for (size_t i = 0; i < courseCatalog.size(); i++) {
		if (!isCourseActiveForStudent(
			registrationList,
			student.studentID,
			courseCatalog[i].courseCode)) {

			availableCourses.push_back(static_cast<int>(i));

			cout << availableCourses.size()
				<< ". "
				<< courseCatalog[i].courseName
				<< " ("
				<< courseCatalog[i].courseCode
				<< ") - RM "
				<< fixed << setprecision(2)
				<< courseCatalog[i].courseFee
				<< "\n";
		}
	}

	if (availableCourses.empty()) {
		cout << "Student is already registered for all courses.\n";
		pauseScreen();
		return;
	}

	cout << "\n";

	int choice = readInt(
		"Enter Course Number to Register: ",
		1,
		static_cast<int>(availableCourses.size())
	);

	int courseIndex = availableCourses[choice - 1];

	Registration newRegistration;

	newRegistration.studentID = student.studentID;
	newRegistration.courseCode =
		courseCatalog[courseIndex].courseCode;

	newRegistration.courseName =
		courseCatalog[courseIndex].courseName;

	newRegistration.courseFee =
		courseCatalog[courseIndex].courseFee;

	newRegistration.registrationStatus = "Active";

	registrationList.push_back(newRegistration);

	cout << "\n";
	printLine('=');
	printCentered("COURSE SUCCESSFULLY REGISTERED");
	printLine('=');

	printBoxLine("Student : " + student.name);
	printBoxLine(
		"Course  : " +
		newRegistration.courseName
	);

	printLine('=');

	pauseScreen();
}

void dropCourse(
	vector<Registration>& registrationList,
	const vector<Student>& studentList
) {
	clearScreen();

	printHeader("DROP COURSE");

	int studentIndex = selectStudent(studentList);

	if (studentIndex == -1) {
		pauseScreen();
		return;
	}

	const Student& student = studentList[studentIndex];

	printSection("STUDENT SELECTED");

	printBoxLine("Student Name : " + student.name);
	printBoxLine("Student ID   : " + student.studentID);

	printLine('=');

	vector<int> activeIndexes =
		getActiveRegistrationIndexes(
			registrationList,
			student.studentID
		);

	if (activeIndexes.empty()) {
		cout << "\nThis student has no active course registrations.\n";
		pauseScreen();
		return;
	}

	cout << "\n";
	printSection("COURSES REGISTERED");

	for (size_t i = 0; i < activeIndexes.size(); i++) {
		const Registration& registration =
			registrationList[activeIndexes[i]];

		cout << i + 1 << ". "
			<< registration.courseName
			<< " ("
			<< registration.courseCode
			<< ")\n";
	}

	cout << "\n";

	int choice = readInt(
		"Enter number to drop selected course: ",
		1,
		static_cast<int>(activeIndexes.size())
	);

	int registrationIndex = activeIndexes[choice - 1];

	string droppedCourse =
		registrationList[registrationIndex].courseName;

	registrationList[registrationIndex].registrationStatus =
		"Dropped";

	cout << "\n";
	printLine('=');

	string message =
		droppedCourse +
		" course dropped for " +
		student.name;

	printCentered(message);

	printLine('=');

	pauseScreen();
}

void viewRegisteredCourses(
	const vector<Registration>& registrationList,
	const vector<Student>& studentList
) {
	clearScreen();

	printHeader("VIEW REGISTERED COURSES");

	int studentIndex = selectStudent(studentList);

	if (studentIndex == -1) {
		pauseScreen();
		return;
	}

	const Student& student = studentList[studentIndex];

	printSection("STUDENT COURSE LIST");

	printBoxLine("Student Name : " + student.name);
	printBoxLine("Student ID   : " + student.studentID);

	printLine('=');

	cout << "\nCourse Registered:\n\n";

	vector<int> indexes =
		getActiveRegistrationIndexes(
			registrationList,
			student.studentID
		);

	if (indexes.empty()) {
		cout << "No active courses registered.\n";
	}
	else {
		for (size_t i = 0; i < indexes.size(); i++) {
			const Registration& registration =
				registrationList[indexes[i]];

			cout << i + 1
				<< ". "
				<< registration.courseName
				<< " ("
				<< registration.courseCode
				<< ") - RM "
				<< fixed << setprecision(2)
				<< registration.courseFee
				<< "\n";
		}
	}

	pauseScreen();
}

void registrationSummary(
	const vector<Registration>& registrationList,
	const vector<Student>& studentList
) {
	clearScreen();

	printHeader("REGISTRATION SUMMARY");

	if (registrationList.empty()) {
		cout << "No registration records available.\n";
		pauseScreen();
		return;
	}

	cout << left
		<< setw(15) << "Student ID"
		<< setw(25) << "Student Name"
		<< setw(25) << "Course"
		<< setw(12) << "Status"
		<< "\n";

	printLine('-');

	for (const Registration& registration : registrationList) {

		string studentName = "Unknown";

		int index =
			findStudentIndex(
				studentList,
				registration.studentID
			);

		if (index != -1) {
			studentName = studentList[index].name;
		}

		cout << left
			<< setw(15) << registration.studentID
			<< setw(25) << studentName
			<< setw(25) << registration.courseName
			<< setw(12) << registration.registrationStatus
			<< "\n";
	}

	printLine('-');

	pauseScreen();
}

void courseRegistrationMenu(
	vector<Registration>& registrationList,
	const vector<Student>& studentList,
	const vector<Course>& courseCatalog
) {
	while (true) {
		clearScreen();

		printHeader("COURSE REGISTRATION MODULE");

		printBoxLine("1. Register Course");
		printBoxLine("2. Drop Course");
		printBoxLine("3. View Registered Courses");
		printBoxLine("4. Display Registration Summary");
		printBoxLine("5. View Course Catalog");
		printBoxLine("6. Return to Main Menu");

		printLine('=');

		int choice = readInt("Enter your choice (1-6): ", 1, 6);

		switch (choice) {
		case 1:
			if (studentList.empty()) {
				cout << "\nPlease register a student first.\n";
				pauseScreen();
			}
			else {
				registerCourse(
					registrationList,
					studentList,
					courseCatalog
				);
			}
			break;

		case 2:
			dropCourse(
				registrationList,
				studentList
			);
			break;

		case 3:
			viewRegisteredCourses(
				registrationList,
				studentList
			);
			break;

		case 4:
			registrationSummary(
				registrationList,
				studentList
			);
			break;

		case 5:
			clearScreen();
			printHeader("COURSE CATALOG");
			displayCourseCatalog(courseCatalog);
			pauseScreen();
			break;

		case 6:
			return;
		}
	}
}

bool parseTimePart(
	const string& value,
	int& hour,
	int& minute
) {
	if (value.length() != 5 ||
		value[2] != ':' ||
		!isdigit(value[0]) ||
		!isdigit(value[1]) ||
		!isdigit(value[3]) ||
		!isdigit(value[4])) {
		return false;
	}

	hour =
		(value[0] - '0') * 10 +
		(value[1] - '0');

	minute =
		(value[3] - '0') * 10 +
		(value[4] - '0');

	if (hour < 0 || hour > 23) {
		return false;
	}

	if (minute < 0 || minute > 59) {
		return false;
	}

	return true;
}

bool parseTimeRange(
	const string& timeRange,
	int& startMinutes,
	int& endMinutes
) {
	if (timeRange.length() != 11 ||
		timeRange[5] != '-') {
		return false;
	}

	string start =
		timeRange.substr(0, 5);

	string end =
		timeRange.substr(6, 5);

	int startHour;
	int startMinute;
	int endHour;
	int endMinute;

	if (!parseTimePart(
		start,
		startHour,
		startMinute)) {
		return false;
	}

	if (!parseTimePart(
		end,
		endHour,
		endMinute)) {
		return false;
	}

	startMinutes =
		startHour * 60 + startMinute;

	endMinutes =
		endHour * 60 + endMinute;

	if (endMinutes <= startMinutes) {
		return false;
	}

	return true;
}

string readTimeRange() {
	while (true) {
		cout << "Enter Time (HH:MM-HH:MM, e.g. 09:00-11:00): ";

		string time;
		getline(cin, time);

		time = trim(time);

		int startMinutes;
		int endMinutes;

		if (!parseTimeRange(
			time,
			startMinutes,
			endMinutes)) {

			cout << "ERROR: Invalid time format.\n";
			cout << "Example: 09:00-11:00\n\n";
			continue;
		}

		return time;
	}
}

bool schedulesConflict(
	const Schedule& first,
	const Schedule& second
) {
	if (first.day != second.day) {
		return false;
	}

	int firstStart;
	int firstEnd;
	int secondStart;
	int secondEnd;

	if (!parseTimeRange(
		first.time,
		firstStart,
		firstEnd)) {
		return false;
	}

	if (!parseTimeRange(
		second.time,
		secondStart,
		secondEnd)) {
		return false;
	}

	bool overlap =
		firstStart < secondEnd &&
		secondStart < firstEnd;

	if (!overlap) {
		return false;
	}

	if (first.classroom == second.classroom) {
		return true;
	}

	if (first.lecturer == second.lecturer) {
		return true;
	}

	return false;
}

int selectSchedule(
	const vector<Schedule>& scheduleList
) {
	if (scheduleList.empty()) {
		cout << "No schedule records available.\n";
		return -1;
	}

	printSection("SELECT SCHEDULE");

	for (size_t i = 0; i < scheduleList.size(); i++) {
		cout << i + 1 << ". "
			<< scheduleList[i].courseName
			<< " | "
			<< scheduleList[i].day
			<< " | "
			<< scheduleList[i].time
			<< " | Room: "
			<< scheduleList[i].classroom
			<< "\n";
	}

	return readInt(
		"Enter Schedule Number: ",
		1,
		static_cast<int>(scheduleList.size())
	) - 1;
}

void assignSchedule(
	vector<Schedule>& scheduleList,
	const vector<Course>& courseCatalog
) {
	clearScreen();

	printHeader("ASSIGN CLASS SCHEDULE");

	int courseIndex =
		selectCourse(courseCatalog);

	Schedule newSchedule;

	newSchedule.courseCode =
		courseCatalog[courseIndex].courseCode;

	newSchedule.courseName =
		courseCatalog[courseIndex].courseName;

	cout << "\nSelected Course: "
		<< newSchedule.courseName
		<< "\n";

	cout << "\nSelect Day:\n";
	newSchedule.day = readDay();

	newSchedule.time = readTimeRange();

	newSchedule.classroom =
		readNonEmptyText(
			"Enter Classroom (e.g. TA241): "
		);

	newSchedule.lecturer =
		readNonEmptyText(
			"Enter Lecturer/Tutor Name: "
		);

	for (const Schedule& existing :
		scheduleList) {

		if (schedulesConflict(
			existing,
			newSchedule)) {

			cout << "\n";
			printLine('=');
			printCentered("SCHEDULE CONFLICT DETECTED");
			printLine('=');

			if (existing.classroom ==
				newSchedule.classroom) {

				cout << "Classroom "
					<< newSchedule.classroom
					<< " is already booked.\n";
			}

			if (existing.lecturer ==
				newSchedule.lecturer) {

				cout << "Lecturer "
					<< newSchedule.lecturer
					<< " is already teaching.\n";
			}

			pauseScreen();
			return;
		}
	}

	scheduleList.push_back(newSchedule);

	cout << "\n";
	printLine('=');
	printCentered("SCHEDULE SUCCESSFULLY ASSIGNED");
	printLine('=');

	pauseScreen();
}

void viewSchedule(
	const vector<Schedule>& scheduleList
) {
	clearScreen();

	printHeader("CLASS TIMETABLE");

	if (scheduleList.empty()) {
		cout << "No class schedules available.\n";
		pauseScreen();
		return;
	}

	for (size_t i = 0; i < scheduleList.size(); i++) {

		cout << "\n";
		printLine('-');

		cout << "Schedule #" << i + 1 << "\n";
		cout << "Course    : "
			<< scheduleList[i].courseName
			<< "\n";

		cout << "Day       : "
			<< scheduleList[i].day
			<< "\n";

		cout << "Time      : "
			<< scheduleList[i].time
			<< "\n";

		cout << "Classroom : "
			<< scheduleList[i].classroom
			<< "\n";

		cout << "Lecturer  : "
			<< scheduleList[i].lecturer
			<< "\n";
	}

	printLine('-');

	pauseScreen();
}

void updateSchedule(
	vector<Schedule>& scheduleList
) {
	clearScreen();

	printHeader("UPDATE SCHEDULE");

	int index = selectSchedule(scheduleList);

	if (index == -1) {
		pauseScreen();
		return;
	}

	Schedule oldSchedule =
		scheduleList[index];

	Schedule updatedSchedule =
		scheduleList[index];

	cout << "\nUpdating schedule for: "
		<< updatedSchedule.courseName
		<< "\n\n";

	cout << "Select New Day:\n";
	updatedSchedule.day = readDay();

	updatedSchedule.time = readTimeRange();

	updatedSchedule.classroom =
		readNonEmptyText(
			"Enter New Classroom: "
		);

	updatedSchedule.lecturer =
		readNonEmptyText(
			"Enter New Lecturer: "
		);

	for (size_t i = 0;
		i < scheduleList.size();
		i++) {

		if (i == static_cast<size_t>(index)) {
			continue;
		}

		if (schedulesConflict(
			scheduleList[i],
			updatedSchedule)) {

			cout << "\n";
			printLine('=');
			printCentered("UPDATE FAILED - SCHEDULE CONFLICT");
			printLine('=');

			pauseScreen();
			return;
		}
	}

	scheduleList[index] =
		updatedSchedule;

	cout << "\n";
	printLine('=');
	printCentered("SCHEDULE SUCCESSFULLY UPDATED");
	printLine('=');

	pauseScreen();
}

void searchSchedule(
	const vector<Schedule>& scheduleList
) {
	clearScreen();

	printHeader("SEARCH SCHEDULE");

	if (scheduleList.empty()) {
		cout << "No schedule records available.\n";
		pauseScreen();
		return;
	}

	int index =
		selectSchedule(scheduleList);

	if (index != -1) {
		const Schedule& schedule =
			scheduleList[index];

		printSection("SCHEDULE DETAILS");

		printBoxLine(
			"Course    : " +
			schedule.courseName
		);

		printBoxLine(
			"Day       : " +
			schedule.day
		);

		printBoxLine(
			"Time      : " +
			schedule.time
		);

		printBoxLine(
			"Classroom : " +
			schedule.classroom
		);

		printBoxLine(
			"Lecturer  : " +
			schedule.lecturer
		);

		printLine('=');
	}

	pauseScreen();
}

void scheduleManagementMenu(
	vector<Schedule>& scheduleList,
	const vector<Course>& courseCatalog
) {
	while (true) {
		clearScreen();

		printHeader("SCHEDULE MANAGEMENT MODULE");

		printBoxLine("1. Assign Class Schedule");
		printBoxLine("2. View Timetable");
		printBoxLine("3. Update Schedule");
		printBoxLine("4. Search Schedule");
		printBoxLine("5. Return to Main Menu");

		printLine('=');

		int choice =
			readInt(
				"Enter your choice (1-5): ",
				1,
				5
			);

		switch (choice) {
		case 1:
			assignSchedule(
				scheduleList,
				courseCatalog
			);
			break;

		case 2:
			viewSchedule(scheduleList);
			break;

		case 3:
			updateSchedule(scheduleList);
			break;

		case 4:
			searchSchedule(scheduleList);
			break;

		case 5:
			return;
		}
	}
}

double calculateTuitionFee(
	const string& studentID,
	const vector<Registration>& registrationList
) {
	double totalFee = 0.0;
	int activeCourses = 0;

	for (const Registration& registration :
		registrationList) {

		if (registration.studentID == studentID &&
			registration.registrationStatus == "Active") {

			totalFee += registration.courseFee;
			activeCourses++;
		}
	}

	if (activeCourses >= 3) {
		totalFee *= (1.0 - MULTI_COURSE_DISCOUNT);
	}

	return totalFee;
}

double calculatePreviousPayments(
	const string& studentID,
	const vector<Payment>& paymentList
) {
	double totalPaid = 0.0;

	for (const Payment& payment :
		paymentList) {

		if (payment.studentID == studentID) {
			totalPaid += payment.amountPaid;
		}
	}

	return totalPaid;
}

string generatePaymentID(
	const vector<Payment>& paymentList
) {
	int number =
		static_cast<int>(paymentList.size()) + 1;

	while (true) {
		stringstream ss;

		ss << "PAY"
			<< setfill('0')
			<< setw(4)
			<< number;

		string candidate =
			ss.str();

		bool exists = false;

		for (const Payment& payment :
			paymentList) {

			if (payment.paymentID ==
				candidate) {

				exists = true;
				break;
			}
		}

		if (!exists) {
			return candidate;
		}

		number++;
	}
}

void processPayment(
	vector<Payment>& paymentList,
	const vector<Registration>& registrationList,
	const vector<Student>& studentList
) {
	clearScreen();

	printHeader("PROCESS PAYMENT");

	int studentIndex =
		selectStudent(studentList);

	if (studentIndex == -1) {
		pauseScreen();
		return;
	}

	const Student& student =
		studentList[studentIndex];

	double tuitionFee =
		calculateTuitionFee(
			student.studentID,
			registrationList
		);

	if (tuitionFee <= 0.0) {
		cout << "\n";
		printLine('=');
		printCentered("NO ACTIVE COURSES FOUND");
		printLine('=');

		cout << "This student has no active course registrations.\n";

		pauseScreen();
		return;
	}

	double previousPaid =
		calculatePreviousPayments(
			student.studentID,
			paymentList
		);

	double currentBalance =
		tuitionFee - previousPaid;

	if (currentBalance < 0) {
		currentBalance = 0;
	}

	printSection("PAYMENT SUMMARY");

	printBoxLine(
		"Student Name : " +
		student.name
	);

	printBoxLine(
		"Student ID   : " +
		student.studentID
	);

	printBoxLine(
		"Tuition Fee  : RM " + 
		to_string(tuitionFee)
	);

	printBoxLine(
		"Previously Paid : RM " +
		to_string(previousPaid)
	);

	printBoxLine(
		"Current Balance : RM " +
		to_string(currentBalance)
	);

	printLine('=');

	if (currentBalance <= 0.0) {
		cout << "\nThis student's tuition has already been fully paid.\n";
		pauseScreen();
		return;
	}

	cout << "\n";

	double amount =
		readDouble(
			"Enter Amount to Pay (RM): ",
			0.01,
			currentBalance
		);

	Payment newPayment;

	newPayment.studentID =
		student.studentID;

	newPayment.paymentID =
		generatePaymentID(paymentList);

	newPayment.tuitionFee =
		tuitionFee;

	newPayment.amountPaid =
		amount;

	newPayment.balanceAfterPayment =
		currentBalance - amount;

	if (newPayment.balanceAfterPayment <= 0.0) {
		newPayment.balanceAfterPayment = 0.0;
		newPayment.paymentStatus = "Paid";
	}
	else {
		newPayment.paymentStatus = "Outstanding";
	}

	paymentList.push_back(newPayment);

	cout << "\n";
	printLine('=');
	printCentered("PAYMENT SUCCESSFULLY PROCESSED");
	printLine('=');

	printBoxLine(
		"Payment ID : " +
		newPayment.paymentID
	);

	printBoxLine(
		"Student    : " +
		student.name
	);

	printBoxLine(
		"Amount Paid: RM " +
		to_string(newPayment.amountPaid)
	);

	printBoxLine(
		"Balance    : RM " +
		to_string(newPayment.balanceAfterPayment)
	);

	printBoxLine(
		"Status     : " +
		newPayment.paymentStatus
	);

	printLine('=');

	pauseScreen();
}

void printReceipt(
	const vector<Payment>& paymentList,
	const vector<Student>& studentList
) {
	clearScreen();

	printHeader("PRINT RECEIPT");

	if (paymentList.empty()) {
		cout << "No payment records available.\n";
		pauseScreen();
		return;
	}

	cout << "\nAvailable Payments:\n\n";

	for (size_t i = 0;
		i < paymentList.size();
		i++) {

		string studentName = "Unknown";

		int index =
			findStudentIndex(
				studentList,
				paymentList[i].studentID
			);

		if (index != -1) {
			studentName =
				studentList[index].name;
		}

		cout << i + 1
			<< ". "
			<< paymentList[i].paymentID
			<< " - "
			<< studentName
			<< " - RM "
			<< fixed << setprecision(2)
			<< paymentList[i].amountPaid
			<< "\n";
	}

	cout << "\n";

	int choice =
		readInt(
			"Enter Payment Number: ",
			1,
			static_cast<int>(
				paymentList.size()
				)
		);

	const Payment& payment =
		paymentList[choice - 1];

	string studentName = "Unknown";

	int studentIndex =
		findStudentIndex(
			studentList,
			payment.studentID
		);

	if (studentIndex != -1) {
		studentName =
			studentList[studentIndex].name;
	}

	cout << "\n";

	printLine('=');
	printCentered("OFFICIAL PAYMENT RECEIPT");
	printLine('=');

	printBoxLine(
		"Payment ID       : " +
		payment.paymentID
	);

	printBoxLine(
		"Student Name     : " +
		studentName
	);

	printBoxLine(
		"Student ID       : " +
		payment.studentID
	);

	printBoxLine(
		"Total Tuition    : RM " +
		to_string(payment.tuitionFee)
	);

	printBoxLine(
		"Amount Paid      : RM " +
		to_string(payment.amountPaid)
	);

	printBoxLine(
		"Balance Remaining: RM " +
		to_string(payment.balanceAfterPayment)
	);

	printBoxLine(
		"Payment Status   : " +
		payment.paymentStatus
	);

	printLine('=');

	pauseScreen();
}

void paymentStatistics(
	const vector<Payment>& paymentList,
	const vector<Student>& studentList
) {
	clearScreen();

	printHeader("PAYMENT & INCOME STATISTICS");

	if (paymentList.empty()) {
		cout << "No payment records available.\n";
		pauseScreen();
		return;
	}

	double totalIncome = 0.0;

	cout << left
		<< setw(14) << "Payment ID"
		<< setw(25) << "Student"
		<< setw(15) << "Amount"
		<< setw(15) << "Status"
		<< "\n";

	printLine('-');

	for (const Payment& payment :
		paymentList) {

		string studentName = "Unknown";

		int index =
			findStudentIndex(
				studentList,
				payment.studentID
			);

		if (index != -1) {
			studentName =
				studentList[index].name;
		}

		cout << left
			<< setw(14)
			<< payment.paymentID
			<< setw(25)
			<< studentName
			<< setw(15)
			<< ("RM " +
				to_string(
					payment.amountPaid))
			<< setw(15)
			<< payment.paymentStatus
			<< "\n";

		totalIncome +=
			payment.amountPaid;
	}

	printLine('-');

	cout << fixed << setprecision(2);

	cout << "Total Transactions : "
		<< paymentList.size()
		<< "\n";

	cout << "Total Income       : RM "
		<< totalIncome
		<< "\n";

	printLine('=');

	pauseScreen();
}

void billingAndReportingMenu(
	vector<Payment>& paymentList,
	const vector<Registration>& registrationList,
	const vector<Student>& studentList
) {
	while (true) {
		clearScreen();

		printHeader("BILLING & REPORTING MODULE");

		printBoxLine("1. Process Payment");
		printBoxLine("2. Print Receipt");
		printBoxLine("3. Payment & Income Statistics");
		printBoxLine("4. Return to Main Menu");

		printLine('=');

		int choice =
			readInt(
				"Enter your choice (1-4): ",
				1,
				4
			);

		switch (choice) {
		case 1:
			processPayment(
				paymentList,
				registrationList,
				studentList
			);
			break;

		case 2:
			printReceipt(
				paymentList,
				studentList
			);
			break;

		case 3:
			paymentStatistics(
				paymentList,
				studentList
			);
			break;

		case 4:
			return;
		}
	}
}

bool isValidDate(const string& date) {
	if (date.length() != 10) {
		return false;
	}

	if (date[2] != '/' ||
		date[5] != '/') {
		return false;
	}

	if (!isdigit(date[0]) ||
		!isdigit(date[1]) ||
		!isdigit(date[3]) ||
		!isdigit(date[4]) ||
		!isdigit(date[6]) ||
		!isdigit(date[7]) ||
		!isdigit(date[8]) ||
		!isdigit(date[9])) {
		return false;
	}

	int day =
		(date[0] - '0') * 10 +
		(date[1] - '0');

	int month =
		(date[3] - '0') * 10 +
		(date[4] - '0');

	int year =
		(date[6] - '0') * 1000 +
		(date[7] - '0') * 100 +
		(date[8] - '0') * 10 +
		(date[9] - '0');

	if (year < 2000 || year > 2100) {
		return false;
	}

	if (month < 1 || month > 12) {
		return false;
	}

	int daysInMonth[] = {
		31, 28, 31, 30,
		31, 30, 31, 31,
		30, 31, 30, 31
	};

	bool leapYear =
		(year % 400 == 0) ||
		(year % 4 == 0 &&
			year % 100 != 0);

	if (leapYear) {
		daysInMonth[1] = 29;
	}

	if (day < 1 ||
		day > daysInMonth[month - 1]) {
		return false;
	}

	return true;
}

string readDate() {
	while (true) {
		cout << "Enter Date (DD/MM/YYYY, e.g. 25/08/2026): ";

		string date;
		getline(cin, date);

		date = trim(date);

		if (!isValidDate(date)) {
			cout << "ERROR: Invalid date.\n";
			cout << "Example: 25/08/2026\n\n";
			continue;
		}

		return date;
	}
}

bool attendanceExists(
	const vector<Attendance>& attendanceList,
	const string& studentID,
	const string& courseCode,
	const string& date
) {
	for (const Attendance& attendance :
		attendanceList) {

		if (attendance.studentID == studentID &&
			attendance.courseCode == courseCode &&
			attendance.date == date) {
			return true;
		}
	}

	return false;
}

void recordAttendance(
	vector<Attendance>& attendanceList,
	const vector<Registration>& registrationList,
	const vector<Student>& studentList
) {
	clearScreen();

	printHeader("RECORD STUDENT ATTENDANCE");

	int studentIndex =
		selectStudent(studentList);

	if (studentIndex == -1) {
		pauseScreen();
		return;
	}

	const Student& student =
		studentList[studentIndex];

	vector<int> activeCourses =
		getActiveRegistrationIndexes(
			registrationList,
			student.studentID
		);

	if (activeCourses.empty()) {
		cout << "\nThis student has no active courses.\n";
		pauseScreen();
		return;
	}

	printSection("STUDENT SELECTED");

	printBoxLine(
		"Student Name : " +
		student.name
	);

	printLine('=');

	cout << "\nRegistered Courses:\n\n";

	for (size_t i = 0;
		i < activeCourses.size();
		i++) {

		cout << i + 1
			<< ". "
			<< registrationList[
				activeCourses[i]]
			.courseName
			<< "\n";
	}

	int courseChoice =
		readInt(
			"\nSelect Course Number: ",
			1,
			static_cast<int>(
				activeCourses.size()
				)
		);

	int registrationIndex =
		activeCourses[
			courseChoice - 1];

	string courseCode =
		registrationList[
			registrationIndex].courseCode;

	string date =
		readDate();

	if (attendanceExists(
		attendanceList,
		student.studentID,
		courseCode,
		date)) {

		cout << "\nERROR: Attendance for this date "
			<< "has already been recorded.\n";

		pauseScreen();
		return;
	}

	cout << "\nAttendance Status:\n";
	cout << "1. Present\n";
	cout << "2. Absent\n";

	int statusChoice =
		readInt(
			"Select Status (1-2): ",
			1,
			2
		);

	Attendance newAttendance;

	newAttendance.studentID =
		student.studentID;

	newAttendance.courseCode =
		courseCode;

	newAttendance.date =
		date;

	newAttendance.status =
		(statusChoice == 1) ? 'P' : 'A';

	attendanceList.push_back(
		newAttendance
	);

	cout << "\n";
	printLine('=');
	printCentered("ATTENDANCE SUCCESSFULLY RECORDED");
	printLine('=');

	pauseScreen();
}

void viewAttendance(
	const vector<Attendance>& attendanceList,
	const vector<Student>& studentList
) {
	clearScreen();

	printHeader("VIEW ATTENDANCE");

	int studentIndex =
		selectStudent(studentList);

	if (studentIndex == -1) {
		pauseScreen();
		return;
	}

	const Student& student =
		studentList[studentIndex];

	printSection("ATTENDANCE RECORD");

	printBoxLine(
		"Student Name : " +
		student.name
	);

	printBoxLine(
		"Student ID   : " +
		student.studentID
	);

	printLine('=');

	bool found = false;

	for (const Attendance& attendance :
		attendanceList) {

		if (attendance.studentID ==
			student.studentID) {

			cout << "Course : "
				<< attendance.courseCode
				<< "\n";

			cout << "Date   : "
				<< attendance.date
				<< "\n";

			cout << "Status : "
				<< (attendance.status == 'P'
					? "Present"
					: "Absent")
				<< "\n";

			printLine('-');

			found = true;
		}
	}

	if (!found) {
		cout << "No attendance records found.\n";
	}

	pauseScreen();
}

void attendanceMenu(
	vector<Attendance>& attendanceList,
	const vector<Registration>& registrationList,
	const vector<Student>& studentList
) {
	while (true) {
		clearScreen();

		printHeader("ATTENDANCE TRACKING MODULE");

		printBoxLine("1. Record Attendance");
		printBoxLine("2. View Attendance");
		printBoxLine("3. Return to Main Menu");

		printLine('=');

		int choice =
			readInt(
				"Enter your choice (1-3): ",
				1,
				3
			);

		switch (choice) {
		case 1:
			recordAttendance(
				attendanceList,
				registrationList,
				studentList
			);
			break;

		case 2:
			viewAttendance(
				attendanceList,
				studentList
			);
			break;

		case 3:
			return;
		}
	}
}

string starRating(int rating) {
	string result;

	for (int i = 1; i <= 5; i++) {
		if (i <= rating) {
			result += "*";
		}
		else {
			result += "-";
		}
	}

	return result;
}

int findReviewIndex(
	const vector<Review>& reviewList,
	const string& studentID
) {
	for (size_t i = 0;
		i < reviewList.size();
		i++) {

		if (reviewList[i].studentID ==
			studentID) {

			return static_cast<int>(i);
		}
	}

	return -1;
}

int calculateOverallRating(
	const Review& review
) {
	int total =
		review.behaviour +
		review.classPerformance +
		review.participation +
		review.punctuality;

	return static_cast<int>(
		(total + 2) / 4
		);
}

void displayReview(
	const Review& review,
	const string& studentName
) {
	int overall =
		calculateOverallRating(review);

	printSection("STUDENT REVIEW");

	printBoxLine(
		"Student Name : " +
		studentName
	);

	printBoxLine(
		"Student ID   : " +
		review.studentID
	);

	printLine('-');

	cout << left
		<< setw(25)
		<< "Behaviour"
		<< starRating(review.behaviour)
		<< " (" << review.behaviour
		<< "/5)\n";

	cout << left
		<< setw(25)
		<< "Class Performance"
		<< starRating(review.classPerformance)
		<< " (" << review.classPerformance
		<< "/5)\n";

	cout << left
		<< setw(25)
		<< "Participation"
		<< starRating(review.participation)
		<< " (" << review.participation
		<< "/5)\n";

	cout << left
		<< setw(25)
		<< "Punctuality"
		<< starRating(review.punctuality)
		<< " (" << review.punctuality
		<< "/5)\n";

	printLine('-');

	cout << left
		<< setw(25)
		<< "Overall Rating"
		<< starRating(overall)
		<< " (" << overall
		<< "/5)\n";

	printLine('-');

	cout << "Comments:\n";
	cout << review.comment << "\n";

	printLine('=');
}

int readRating(
	const string& category,
	int currentRating = 0
) {
	cout << "\n";
	cout << category << "\n";
	cout << "1. *----  Very Poor\n";
	cout << "2. **---  Poor\n";
	cout << "3. ***--  Average\n";
	cout << "4. ****-  Good\n";
	cout << "5. *****  Excellent\n";

	if (currentRating > 0) {
		cout << "Current Rating: "
			<< currentRating
			<< "/5\n";
	}

	return readInt(
		"Enter Rating (1-5): ",
		1,
		5
	);
}

void saveReviews(
	const vector<Review>& reviewList
) {
	ofstream file(REVIEW_FILE);

	if (!file) {
		return;
	}

	for (const Review& review :
		reviewList) {

		string safeComment =
			review.comment;

		for (char& c : safeComment) {
			if (c == '|') {
				c = '/';
			}
		}

		file << review.studentID
			<< "|"
			<< review.behaviour
			<< "|"
			<< review.classPerformance
			<< "|"
			<< review.participation
			<< "|"
			<< review.punctuality
			<< "|"
			<< safeComment
			<< "\n";
	}

	file.close();
}

void loadReviews(
	vector<Review>& reviewList
) {
	ifstream file(REVIEW_FILE);

	if (!file) {
		return;
	}

	string line;

	while (getline(file, line)) {

		if (trim(line).empty()) {
			continue;
		}

		stringstream ss(line);

		Review review;

		string behaviour;
		string performance;
		string participation;
		string punctuality;

		getline(ss, review.studentID, '|');
		getline(ss, behaviour, '|');
		getline(ss, performance, '|');
		getline(ss, participation, '|');
		getline(ss, punctuality, '|');
		getline(ss, review.comment);

		try {
			review.behaviour =
				stoi(behaviour);

			review.classPerformance =
				stoi(performance);

			review.participation =
				stoi(participation);

			review.punctuality =
				stoi(punctuality);

			if (review.behaviour >= 1 &&
				review.behaviour <= 5 &&
				review.classPerformance >= 1 &&
				review.classPerformance <= 5 &&
				review.participation >= 1 &&
				review.participation <= 5 &&
				review.punctuality >= 1 &&
				review.punctuality <= 5) {

				reviewList.push_back(review);
			}
		}
		catch (...) {
		}
	}

	file.close();
}

void giveOrUpdateReview(
	vector<Review>& reviewList,
	const vector<Student>& studentList
) {
	clearScreen();

	printHeader("STUDENT REVIEWS");

	int studentIndex =
		selectStudent(studentList);

	if (studentIndex == -1) {
		pauseScreen();
		return;
	}

	const Student& student =
		studentList[studentIndex];

	int reviewIndex =
		findReviewIndex(
			reviewList,
			student.studentID
		);

	Review review;

	bool editing =
		(reviewIndex != -1);

	if (editing) {
		review =
			reviewList[reviewIndex];

		cout << "\nExisting review found for "
			<< student.name
			<< ".\n";

		displayReview(
			review,
			student.name
		);

		cout << "\n";
		printSection("EDIT REVIEW");
	}
	else {
		review.studentID =
			student.studentID;

		cout << "\nNo review exists for "
			<< student.name
			<< ".\n";

		cout << "Create a new review below.\n";
	}

	review.behaviour =
		readRating(
			"1. Behaviour",
			editing
			? review.behaviour
			: 0
		);

	review.classPerformance =
		readRating(
			"2. Class Performance",
			editing
			? review.classPerformance
			: 0
		);

	review.participation =
		readRating(
			"3. Participation",
			editing
			? review.participation
			: 0
		);

	review.punctuality =
		readRating(
			"4. Punctuality",
			editing
			? review.punctuality
			: 0
		);

	cout << "\n";
	cout << "Enter Lecturer / Management Comments:\n";
	review.comment =
		readNonEmptyText("> ");

	if (editing) {
		reviewList[reviewIndex] =
			review;
	}
	else {
		reviewList.push_back(review);
	}

	saveReviews(reviewList);

	cout << "\n";
	printLine('=');

	if (editing) {
		printCentered("STUDENT REVIEW UPDATED");
	}
	else {
		printCentered("STUDENT REVIEW SAVED");
	}

	printLine('=');

	displayReview(
		review,
		student.name
	);

	pauseScreen();
}

void viewAllReviews(
	const vector<Review>& reviewList,
	const vector<Student>& studentList
) {
	clearScreen();

	printHeader("ALL STUDENT REVIEWS");

	if (reviewList.empty()) {
		cout << "No student reviews available.\n";
		pauseScreen();
		return;
	}

	for (size_t i = 0;
		i < reviewList.size();
		i++) {

		string studentName = "Unknown";

		int studentIndex =
			findStudentIndex(
				studentList,
				reviewList[i].studentID
			);

		if (studentIndex != -1) {
			studentName =
				studentList[studentIndex].name;
		}

		cout << "\n";
		cout << "Review #" << i + 1 << "\n";

		displayReview(
			reviewList[i],
			studentName
		);
	}

	pauseScreen();
}

void searchReview(
	const vector<Review>& reviewList,
	const vector<Student>& studentList
) {
	clearScreen();

	printHeader("SEARCH STUDENT REVIEW");

	int studentIndex =
		selectStudent(studentList);

	if (studentIndex == -1) {
		pauseScreen();
		return;
	}

	const Student& student =
		studentList[studentIndex];

	int reviewIndex =
		findReviewIndex(
			reviewList,
			student.studentID
		);

	if (reviewIndex == -1) {
		cout << "\nNo review found for "
			<< student.name
			<< ".\n";
	}
	else {
		displayReview(
			reviewList[reviewIndex],
			student.name
		);
	}

	pauseScreen();
}

void reviewSummary(
	const vector<Review>& reviewList,
	const vector<Student>& studentList
) {
	clearScreen();

	printHeader("STUDENT REVIEW SUMMARY");

	if (reviewList.empty()) {
		cout << "No review records available.\n";
		pauseScreen();
		return;
	}

	cout << left
		<< setw(25)
		<< "Student Name"
		<< setw(15)
		<< "Student ID"
		<< setw(15)
		<< "Overall"
		<< "\n";

	printLine('-');

	for (const Review& review :
		reviewList) {

		string studentName = "Unknown";

		int studentIndex =
			findStudentIndex(
				studentList,
				review.studentID
			);

		if (studentIndex != -1) {
			studentName =
				studentList[studentIndex].name;
		}

		int overall =
			calculateOverallRating(review);

		cout << left
			<< setw(25)
			<< studentName
			<< setw(15)
			<< review.studentID
			<< setw(15)
			<< starRating(overall)
			<< "\n";
	}

	printLine('-');

	pauseScreen();
}

void reviewsMenu(
	vector<Review>& reviewList,
	const vector<Student>& studentList
) {
	while (true) {
		clearScreen();

		printHeader("STUDENT REVIEWS MANAGEMENT");

		printBoxLine("1. Give / Edit Student Review");
		printBoxLine("2. View All Student Reviews");
		printBoxLine("3. Search Student Review");
		printBoxLine("4. Review Summary");
		printBoxLine("5. Return to Main Menu");

		printLine('=');

		int choice =
			readInt(
				"Enter your choice (1-5): ",
				1,
				5
			);

		switch (choice) {
		case 1:
			giveOrUpdateReview(
				reviewList,
				studentList
			);
			break;

		case 2:
			viewAllReviews(
				reviewList,
				studentList
			);
			break;

		case 3:
			searchReview(
				reviewList,
				studentList
			);
			break;

		case 4:
			reviewSummary(
				reviewList,
				studentList
			);
			break;

		case 5:
			return;
		}
	}
}

void introductionScreen() {
	clearScreen();

	printHeader(
		"WELCOME TO THE TUITION CENTER",
		"Management & Administration System"
	);

	printBoxLine();
	printBoxLine("This system provides an integrated platform for");
	printBoxLine("managing students, courses, schedules, payments,");
	printBoxLine("attendance and student performance reviews.");
	printBoxLine();
	printBoxLine("Main Functional Areas:");
	printBoxLine();
	printBoxLine("1. Student Management");
	printBoxLine("2. Course Registration");
	printBoxLine("3. Schedule Management");
	printBoxLine("4. Billing & Reporting");
	printBoxLine("5. Attendance Tracking");
	printBoxLine("6. Student Reviews");
	printBoxLine();

	printLine('=');

	cout << "\n";
	cout << "Press ENTER to start the system...";
	string temp;
	getline(cin, temp);
}

int main() {

	vector<Student> studentList;
	vector<Registration> registrationList;
	vector<Schedule> scheduleList;
	vector<Payment> paymentList;
	vector<Attendance> attendanceList;
	vector<Review> reviewList;

	vector<Course> courseCatalog =
		createCourseCatalog();

	loadReviews(reviewList);

	introductionScreen();

	while (true) {

		clearScreen();

		printMainMenu();

		int choice =
			readInt(
				"Enter your choice (1-7): ",
				1,
				7
			);

		switch (choice) {

		case 1:

			studentManagementMenu(
				studentList,
				registrationList,
				attendanceList,
				reviewList
			);

			break;

		case 2:

			courseRegistrationMenu(
				registrationList,
				studentList,
				courseCatalog
			);

			break;

		case 3:

			scheduleManagementMenu(
				scheduleList,
				courseCatalog
			);

			break;

		case 4:

			billingAndReportingMenu(
				paymentList,
				registrationList,
				studentList
			);

			break;

		case 5:

			attendanceMenu(
				attendanceList,
				registrationList,
				studentList
			);

			break;

		case 6:

			reviewsMenu(
				reviewList,
				studentList
			);

			break;

		case 7:

			clearScreen();

			printHeader(
				"TUITION CENTER MANAGEMENT SYSTEM"
			);

			cout << "\n";

			printCentered(
				"Thank you for using the system!"
			);

			printCentered(
				"All operations have been completed."
			);

			printLine('=');

			return 0;
		}
	}

	return 0;
}


