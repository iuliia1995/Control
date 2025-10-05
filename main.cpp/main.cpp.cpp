#include <iostream>
#include <libpq-fe.h>
#include "Course.h"

using namespace std;

int CourseDA(PGconn* connection); // Объявить функцию CourseDA

int main() {
    system("chcp 1251");
    setlocale(0, "");

    PGconn* conn = PQconnectdb("host=46.191.173.8 port=5432 dbname=studentdb1 user=postgres password=asdf=1234asdf=1234");

    if (PQstatus(conn) != CONNECTION_OK) {
        cout << "Ошибка подключения к базе данных: " << PQerrorMessage(conn) << endl;
        PQfinish(conn);
        return 1;
    }

    CourseDA(conn);

    PQfinish(conn);
    return 0;
}