#ifndef BOOK_H
#define BOOK_H
#include <iostream>
using namespace std;
class Book{
    private: 
        int id ;   // id of the book
        string title;  // title of the book
        string author;  // author of the book
        Book * next;  // pointer points to the next book
        Book * previous;  // pointer points to the previous book
    public:  
Book() : id(0), next(nullptr), previous(nullptr), title(NULL), author(NULL) {}  // constructor if no book was added
Book( string newTitle, string newAuthor){  // constructor for adding a book wiht title and author
  
  this->title = newTitle;
  this->author = newAuthor;
  this->id++;
  this->next = nullptr;
  this->previous = nullptr;
  
}
// getter and setter function
    
    int getId(){
        return id;
    }
    void setId(int newId){
        this->id = newId;
    }

    string getTitle(){
        return title;
    }
    void setTitle(string newTitle){
        this->title = newTitle;
    }

    string getAuthor(){
        return author;
    }
    void setAuthor(string newAuthor){
        this->author = newAuthor;
    }

    Book *getNext(){
        return next;
    }
    void setNext(Book* newNext){
        this->next = newNext;
    }

    Book *getPrevious(){
        return previous;
    }
    void setPrevious(Book * newPrevious){
        this->previous = newPrevious;
    }
};



#endif