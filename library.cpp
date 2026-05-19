#include <iostream>
#include <queue>
using namespace std;

// ---------- Book Structure ----------
struct Book{
    int id;
    string title;
    bool available;
};

// ---------- Array ----------
Book books[100];
int bookCount = 0;

// ---------- Queue ----------
queue<string> waitingQueue;

// ---------- Add Book ----------
void addBook(){
    cout << "\nEnter Book ID: ";
    cin >> books[bookCount].id;
    cin.ignore();

    cout << "Enter Book Title: ";
    getline(cin, books[bookCount].title);

    books[bookCount].available = true;
    bookCount++;
    cout << "\nBook Added Successfully!\n";
}

// ---------- Display Books ----------
void displayBooks(){
    if(bookCount == 0){
        cout << "\nNo Books Found.\n";
        return;
    }
    cout << "\n===== BOOK LIST =====\n";

    for(int i = 0; i < bookCount; i++){
        cout << "\nBook " << i + 1 << endl;
        cout << "ID: " << books[i].id << endl;
        cout << "Title: " << books[i].title << endl;
        cout << "Status: ";

        if(books[i].available)
            cout << "Available\n";
        else
            cout << "Borrowed\n";
    }
}

// ---------- Linear Search ----------
int searchBook(int id){
    for(int i = 0; i < bookCount; i++){
        if(books[i].id == id){
            return i;
        }
    }
    return -1;
}

// ---------- Borrow Book ----------
void borrowBook(){
    int id;
    cout << "\nEnter Book ID: ";
    cin >> id;

    int index = searchBook(id);
    if(index == -1){
        cout << "\nBook Not Found.\n";
        return;
    }
    if(books[index].available){
        books[index].available = false;
        cout << "\nBook Borrowed Successfully.\n";
    }else{
        string name;
        cin.ignore();

        cout << "Book already borrowed.\n";
        cout << "Enter your name for waiting queue: ";
        getline(cin, name);
        waitingQueue.push(name);
        cout << "Added to waiting queue.\n";
    }
}

// ---------- Return Book ----------
void returnBook(){
    int id;
    cout << "\nEnter Book ID: ";
    cin >> id;

    int index = searchBook(id);
    if(index == -1){
        cout << "\nBook Not Found.\n";
        return;
    }
    if(!waitingQueue.empty()){
        string nextStudent = waitingQueue.front();
        waitingQueue.pop();
        cout << "\nBook given to: "
             << nextStudent << endl;
    }else{
        books[index].available = true;
        cout << "\nBook Returned Successfully.\n";
    }
}

// ---------- Main ----------
int main(){
    int choice;
    do{
        cout << "\n===== LIBRARY SYSTEM =====\n";
        cout << "1. Add Book\n";
        cout << "2. Display Books\n";
        cout << "3. Search Book\n";
        cout << "4. Borrow Book\n";
        cout << "5. Return Book\n";
        cout << "6. Exit\n";

        cout << "\nEnter Choice: ";
        cin >> choice;

        switch(choice){
            case 1: addBook(); break;
            case 2: displayBooks(); break;
            case 3:{
                int id;
                cout << "\nEnter Book ID: ";
                cin >> id;
                int result = searchBook(id);
                if(result == -1)
                    cout << "\nBook Not Found.\n";
                else
                    cout << "\nBook Found: "<< books[result].title << endl;
                break;
            }
            case 4: borrowBook(); break;
            case 5: returnBook(); break;
            case 6: cout << "\nGoodbye!\n"; break;
            default: cout << "\nInvalid Choice.\n";
        }
    } while(choice != 6);
    return 0;
}