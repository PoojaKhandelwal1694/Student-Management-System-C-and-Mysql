#include <iostream>
#include <mysql.h>
#include<iomanip>
using namespace std;
#define HOST "localhost"
#define USER "root"
#define PASS ""
#define DB "Pooja"

MYSQL *connection;

void connectDB()
{
    connection = mysql_init(NULL);
    if(!mysql_real_connect(connection,HOST,USER,PASS,DB,0,NULL,0))
        {
        cout << "Connection Failed" << mysql_error(connection) << endl;
    }
    else{
            cout <<"Connected Successfully\n";
    }

}
void addStudent(){
    cout <<"\n\nAdd student module\n\n";
    string name, course;
    int age;
    cout<<"Enter Name: ";
    cin.ignore();
    getline(cin,name);
    cout<<"Enter Age: ";
    cin>>age;
    cout<<"Enter Course Name: ";
    cin>>course;
    char query[400];
    sprintf(query,"INSERT INTO student(name , age , course) VALUES('%s','%d','%s')",name.c_str(), age, course.c_str());
    if(mysql_query(connection,query))
        {
        cout<<"Insert Failed: "<<mysql_error(connection)<<endl;
    }else{
        cout<<"Student Add Successfully ";
    }
}
void viewStudent(){

    system("cls");
    cout<<"\n\nView Student Details \n\n";
     if(mysql_query(connection,"SELECT * FROM student")){
        cout<<"Query Failed! "<<endl;
     }
     MYSQL_RES *res = mysql_store_result(connection);
     MYSQL_ROW row;
     cout<<"\nID\t "<<setw(20)<<"NAME\t"<<setw(4)<<" AGE\t "<<setw(20)<<"COURSE\n";
     cout<<"----------------------------------------------------------------\n";
     while((row = mysql_fetch_row(res))){
     cout<< row[0] <<"\t"
     <<setw(20)<< row[1] <<"\t"
     <<setw(4)<< row[2] <<"\t"
     <<setw(20)<<row[3] << endl;
     }
     cout<<endl<<endl;
     mysql_free_result(res);
}
void deleteStudent(){
    system("cls");
    cout<<"\n\n Student Delete  Record \n\n";
    int id;
    cout << "Enter ID -- ";
    cin>>id;
    char query[400];
    sprintf(query,"DELETE FROM STUDENT WHERE ID = %d",id);
    if(mysql_query(connection,query)){
        cout<<"Deletion Failed"<<mysql_error(connection)<<endl;
    }
    else{
        cout<<"\n\n Student Record Deleted Successfully\n\n";
    }
}
int main()
{
    connectDB();
    int choice;
    while(true){
        cout <<"\n\n####Student Management System###\n\n";
        cout <<"----------------------------------------\n";
        cout <<"1. Add Student\n";
        cout <<"2. View Student\n";
        cout <<"3. Delete Student\n";
        cout <<"4. Exit\n";
        cout<<"Enter Your Choice --";
        cin >> choice;
        cout<<"choice: "<<choice <<endl;
        switch (choice){
        case 1:
            addStudent();
            break;
        case 2:
            viewStudent();
            break;
        case 3:
            deleteStudent();
            break;
        case 4:
            cout<<"\n\nThank You\n";
            return 0;
        default:
            cout<<"Invaild Choice\n";

        }

    }
}
