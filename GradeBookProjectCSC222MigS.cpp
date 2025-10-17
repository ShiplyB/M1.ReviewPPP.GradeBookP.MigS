//MigSee	CSC222 Prof.Schaffner

/*This program partially filled arrays and parallel arrays
to read the names and grades from a text file and 
display the averages of the entire class and each
individual student.*/

#include <iostream>			//For input output user-program interaction and comprehension
#include <fstream>			//For file access (student names and associated grades
#include <iomanip>			//For output formatting
#include <string>			//To store computer's random choice as a string to be displayed
using namespace std;

void fileRead();				//Reads data from the file into student[] and grade[]
int holdRowCount(int);			//Holds the rows of the array
void allAverageFind();			//Finds the average of the entire class' grades
double holdAllAverage(double);	//Holds the average derived from the previous function
void oneAverageFind();			//Finds the average of each individual student and assigns each value to gradeAverage[]
char romanization(double);			//Converts numeric grade into alphabetic character
void readable();				//Displays information in desired format

const bool debugging = false;		//DEBUGGING STATUS

const int STUDENTS = 30, GRADES = 5;	//Constant index values
string student[STUDENTS];
int grade[STUDENTS][GRADES];
double gradeAverage[STUDENTS];

int main() {
	fileRead();			//Read the data
	allAverageFind();	//Find and store class average
	oneAverageFind();	//Find and store student averages
	readable();			//Display information

	return 0;
}

void fileRead() {
	int rowCount = 0;		//Accumulator for the array's total rows

	//File access
	ifstream inputFile;
	inputFile.open("StudentGrades.txt");

	//Reading from file to arrays
	for (int row = 0; row < STUDENTS; row++) {
		if (inputFile >> student[row]) {
			rowCount++;
			for (int col = 0; col < GRADES; col++)
				inputFile >> grade[row][col];
		}
		else
			break;		//Stops reading from file when file no longer contains names
	}

	inputFile.close();		//Closes file

	holdRowCount(rowCount);		//Holds the value of the accumulator

	//DEBUGGING FUNCTION BEGINS HERE
	if (debugging) {
		for (int row = 0; row < rowCount; row++) {
			cout << student[row] << "\t";
			for (int col = 0; col < GRADES; col++)
				cout << grade[row][col] << "\t";
		cout << endl;
		}
		cout << endl;
	}
	//DEBUGGING FUNCTION ENDS HERE
}

//Holds rows of the array
int holdRowCount(int rowCount) {
	static int rowKeep;
	rowKeep += rowCount;

	return rowKeep;
}

//Finds the average of the entire class' grades
void allAverageFind() {
	int ROWS = holdRowCount(0);		//Extracts the amount of rows from the holding function and assigns it to ROWS
	double totalGrades = 0;			//Holds the total amount of grades of the class as a whole
	double average;					//Hodls the final average of the class
	
	//Cycles through every grade from the file
	for (int row = 0; row < ROWS; row++) {
		for (int col = 0; col < GRADES; col++)
			totalGrades += grade[row][col];
	}

	average = totalGrades / (ROWS * GRADES);		//ROWS (is the amount of students) * GRADES (is the amount of grades per student) = total amount of grades
													//totalGrades (the sum of every grade) / (ROWS * GRADES) (total amount of grades) = average of all grades

	holdAllAverage(average);		//Holds the average of all grades

	//DEBUGGING FUNCTION BEGINS HERE
	if (debugging){
		cout << "Total average: " << average << endl << endl;
	}
	
	//DEBUGGING FUNCTION ENDS HERE
}

//Holds the average derived from the previous function
double holdAllAverage(double average) {
	static double averageKeep;
	averageKeep += average;

	return averageKeep;
}

//Finds the average of each individual student and assigns each value to gradeAverage[]
void oneAverageFind() {
	int ROWS = holdRowCount(0);		//Extracts the amount of rows from the holding function and assigns it to ROWS
	double totalGrade = 0;			//Holds the total grade of each student

	//cycles through each student's grades and finds their sum
	for (int row = 0; row < ROWS; row++) {
		for (int col = 0; col < GRADES; col++)
			totalGrade += grade[row][col];
		gradeAverage[row] = totalGrade / GRADES;
		totalGrade = 0;		//Reset to 0 to find the next student's average
	}

	//DEBUGGING FUNCTION BEGINS HERE
	if (debugging) {
		cout << "Average grade of each student: \n";
		for (int row = 0; row < ROWS; row++) {
			cout << student[row] << "\t";
				cout << gradeAverage[row];
			cout << endl;
		}
		cout << endl;
	}
	//DEBUGGING FUNCTION ENDS HERE
}

//Converts numeric grade into alphabetic character
char romanization(double gradeAverage) {
	//Parameter and return value makes it possible to use this funciton on any desired value during the display phase

	char letterGrade = 'Z';		//Default grade is nonsense to show that grade is out of bounds

	//Number to letter grade conversion
	//Values given by the assignment made values between n10+9 and n10+10 become invalid
	if (gradeAverage >= 90 && gradeAverage <= 100)
		letterGrade = 'A';
	else if (gradeAverage >= 80 && gradeAverage < 90)
		letterGrade = 'B';
	else if (gradeAverage >= 70 && gradeAverage < 80)
		letterGrade = 'C';
	else if (gradeAverage >= 60 && gradeAverage < 70)
		letterGrade = 'D';
	else if (gradeAverage >= 0 && gradeAverage < 60)
		letterGrade = 'F';

	return letterGrade;
}

void readable() {
	int ROWS = holdRowCount(0);					//Extracts the amount of rows from the holding function and assigns it to ROWS
	double allAverage = holdAllAverage(0);		////Extracts the average of the entire class' grades
	//average of each student is stored in the gradeAverage[] array

	//Displays the desired information
	cout << "The total average of every grade is:\t" 
		<< setw(4) << right << allAverage << "%\t" 
		<< romanization(allAverage) << endl << endl
		<< "The average grade of each student is: \n";

	//Cycles through student names and grade averages while using the romanization funciton to display name, grade average, and letter grade
	for (int row = 0; row < ROWS; row++) {
		cout << left << setw(15) << student[row] 
			<< right << setw(4) << gradeAverage[row] << "%\t"
			<< romanization(gradeAverage[row])
			<< endl;
	}
}