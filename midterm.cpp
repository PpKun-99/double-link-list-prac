#include <iostream>
#include "BookList.h"
using namespace std;

int main()
{

	BookList a;
	int choice;
	while (1)
	{
		cout << "==========================MEUN==========================" << endl;
		cout << "1.Library Database" << endl;
		cout << "2.Add Book" << endl;
		cout << "3.Delete Book" << endl;
		cout << "4.Search Book" << endl;
		cout << "5.Modify Content" << endl;
		cout << "6.Sort Ascending Order" << endl;
		cout << "7.Sort Descending Order" << endl;
		cout << "8.Save Data" << endl;
		cout << "9.Copy list from a file" << endl;
		cout << "10.Read from file" << endl;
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
			cout << "Please enter the book's information: \n";
			cout << "Book's title: ";
			getline(cin, title, '\n');

			cout << "Book's author: ";
			getline(cin, author, '\n');
			a.push_back(title, author);
			cout << "---\n";
			cout << "==|=>  \"" << title << "\" is added to the list." << endl;
			cout << "---\n";
			system("pause \"Press any key to continue...\"");
			system("cls");
		}
		else if (choice == 3)
		{
			cin.ignore(100, '\n');

			a.pop_front();
			cout << "---\n";
			cout << "==|=>  The first book "
				 << "is removed to the list." << endl;
			cout << "---\n";
			system("pause \"Press any key to continue...\"");
			system("cls");
		}
		else if (choice == 4)
		{
			cin.ignore(100, '\n');
			int id;
			cout << "Please enter the book you want to search based on its ID.\n";
			cout << "Book's ID: ";
			cin >> id;
			a.search(id);
			system("pause \"Press any key to continue...\"");
			system("cls");
		}
		else if (choice == 5)
		{
			cin.ignore(100, '\n');
			while (true)
			{

				cout << "Modify Content: " << endl;
				int choice;
				cout << "[1] Change Book's id \n";
				cout << "[2] Change Book's title \n";
				cout << "[3] Change Book's Author \n";
				cout << "[4] Modify the entier row \n";
				cout << "[0] Exit Modification function\n";
				cout << "Your choice: ";
				cin >> choice;
				if (choice == 1)
				{
					cin.ignore(100, '\n');
					int searchid;
					cout << "Enter book's ID: ";
					cin >> searchid;
					Book *c = a.searchBook(searchid);
					if (c != nullptr)
					{
						int newid;
						cout << "Enter new book's ID: ";
						cin >> newid;
						cin.clear();
						cin.ignore(100, '\n');
						a.modifyId(c, newid);
						a.display1row(c);
					}

					system("pause \"Press any key to continue...\"");
				}
				else if (choice == 2)
				{
					cin.ignore(100, '\n');
					int searchid;
					cout << "Enter book's ID: ";
					cin >> searchid;
					cin.clear();
					cin.ignore(100, '\n');
					Book *c = a.searchBook(searchid);
					if (c != nullptr)
					{
						cout << "Enter book's title: ";
						string newtitle;
						getline(cin, newtitle, '\n');
						a.modifyTitle(c, newtitle);
						a.display1row(c);
					}

					system("pause \"Press any key to continue...\"");
				}
				else if (choice == 3)
				{
					cin.ignore(100, '\n');
					int searchid;
					cout << "Enter book's ID: ";
					cin >> searchid;
					cin.clear();
					cin.ignore(100, '\n');
					Book *c = a.searchBook(searchid);
					if (c != nullptr)
					{
						cout << "Enter book's author: ";
						string newauthor;
						getline(cin, newauthor, '\n');
						a.modifyTitle(c, newauthor);
						a.display1row(c);
					}

					system("pause \"Press any key to continue...\"");
				}
				else if (choice == 4)
				{
					cin.ignore(100, '\n');
					// ask for old id
					int searchid;
					cout << "Enter book's ID: ";
					cin >> searchid;
					cin.clear();
					cin.ignore(100, '\n');
					Book *c = a.searchBook(searchid);
					if (c != nullptr)
					{
						cout << "Enter book's new ID: ";
						int newId;
						cin >> newId;
						cin.clear();
						cin.ignore(100, '\n');
						// ask for new title
						
						cout << "Enter book's title: ";
						string newtitle;
						getline(cin, newtitle, '\n');
						// ask for new author
						cout << "Enter book's author: ";
						string newauthor;
						getline(cin, newauthor, '\n');
						// modification
						a.modifyRow(c, newId, newtitle, newauthor);
						a.display1row(c);
					}
					// ask for new id

					system("pause \"Press any key to continue...\"");
				}
				else if (choice == 0)
				{
					system("pause \"Press any key to continue...\"");
					cin.clear();
					cin.ignore(100, '\n');
					break;
				}
				else
				{
					cout << "Wrong input" << endl;
					system("pause \"Press any key to continue...\"");
					cin.clear();
					cin.ignore(1000, '\n');
				}
			}
			
			system("cls");
		}
		else if (choice == 6)
		{
			cin.ignore(100, '\n');
			while (true)
			{

				cout << "Sorting Ascending Order: " << endl;
				int sortchoice;
				cout << "[1] SortName \n";
				cout << "[2] SortId \n";
				cout << "[0] Exit sort function\n";
				cout << "Your choice: ";
				cin >> sortchoice;
				if (sortchoice == 1)
				{
					cin.ignore(100, '\n');
					a.sortAsc<string>();
					// a.displayDatabase();
					system("pause \"Press any key to continue...\"");
				}
				else if (sortchoice == 2)
				{
					cin.ignore(100, '\n');
					a.sortAsc<int>();
					// a.displayDatabase();
					system("pause \"Press any key to continue...\"");
				}
				else if (sortchoice == 0)
				{
					break;
				}
				else
				{
					cout << "Wrong input" << endl;
					system("pause \"Press any key to continue...\"");
					cin.clear();
					cin.ignore(1000, '\n');
				}
			}

			system("pause \"Press any key to continue...\"");
			system("cls");
		}
		else if (choice == 7)
		{
			cin.ignore(100, '\n');
			while (true)
			{

				cout << "Sorting Descending Order: " << endl;
				int sortchoice;
				cout << "[1] SortName \n";
				cout << "[2] SortId \n";
				cout << "[0] Exit sort function\n";
				cout << "Your choice: ";
				cin >> sortchoice;
				if (sortchoice == 1)
				{
					cin.ignore(100, '\n');
					a.sortDes<string>();
					// a.displayDatabase();
					system("pause \"Press any key to continue...\"");
				}
				else if (sortchoice == 2)
				{
					cin.ignore(100, '\n');
					a.sortDes<int>();
					// a.displayDatabase();
					system("pause \"Press any key to continue...\"");
				}
				else if (sortchoice == 0)
				{
					break;
				}
				else
				{
					cout << "Wrong input" << endl;
					system("pause \"Press any key to continue...\"");
					cin.clear();
					cin.ignore(1000, '\n');
				}
			}

			system("pause \"Press any key to continue...\"");
			system("cls");
		}
		else if (choice == 8)
		{
			cin.ignore(100, '\n');
			string file;
			cout << "Location/name of the file: ";
			getline(cin, file, '\n');
			a.saveToFile(file);
			system("pause \"Press any key to continue...\"");
			system("cls");
		}
		else if (choice == 9)
		{
			cin.ignore(100, '\n');
			string file;
			cout << "Location/name of the file: ";
			getline(cin, file, '\n');
			BookList b;
			b.readFromFile(file);
			a.copylist(&b);
			system("pause \"Press any key to continue...\"");
			system("cls");
		}
		else if (choice == 10)
		{
			cin.ignore(100, '\n');
			string file;
			cout << "Location/Name file: ";
			getline(cin, file, '\n');
			BookList b;
			b.readFromFile(file);
			b.displayDatabase();

			system("pause \"Press any key to continue...\"");
			system("cls");
		}

		else if (choice == 0)
		{
			cin.ignore(100, '\n');
			cout << "Thanks for using our program!\n"
				 << endl;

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
