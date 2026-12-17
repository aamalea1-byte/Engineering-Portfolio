#include <iostream>
using namespace std;

int main()
{
    string studentnames;
    int mark, numberofstudents, totalMarks = 0, highest, lowest;
    char grade;
    double average;

    cout << "Enter number of students: ";
    cin >> numberofstudents;
    for (int i = 0; i < numberofstudents; i++)
{
    cout << "Enter Student names: ";
    cin >> studentnames;
    cout << "Enter marks of the student: ";
    cin  >> mark;

    if (i==0)
    {
        highest = mark;
        lowest = mark;
    }
    
    if (mark > highest)
    {
        highest = mark;
    }
    if (mark < lowest)
    {
        lowest = mark;
    }
    totalMarks += mark;
    
    if(mark >=90 && mark <= 100)
    {
        grade = 'A';
    }
    else if(mark >=80 && mark <= 89)
    {
        grade = 'B';
    }
    else if(mark >=70 && mark <=79)
    {
        grade = 'C';
    }
    else if (mark >=60 && mark <= 69)
    {
        grade = 'D';
    }
    else if (mark < 60)
    {
        grade = 'F';
    }
    cout << "Results: " << studentnames << " got a grade of " << grade << endl;
}

average = totalMarks/numberofstudents;

cout << "\nClass Statistics\n";
cout << "Average Marks: " << average << endl;
cout << "Highest Marks: " << highest << endl;
cout << "Lowest Marks: " << lowest << endl;
return 0;

}