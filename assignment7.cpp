#include <iostream>
#include <iomanip>   
#include <mysql_driver.h>
#include <mysql_connection.h>
#include <cppconn/statement.h>
#include <cppconn/exception.h>

int main() {
    try {
        sql::mysql::MySQL_Driver *driver;
        sql::Connection *con;
        sql::Statement *stmt;

        driver = sql::mysql::get_mysql_driver_instance();

        con = driver->connect(
            "tcp://mysql.eecs.ku.edu:3306",
            "348f25_w669s730",
            "Eiyohci4"
        );

        con->setSchema("348f25_w669s730");

        std::cout << "Connected to MySQL successfully.\n";

        stmt = con->createStatement();

        stmt->execute("DROP TABLE IF EXISTS Course7");
        stmt->execute("CREATE TABLE Course7 LIKE Course");
        stmt->execute("INSERT INTO Course7 SELECT * FROM Course");

        stmt->execute("DROP TABLE IF EXISTS Faculty7");
        stmt->execute("CREATE TABLE Faculty7 LIKE Faculty");
        stmt->execute("INSERT INTO Faculty7 SELECT * FROM Faculty");

        stmt->execute("DROP TABLE IF EXISTS Offering7");
        stmt->execute("CREATE TABLE Offering7 LIKE Offering");
        stmt->execute("INSERT INTO Offering7 SELECT * FROM Offering");

        stmt->execute("DROP TABLE IF EXISTS Student7");
        stmt->execute("CREATE TABLE Student7 LIKE Student");
        stmt->execute("INSERT INTO Student7 SELECT * FROM Student");

        stmt->execute("DROP TABLE IF EXISTS Enrollment7");
        stmt->execute("CREATE TABLE Enrollment7 LIKE Enrollment");
        stmt->execute("INSERT INTO Enrollment7 SELECT * FROM Enrollment");


// Q1
std::cout << "=====================================================================================================================================================\n";
std::cout << "Q1 - Retrieve all student information for those whose major is 'IS' from the Student Table\n";
std::cout << "=====================================================================================================================================================\n\n";

sql::ResultSet *res = stmt->executeQuery(
    "SELECT * FROM Student7 WHERE StdMajor = 'IS';"
);

std::cout << std::left
          << std::setw(15) << "StdNo"
          << std::setw(15) << "FirstName"
          << std::setw(15) << "LastName"
          << std::setw(10) << "Major"
          << std::setw(8)  << "GPA"
          << "\n";
std::cout << std::string(63, '-') << "\n";

while (res->next()) {
    std::cout << std::left
              << std::setw(15) << res->getString("StdNo")
              << std::setw(15) << res->getString("StdFirstName")
              << std::setw(15) << res->getString("StdLastName")
              << std::setw(10) << res->getString("StdMajor")
              << std::setw(8)  << res->getDouble("StdGPA")
              << "\n";
}

delete res;
std::cout << "\n";


// Q2
std::cout << "=====================================================================================================================================================\n";
std::cout << "Q2 - Retrieve the student numbers of students who have enrolled in more than two courses from the Enrollment table.\n";
std::cout << "=====================================================================================================================================================\n\n";

res = stmt->executeQuery(
    "SELECT StdNO FROM Enrollment GROUP BY StdNo HAVING COUNT(StdNo) > 2;"
);

std::cout << std::left << std::setw(15) << "StdNo" << "\n";
std::cout << std::string(15, '-') << "\n";

while (res->next()) {
    std::cout << std::left
              << std::setw(15) << res->getString("StdNo")
              << "\n";
}

delete res;
std::cout << "\n";


// Q3
std::cout << "=====================================================================================================================================================\n";
std::cout << "Q3 - List the first and last names of all professors from the Faculty table who have been employed for more than 15 years as of 2025, including those hired in 2010 or earlier.\n";
std::cout << "=====================================================================================================================================================\n\n";

res = stmt->executeQuery(
    "select FacFirstName, FacLastName from Faculty where FacHireDate REGEXP '^200[0-9]' or FacHireDate REGEXP '^2010' or FacHireDate REGEXP '^1';"
);

std::cout << std::left
          << std::setw(15) << "FirstName"
          << std::setw(15) << "LastName"
          << "\n";
std::cout << std::string(30, '-') << "\n";

while (res->next()) {
    std::cout << std::left
              << std::setw(15) << res->getString("FacFirstName")
              << std::setw(15) << res->getString("FacLastName")
              << "\n";
}

delete res;
std::cout << "\n";


// Q4
std::cout << "=====================================================================================================================================================\n";
std::cout << "Q4 - Retrieve all course numbers from the Offering table that were offered in Summer 2020.\n";
std::cout << "=====================================================================================================================================================\n\n";

res = stmt->executeQuery(
    "SELECT CourseNo FROM Offering WHERE OffTerm = 'Summer' AND OffYear = '2020';"
);

std::cout << std::left << std::setw(15) << "CourseNo" << "\n";
std::cout << std::string(15, '-') << "\n";

while (res->next()) {
    std::cout << std::left
              << std::setw(15) << res->getString("CourseNo")
              << "\n";
}

delete res;
std::cout << "\n";


// Q5
std::cout << "=====================================================================================================================================================\n";
std::cout << "Q5 - List the first and last names of all professors from the Faculty table who live in ZIP code 98114.\n";
std::cout << "=====================================================================================================================================================\n\n";

res = stmt->executeQuery(
    "SELECT FacFirstName, FacLastName FROM Faculty WHERE FacZipCode REGEXP '^98114';"
);

std::cout << std::left
          << std::setw(15) << "FirstName"
          << std::setw(15) << "LastName"
          << "\n";
std::cout << std::string(30, '-') << "\n";

while (res->next()) {
    std::cout << std::left
              << std::setw(15) << res->getString("FacFirstName")
              << std::setw(15) << res->getString("FacLastName")
              << "\n";
}

delete res;
std::cout << "\n";


// Q6
std::cout << "=====================================================================================================================================================\n";
std::cout << "Q6 - Retrieve the second-highest GPA from the Student table.\n";
std::cout << "=====================================================================================================================================================\n\n";

res = stmt->executeQuery(
    "SELECT MAX(StdGPA) AS StdGPA FROM Student WHERE StdGPA < (SELECT MAX(StdGPA) AS StdGPA FROM Student);"
);

std::cout << std::left << std::setw(10) << "GPA" << "\n";
std::cout << std::string(10, '-') << "\n";

while (res->next()) {
    std::cout << std::left
              << std::setw(10) << res->getString("StdGPA")
              << "\n";
}

delete res;
std::cout << "\n";


// Q7
std::cout << "=====================================================================================================================================================\n";
std::cout << "Q7 - Retrieve the first and last names of individuals who appear in both the Student and Faculty tables.\n";
std::cout << "=====================================================================================================================================================\n\n";

res = stmt->executeQuery(
    "SELECT Student.StdFirstName AS FirstName, StdLastName AS LastName FROM Student JOIN Faculty ON Student.StdNo = Faculty.FacNo;"
);

std::cout << std::left
          << std::setw(15) << "FirstName"
          << std::setw(15) << "LastName"
          << "\n";
std::cout << std::string(30, '-') << "\n";

while (res->next()) {
    std::cout << std::left
              << std::setw(15) << res->getString("FirstName")
              << std::setw(15) << res->getString("LastName")
              << "\n";
}

delete res;
std::cout << "\n";


// Q8
std::cout << "=====================================================================================================================================================\n";
std::cout << "Q8 - Retrieve the student number, first and last names, and the number of selected courses from the Student and Enrollment tables.\n";
std::cout << "=====================================================================================================================================================\n\n";

res = stmt->executeQuery(
    "SELECT Student.StdNo, Student.StdFirstname, Student.StdLastName, COUNT(Enrollment.StdNo) AS ClassCount FROM Student LEFT JOIN Enrollment ON Student.StdNo = Enrollment.StdNo GROUP BY Student.StdNo, Student.StdFirstName, Student.StdLastName;"
);

std::cout << std::left
          << std::setw(15) << "StdNo"
          << std::setw(15) << "FirstName"
          << std::setw(15) << "LastName"
          << std::setw(10) << "Courses"
          << "\n";
std::cout << std::string(55, '-') << "\n";

while (res->next()) {
    std::cout << std::left
              << std::setw(15) << res->getString("StdNo")
              << std::setw(15) << res->getString("StdFirstname")
              << std::setw(15) << res->getString("StdLastName")
              << std::setw(10) << res->getString("ClassCount")
              << "\n";
}

delete res;
std::cout << "\n";


// Q9
std::cout << "=====================================================================================================================================================\n";
std::cout << "Q9 - Retrieve the first and last names of professors, along with their salaries, for the top three highest-paid professors from the Faculty table.\n";
std::cout << "=====================================================================================================================================================\n\n";

res = stmt->executeQuery(
    "SELECT FacFirstName, FacLastName, FacSalary FROM Faculty ORDER BY FacSalary DESC LIMIT 3;"
);

std::cout << std::left
          << std::setw(15) << "FirstName"
          << std::setw(15) << "LastName"
          << std::setw(12) << "Salary"
          << "\n";
std::cout << std::string(42, '-') << "\n";

while (res->next()) {
    std::cout << std::left
              << std::setw(15) << res->getString("FacFirstName")
              << std::setw(15) << res->getString("FacLastName")
              << std::setw(12) << res->getString("FacSalary")
              << "\n";
}

delete res;
std::cout << "\n";


// Q10
std::cout << "=====================================================================================================================================================\n";
std::cout << "Q10 - Retrieve all student information from the Student table for students who do not have any enrollment records in the Enrollment table.\n";
std::cout << "=====================================================================================================================================================\n\n";

res = stmt->executeQuery(
    "SELECT Student.StdNo, Student.StdFirstName, Student.StdLastName FROM Student LEFT JOIN Enrollment ON Student.StdNo = Enrollment.StdNo WHERE Enrollment.StdNo IS NULL;"
);

std::cout << std::left
          << std::setw(15) << "FirstName"
          << std::setw(15) << "LastName"
          << "\n";
std::cout << std::string(30, '-') << "\n";

while (res->next()) {
    std::cout << std::left
              << std::setw(15) << res->getString("StdFirstName")
              << std::setw(15) << res->getString("StdLastName")
              << "\n";
}

delete res;
std::cout << "\n";


// INSERT ALICE
std::cout << "=====================================================================================================================================================\n";
std::cout << "Insert a junior CS student named Alice Smith from Topeka, Kansas (ZIP 66610), with student number 888-88-8888 and a GPA of 3.85 into the Student table. Then display the updated table using SELECT * FROM Student.\n";
std::cout << "=====================================================================================================================================================\n\n";

stmt->execute(
    "INSERT INTO Student7 "
    "(StdNo, StdFirstName, StdLastName, StdCity, StdState, StdZip, StdMajor, StdClass, StdGPA) "
    "VALUES "
    "('888-88-8888', 'ALICE', 'SMITH', 'TOPEKA', 'KS', '66610', 'CS', 'JR', 3.85)"
);

res = stmt->executeQuery("SELECT * FROM Student7");

std::cout << std::left
          << std::setw(15) << "StdNo"
          << std::setw(15) << "FirstName"
          << std::setw(15) << "LastName"
          << std::setw(15) << "City"
          << std::setw(10) << "State"
          << std::setw(15) << "Zip"
          << std::setw(10) << "Major"
          << std::setw(10) << "Class"
          << std::setw(8)  << "GPA"
          << "\n";
std::cout << std::string(108, '-') << "\n";

while (res->next()) {
    std::cout << std::left
              << std::setw(15) << res->getString("StdNo")
              << std::setw(15) << res->getString("StdFirstName")
              << std::setw(15) << res->getString("StdLastName")
              << std::setw(15) << res->getString("StdCity")
              << std::setw(10) << res->getString("StdState")
              << std::setw(15) << res->getString("StdZip")
              << std::setw(10) << res->getString("StdMajor")
              << std::setw(10) << res->getString("StdClass")
              << std::setw(8)  << res->getDouble("StdGPA")
              << "\n";
}

delete res;
std::cout << "\n";


// UPDATE BOB
std::cout << "=====================================================================================================================================================\n";
std::cout << "Student Bob Norbert has moved to Overland Park, Kansas. Update the StdCity and StdZip fields in the Student table to reflect this change, and then display the updated table using SELECT * FROM Student.\n";
std::cout << "=====================================================================================================================================================\n\n";

stmt->execute(
"UPDATE Student7 "
"SET StdCity = 'OVERLAND PARK', "
"StdState = 'KS', "
"StdZip = '66210' "
"WHERE StdFirstName = 'BOB' AND StdLastName = 'NORBERT'"
);

res = stmt->executeQuery("SELECT * FROM Student7");

std::cout << std::left
          << std::setw(15) << "StdNo"
          << std::setw(15) << "FirstName"
          << std::setw(15) << "LastName"
          << std::setw(15) << "City"
          << std::setw(10) << "State"
          << std::setw(15) << "Zip"
          << std::setw(10) << "Major"
          << std::setw(10) << "Class"
          << std::setw(8)  << "GPA"
          << "\n";
std::cout << std::string(108, '-') << "\n";

while (res->next()) {
    std::cout << std::left
              << std::setw(15) << res->getString("StdNo")
              << std::setw(15) << res->getString("StdFirstName")
              << std::setw(15) << res->getString("StdLastName")
              << std::setw(15) << res->getString("StdCity")
              << std::setw(10) << res->getString("StdState")
              << std::setw(15) << res->getString("StdZip")
              << std::setw(10) << res->getString("StdMajor")
              << std::setw(10) << res->getString("StdClass")
              << std::setw(8)  << res->getDouble("StdGPA")
              << "\n";
}

delete res;

delete stmt;
delete con;

    }
    catch (sql::SQLException &e) {
        std::cerr << "SQL ERROR: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
