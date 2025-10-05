#pragma once
#include <string>

using namespace std;

class Course
{
public:
	int id;
	string title;
	int credits;

	Course(int id, string title, int credits); //Конструктор
};

