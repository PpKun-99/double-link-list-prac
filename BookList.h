#ifndef BOOKLIST_H
#define BOOKLIST_H
#include "Book.h"
#include <iomanip>
#include <fstream>
#include <typeinfo>
#include <chrono>
class BookList
{

private:
	Book *head;
	Book *tail;
	int list_size = 0;

public:
	BookList()
	{
		this->head = nullptr; // set head and tail to NULL.
		this->tail = nullptr;
		this->list_size = 0;
	}

	BookList(BookList *newList) // copy constructor
	{
		this->head = nullptr;
		this->tail = nullptr;
		this->list_size = 0;
		if (newList->getHead() == nullptr)
		{
			this->head = this->tail = nullptr; // pointer head and tail to NULL
			this->list_size = 0;
		}
		else
		{
			Book *temp = newList->getHead();
			while (temp)
			{
				push_back(temp->getTitle(), temp->getAuthor());
				temp = temp->getNext();
			}
		}
	}
	~BookList()
	{ // Desconstrutor
		if (!empty())
		{
			while (head != nullptr)
			{
				Book *temp = head;
				head = head->getNext();
				delete temp;
			}

			tail = nullptr;
		}
	}

	void setSize(int size);
	int getSize();
	Book *getHead();
	void setHead(Book *newHead);
	Book *getTail();
	void setTail(Book *newTail);
	bool empty();
	void push_back(string pushTitle, string pushAuthor);
	void pop_front();
	void search(int searchedId);
	// Book *findmiddle(Book *start, Book *end);
	Book *searchBook(int searchId);
	void display1row(Book *temp);
	void displayDatabase();
	void modifyRow(Book *temp, int newId, string newtitle, string newauthor);
	void modifyId(Book *temp, int newID);
	void modifyTitle(Book *temp, string newtitle);
	void modifyAuthor(Book *temp, string newAuthor);
	void saveToFile(string file);
	void readFromFile(string file);
	template <typename T>
	void sortAsc();
	template <typename T>
	void sortDes();
	void copylist(BookList *newList);
	void swapBook(Book &oldBook, Book &newBook);
};

void BookList::swapBook(Book &oldStud, Book &newstud)
{
	// swap address of the 2 nodes
	Book temp = newstud;
	newstud = oldStud;
	oldStud = temp;
	// identify the previous node and the next node of each swapped node
	Book *tempoldStud = &oldStud;
	Book *tempnewStud = &newstud;
	Book *preold = tempoldStud->getPrevious();
	Book *prenew = tempnewStud->getPrevious();
	Book *nextold = tempoldStud->getNext();
	Book *nextnew = tempnewStud->getNext();
	// set next and previous node to a node.
	tempoldStud->setPrevious(prenew);
	tempoldStud->setNext(nextnew);
	// set another node.
	tempnewStud->setPrevious(preold);
	tempnewStud->setNext(nextold);
}
void BookList::copylist(BookList *newList)
{
	if (empty())
	{
		this->head = nullptr;
		this->tail = nullptr;
		this->list_size = 0;
	}
	else
	{
		Book *temp = this->head;
		while (temp)
		{
			pop_front();
			temp = temp->getNext();
		}
	}
	if (newList->getHead() == nullptr)
	{
		this->head = this->tail = nullptr; // pointer head and tail to NULL
		this->list_size = 0;
		cout << "Copy from file successed!"<< endl;
	}
	else
	{
		Book *temp = newList->getHead();
		while (temp)
		{
			push_back(temp->getTitle(), temp->getAuthor());
			temp = temp->getNext();
		}
		cout << "Copy from file successed!"<< endl;
	}
	
}
template <typename T>
void BookList::sortDes()
{
	auto now = chrono::steady_clock::now();
	bool is_string;
	if (typeid(T) == typeid(string))
	{
		is_string = true;
	}
	else
		is_string = false;
	if(head == nullptr) {
		cout <<"No data in the list!\n";
		return;
	}
	if (head->getNext() != nullptr)
	{
		Book *i = head->getNext();
		if (is_string)
		{

			while (i != nullptr)
			{
				Book *key = i;
				Book *j = i->getPrevious();

				while (j != nullptr)
				{

					if (j->getTitle() < key->getTitle())
					{
						swapBook(*(j->getNext()), *j);
						key = j;
						j = j->getPrevious();
					}
					else
						break;
				}
				j = key;
				i = i->getNext();
			}
			auto end = chrono::steady_clock::now();
			chrono::duration<double> elapsed_seconds = end - now;
			displayDatabase();
			cout << "----------------------------\n";
			cout << "The sorting time is " << elapsed_seconds.count() * 1000 << "ms\n";
			cout << "----------------------------\n";
			
		}
		else
		{
			while (i != nullptr)
			{
				Book *key = i;
				Book *j = i->getPrevious();

				while (j != nullptr)
				{

					if (j->getId() < key->getId())
					{
						swapBook(*(j->getNext()), *j);
						key = j;
						j = j->getPrevious();
					}
					else
						break;
				}
				j = key;
				i = i->getNext();
			}
			auto end = chrono::steady_clock::now();
			chrono::duration<double> elapsed_seconds = end - now;
			displayDatabase();
			cout << "----------------------------\n";
			cout << "The sorting time is " << elapsed_seconds.count() * 1000 << "ms\n";
			cout << "----------------------------\n";
		}
	}
	
}
template <typename T>
void BookList::sortAsc()
{
	auto now = chrono::steady_clock::now();
	bool is_string;
	if (typeid(T) == typeid(string))
	{
		is_string = true;
	}
	else
		is_string = false;
	if(head == nullptr) {
		cout <<"No data in the list!\n";
		return;
	}
	if (head->getNext() != nullptr)
	{
		Book *i = head->getNext();
		if (is_string)
		{

			while (i != nullptr)
			{
				Book *key = i;
				Book *j = i->getPrevious();

				while (j != nullptr)
				{

					if (j->getTitle() > key->getTitle())
					{
						swapBook(*(j->getNext()), *j);
						key = j;
						j = j->getPrevious();
					}
					else
						break;
				}
				j = key;
				i = i->getNext();
			}
			auto end = chrono::steady_clock::now();
			chrono::duration<double> elapsed_seconds = end - now;
			displayDatabase();
			cout << "----------------------------\n";
			cout << "The sorting time is " << elapsed_seconds.count() * 1000 << "ms\n";
			cout << "----------------------------\n";
		}
		else
		{
			while (i != nullptr)
			{
				Book *key = i;
				Book *j = i->getPrevious();

				while (j != nullptr)
				{

					if (j->getId() > key->getId())
					{
						swapBook(*(j->getNext()), *j);
						key = j;
						j = j->getPrevious();
					}
					else
						break;
				}
				j = key;
				i = i->getNext();
			}
			auto end = chrono::steady_clock::now();
			chrono::duration<double> elapsed_seconds = end - now;
			displayDatabase();
			cout << "----------------------------\n";
			cout << "The sorting time is " << elapsed_seconds.count() * 1000 << "ms\n";
			cout << "----------------------------\n";
		}
	}
	
}

void BookList::readFromFile(string filename)
{
	fstream myfile;
	myfile.open(filename);
	if (!myfile.is_open())
	{
		cout << "Error! fail to open " 
			 << filename << "!\n";
		return;
	}

	bool fileIsEmpty;
	myfile.seekg(0, ios::end);
	if (myfile.tellg() == 0)
	{
		fileIsEmpty = true;
	}
	else
		fileIsEmpty = false;

	if (fileIsEmpty)
	{
		cout << "The file is empty. No data to display.\n";
		return;
	}

	char ch;	// to store character
	int count = 0; // count this "," symble 
	string title, author;
	myfile.seekg(ios::beg);
	while (!myfile.eof())
	{
		myfile.get(ch);
		// if it ecounterd "," we increase count by 1
		if (ch == '\"' && myfile.peek() == ',')	
		count++;
		if (myfile.peek() == myfile.eof())
			break;
		if (ch == ',' && myfile.peek() == '\"') {}
		/*if it find endline, it add this 
		 book to the list in the program. */ 
		else if (ch == '\n')
		{
			count = 0;
			push_back(title, author);
			title = "";
			author = "";
		}
		else if (count == 1 && ch != '\"')	
		title += ch;
		else if (count == 2 
				&& ch != '\"' && ch != '\n')
			author += ch;
	}
}

void BookList::saveToFile(string file)
{
	fstream myfile;
	myfile.open(file, ios::out | ios::in);
	if (!myfile.is_open())
	{
		cout << "Fail to open " << file << "!\n";
		return;
	}
	Book *temp = head;
	if (temp == nullptr) cout << "The list is empty. No data to save\n";
	else
	{
		myfile.seekg(ios::beg);
		int count = 0;
		char ch;
		while (!myfile.eof())
		{
			myfile.get(ch);
			if (ch == '\n') count++;
		}
		myfile.close();
		myfile.open(file, ios::out | ios::in);
		myfile.seekp(0, ios::end);
		while (temp)
		{
			int writeId;
			string writeTitle, writeAuthor;
			if(count == 0 ) writeId = temp->getId();
			else writeId = temp->getId() + count - 1;
			writeTitle = temp->getTitle();
			writeAuthor = temp->getAuthor();

			myfile << "\"" << writeId << "\",\"" << writeTitle 
			<< "\",\"" << writeAuthor << "\"," << endl;
			temp = temp->getNext();
		}
		cout << "Data have been saved!" << endl;
	}
	myfile.close();
}
// Book *BookList::findmiddle(Book *start, Book *end)
// {
// 	// if the list is empty
// 	if (start == NULL)
// 		return NULL;

// 	// defining two pointers: slow and fast
// 	Book *slow = start;
// 	Book *fast = start->getNext();

// 	while (fast != end)
// 	{
// 		fast = fast->getNext();
// 		if (fast != end)
// 		{
// 			slow = slow->getNext();
// 			fast = fast->getNext();
// 		}
// 	}

// slow points to the mid of the linked list
// 	return slow;
// }
Book *BookList::searchBook(int searchId)
{

	Book *temp = head; // create new obj

	if (!empty())
	{
		while (temp != nullptr)
		{ // if the temp that pointed to an ID is the same as the searchID
			if (temp->getId() == searchId)
			{
				return temp;
			}
			else
			{
				if (temp->getNext() == nullptr)
				{ // if there no id
					// cout << "Id is not foundjjj\n";
					return nullptr;
				}
				temp = temp->getNext(); // point to the next book
			}
		}
	}
	cout << "Id is not found!\n";
	return NULL;
	// when target not present
}
void BookList::modifyId(Book *temp, int newID)
{

	if (temp == NULL)
		cout << "Id is not found." << endl;
	else
	{
		Book *newtemp = searchBook(newID);
		if(!newtemp){
			temp->setId(newID);
			cout << "Data has been changed!\n";
		}
		else cout << "ID is already exist!\n";
	}
}
void BookList::modifyTitle(Book *temp, string newtitle)
{

	if (temp == NULL)
		cout << "Id is not found." << endl;
	else
	{
		temp->setTitle(newtitle);
		cout << "Data has been changed!\n";
	}
}
void BookList::modifyAuthor(Book *temp, string newAuthor)
{

	if (temp == NULL)
		cout << "Id is not found." << endl;
	else
	{
		
		temp->setTitle(newAuthor);
		cout << "Data has been changed!\n";
	}
}
void BookList::modifyRow(Book *temp, int newId, string newtitle, string newauthor)
{

	if (temp == NULL)
	{
		cout << "Id is not found." << endl;
	}
	else
	{
		Book *newtemp = searchBook(newId);
		if(!newtemp){
			temp->setId(newId);
		temp->setTitle(newtitle);
		temp->setAuthor(newauthor);
		cout << "Data has been changed!\n";
		}
		else cout << "ID is already exist!\n";
		
	}
}

bool BookList::empty() // checking the list if it empty or not
{
	bool empty;
	if (head == nullptr) // If head is NULL, the list is empty
	{
		empty = true;
	}
	else
		empty = false;
	return empty;
}

void BookList ::setSize(int size)
{ // set the size of the linked list.
	this->list_size = size;
}

int BookList::getSize()
{ // return the size of the linked list.
	return list_size;
}
// to get the pointer points to the head of the list
Book *BookList::getHead() { return head; }

// to get the pointer points to the tail of the list
Book *BookList::getTail() { return tail; }
// set new head and tail

void BookList::setTail(Book *newTail) { this->tail = newTail; }

void BookList::setHead(Book *newHead) { this->head = newHead; }

void BookList::push_back(
	string pushTitle,
	string pushAuthor) // push the element to the back of the list
{
	if (empty())
	{

		Book *temp = new Book(
			pushTitle, pushAuthor); // create a new object whoes data is equal to
									// the pushData with a pointer temp points it
		temp->setId(1);
		temp->setNext(nullptr); // set the next and previous obj of temp to NULL,
								// since it is the only element in the list
		temp->setPrevious(nullptr);

		// assign head and tail to point to the created obj
		head = temp;
		tail = temp;
		list_size++;
		// cout << temp->getTitle() << " has been added to the list!\n";
	}
	else // not an empty list
	{
		Book *ptr = head; // new pointer that points to head
		Book *pushNode = new Book(
			pushTitle, pushAuthor); // new pointer that points to the pushed node
		while (ptr->getNext() !=
			   nullptr) // move the pointer from head to the end of list
		{
			ptr = ptr->getNext();
		}
		ptr->setNext(pushNode); // set the pushed node to be the next node
		pushNode->setNext(nullptr);
		pushNode->setPrevious(ptr); // set the used-to-be last node as a previous
									// node of the pushed node
		pushNode->setId(ptr->getId() + 1);
		tail = pushNode; // set the pushed node as a tail
		list_size++;
		// cout << pushNode->getTitle() << " has been added to the list!\n";
	}
}

void BookList::pop_front()
{
	if (empty())
	{ // underflow if it's an empty node
		cout << "Underflow! No data to delete.\n";
	}

	else
	{
		Book *temp = head;
		// create new obj

		if (head->getNext() != nullptr) // check if the next head is null or not
		{
			string firstbook = head->getTitle();
			head = head->getNext();		// move the head pointer to the next
			head->setPrevious(nullptr); // the previous node of the head is set to NULL
			list_size--;
			delete temp;
			Book *temp1 = head; // create a temp for the new head
			while (temp1)
			{
				temp1->setId(temp1->getId() - 1); // ID = Previous ID -1
				temp1 = temp1->getNext();		  // move the temp to the next
			}
			// cout << "The first book(" << firstbook << ") of the list is deleted.\n";
		}
		else // if the next head is null, print underflow
		{
			// cout << "This is the last book of the list, and it will be deleted.\n";
			delete temp;
			setHead(nullptr);
			setTail(nullptr);

			list_size--;
		}
	}
}
void BookList::display1row(Book *temp)
{
	cout << "This is the " << temp->getId() << "th row.\n";
	cout << endl;
	cout << "+----------+--------------------------------------------------------------+----------------------------------"
			"---+"
		 << endl;
	cout << "| Id       | "
		 << "Title                                                        | Author                              |" << endl;

	cout << "+----------+--------------------------------------------------------------+----------------------------------"
			"---+"
		 << endl;
	cout << "| "<< setw(8) << left << temp->getId() << " | "<< setw(60) << left
		 << temp->getTitle() << " | " << setw(36) << left
		 << temp->getAuthor() << "|" << endl;
	cout << "+----------+--------------------------------------------------------------+----------------------------------"
			"---+"
		 << endl;
}

void BookList::search(int searchId)
{
	Book *temp = head; // create new obj
	if (empty())
	{ // if the list is empty
		cout << "not found\n";
	}
	else
	{
		while (temp != nullptr)
		{ // if the temp that pointed to an ID is the same as the searchID
			if (temp->getId() == searchId)
			{
				display1row(temp); // display ID, title, and author
				break;
			}
			else
			{
				if (temp->getNext() == nullptr)
				{ // if there no id
					cout << "not found\n";
				}
				temp = temp->getNext(); // point to the next book
			}
		}
	}
}
void BookList::displayDatabase()
{
	Book *temp = head; // create new obj
	if (empty())
	{
		cout << "No data\n";
	}
	else
	{
		while (temp)
		{
			if (temp == head)
			{
				cout << "+----------+--------------------------------------------------------------+----------------------------------"
						"---+"
					 << endl;
				cout << "| Id       | "
					 << "Title                                                        | Author                              |" << endl;
				"   |\n";
				cout << "+----------+--------------------------------------------------------------+----------------------------------" // 12345
						"---+"
					 << endl;
				cout << "| "<< setw(8) << left << temp->getId() << " | "<< setw(60) << left
					 << temp->getTitle() << " | " << setw(36) << left
					 << temp->getAuthor() << "|" << endl;
				cout << "+----------+--------------------------------------------------------------+----------------------------------"
						"---+"
					 << endl;
				temp = temp->getNext();
			}
			else
			{
				cout << "| "<< setw(8) << left << temp->getId() << " | " << setw(60) << left
					 << temp->getTitle() << " | " << setw(36) << left
					 << temp->getAuthor() << "|" << endl;
				cout << "+----------+--------------------------------------------------------------+----------------------------------"
						"---+"
					 << endl;

				temp = temp->getNext();
			}
		}
	}
}

#endif
