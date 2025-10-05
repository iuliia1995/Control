#include <iostream>
#include <libpq-fe.h>
#include "Course.h"

using namespace std;

void insertCourse(PGconn* conn, Course course);
void getAllCourses(PGconn* conn);
void increaseCredits(PGconn* conn, int courseId, int amount);

int CourseDA(PGconn* connection) {
    if (PQstatus(connection) != CONNECTION_OK) {
        cout << "Connection to database failed: " << PQerrorMessage(connection) << endl;
        return -1;
    }

    PGresult* set_encoding = PQexec(connection, "SET client_encoding TO 'UTF8'");
    PQclear(set_encoding);

    cout << "Добавить курс " << endl;
    Course newCourse(0, " students ", 3); // не получилось ввести русский
    insertCourse(connection, newCourse);

    cout << "Все курсы в базе: " << endl;
    getAllCourses(connection);

    cout << "Увеличиваем кредиты..." << endl;
    increaseCredits(connection, 1, 2);

    cout << "Курсы после обновления кредитов: " << endl;
    getAllCourses(connection);

    return 0;
}

void insertCourse(PGconn* conn, Course course) {
    string query = "INSERT INTO courses (title, credits) VALUES ('" + course.title + "', " + to_string(course.credits) + ")";
    PGresult* res = PQexec(conn, query.c_str());

    if (PQresultStatus(res) != PGRES_COMMAND_OK) {
        cout << "Ошибка добавления курса: " << PQerrorMessage(conn) << endl;
    }
    else {
        cout << "Курс успешно добавлен! " << endl;
    }
    PQclear(res);
}

void getAllCourses(PGconn* conn) {
    PGresult* res = PQexec(conn, "SELECT id, title, credits FROM courses");

    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        cout << "Ошибка получения курсов: " << PQerrorMessage(conn) << endl;
        PQclear(res);
        return;
    }

    int rows = PQntuples(res);
    if (rows == 0) {
        cout << "В базе нет курсов" << endl;
    }
    else {
        for (int i = 0; i < rows; i++) {
            cout << "ID: " << PQgetvalue(res, i, 0)
                << ", Название: " << PQgetvalue(res, i, 1)
                << ", Кредиты: " << PQgetvalue(res, i, 2) << endl;
        }
    }
    PQclear(res);
}

void increaseCredits(PGconn* conn, int courseId, int amount) {
    string query = "CALL increase_credits(" + to_string(courseId) + ", " + to_string(amount) + ")";
    PGresult* res = PQexec(conn, query.c_str());

    if (PQresultStatus(res) != PGRES_COMMAND_OK) {
        cout << "Ошибка обновления кредитов: " << PQerrorMessage(conn) << endl;
    }
    else {
        cout << "Кредиты успешно обновлены! " << endl;
    }
    PQclear(res);
}

//----------------------------------------------------------------------------------------------------------------

//1. Что такое деструктор и для чего он нужен ?
// 
//   Это метод класса, который автоматически вызывается при уничтожении объекта. 
// 
//2. Пример перегрузки конструктора класса.

//class MyClass {
//private:
//    int* data;
//public:
//    MyClass() {
//        data = new int[10];
//        cout << "конструктор создан";
//    }
//    ~MyClass() {
//        delete[] data; 
//        cout << "конструктор удален";
//    }
//};
//
//int main() {
//    MyClass obj;
//    return 0; 
//}

//------------------------------------------------------------------------------------------------------------------

//3. Чем отличается массив фиксированной длины от динамического массива ?
//
//   int arr[10];
//   Память выделяется статически. Массив задается во время компиляции или при объявлении, 
//   и не может изменяться во время выполнения программы.
// 
// 
//  int* arr = new int[n]; 
//  Массив задается во время выполнения, динамическое выделение памяти.
//

//------------------------------------------------------------------------------------------------------------------

//4. Что делает ключевое слово const при описании метода класса?
//
//   Метод не изменяет состояние объекта и может быть вызван на константных объектах
//