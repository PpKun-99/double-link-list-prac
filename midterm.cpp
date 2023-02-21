#include <iostream>
#include "BookList.h"
using namespace std;

int main() {

BookList a;
    int choice;
        while (1)
        {
            cout << "==========================MEUN==========================" << endl;
            cout << "1.Library Database" << endl;
            cout << "2.Add Book" << endl;
            cout << "3.Delete Book" << endl;
            cout << "4.Search Book" << endl;
            cout << "5.Save Data" << endl;
            cout << "0.Exit The Program" << endl;
            cout << "========================================================" << endl;
            cout << "Enter you choice: ";
            if (!(cin >> choice))
            {
                cout << "Wrong input" << endl;
                system("pause \"Press any key to continue...\"");
                system("cls");
                cin.clear();
                cin.ignore(100, '\n');
            }
            else if (choice == 1)
            {
                cin.ignore(100, '\n');
                a.displayDatabase();
              system("pause \"Press any key to continue...\"");
                system("cls");
            }
            else if (choice == 2)
            {   
                cin.ignore(100, '\n');
                string title, author;
                cout <<"Please enter the book's information: \n";
                cout <<"Book's title: ";
                getline(cin, title, '\n');

                cout <<"Book's author: ";
                getline(cin, author, '\n');
                a.push_back(title, author);
              system("pause \"Press any key to continue...\"");
                system("cls");


            }
            else if (choice == 3)
            {
                cin.ignore(100, '\n');
                
                a.pop_front();
              system("pause \"Press any key to continue...\"");
                system("cls");
                
            }
            else if (choice == 4)
            {
                cin.ignore(100, '\n');
                int id;
                cout <<"Please enter the book you want to search based on its ID.\n";
                cout<< "Book's ID: ";
                cin>>id;
                a.search(id);
              system("pause \"Press any key to continue...\"");
                system("cls");
                
            }
            else if (choice == 5)
            {
                cin.ignore(100, '\n');
                cout << "Sorting" << endl;
              system("pause \"Press any key to continue...\"");
                system("cls");

            }

            else if (choice == 0)
            {
                cin.ignore(100, '\n');
                cout <<"Thanks for using our program!\n" << endl;
                
                break;
            }
            else
            {
                cout << "Wrong input" << endl;
                system("pause \"Press any key to continue...\"");
                system("cls");
                cin.clear();
                cin.ignore(1000, '\n');
            }
        }

    return 0;
  }
