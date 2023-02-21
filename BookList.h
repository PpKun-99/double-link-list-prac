#ifndef BOOKLIST_H
#define BOOKLIST_H
#include "Book.h"
#include <iomanip>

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

	BookList(BookList *newNode) // copy constructor
	{
		this->head = nullptr;
		this->tail = nullptr;
		this->list_size = 0;
		if (newNode->getHead() == nullptr)
		{
			this->head = this->tail = nullptr; // pointer head and tail to NULL
			this->list_size = 0;
		}
		else
		{
			Book *temp = newNode->getHead();
			this->head = temp;
			this->list_size = newNode->getSize();

			while (temp)
			{
				if (temp->getNext() != nullptr)
				{
					Book *tempNext = temp->getNext();

					temp = temp->getNext();
				}
				else
				{
					temp = temp->getNext();
				}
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
	Book *findmiddle(Book *start, Book *end);
	Book *searchBook(int searchId);
	void display1row(Book *temp);
	void displayDatabase();
	void modify(int serachid, string newtitle, string newauthor);
	void saveToFile();
	void readFromFile();
	void sortAsc();
	void sortDes();
};

void BookList::saveToFile(){
	
}
Book *BookList::findmiddle(Book *start, Book *end)
{
	// if the list is empty
	if (start == NULL)
		return NULL;

	// defining two pointers: slow and fast
	Book *slow = start;
	Book *fast = start->getNext();

	while (fast != end)
	{
		fast = fast->getNext();
		if (fast != end)
		{
			slow = slow->getNext();
			fast = fast->getNext();
		}
	}

	// slow points to the mid of the linked list
	return slow;
}
Book *BookList::searchBook(int searchId)
{
	Book *start = head;
	Book *end = NULL;
	do
	{
		Book *mid = findmiddle(start, end);

		if (mid == NULL)
			return NULL;

		if (mid->getId() == searchId)
			return mid;

		else if (mid->getId() < searchId)
			start = mid->getNext();

		else
			end = mid;

	} while (end == NULL || end != start);

	return NULL;
	// when target not present
}
void BookList::modify(int serachid, string newtitle, string newauthor)
{
	if(empty())
	{
		cout << "No data in the list!\n";
	}
	else
	{
		Book * temp = searchBook(serachid);
		if(temp == NULL){
			cout << "Id is not found."<<endl;
		}
		else{
			temp->setTitle(newtitle);
			temp->setAuthor(newauthor);
		}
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
		cout << temp->getTitle() << " has been added to the list!\n";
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
		cout << pushNode->getTitle() << " has been added to the list!\n";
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
			cout << "The first book(" << firstbook << ") of the list is deleted.\n";
		}
		else // if the next head is null, print underflow
		{
			cout << "This is the last book of the list, and it will be deleted.\n";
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
	cout << "| " << temp->getId() << setw(10) << right << " | " << setw(60) << left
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
				cout << "| " << temp->getId() << setw(10) << right << " | " << setw(60) << left
					 << temp->getTitle() << " | " << setw(36) << left
					 << temp->getAuthor() << "|" << endl;
				cout << "+----------+--------------------------------------------------------------+----------------------------------"
						"---+"
					 << endl;
				temp = temp->getNext();
			}
			else
			{
				cout << "| " << temp->getId() << setw(10) << right << " | " << setw(60) << left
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
