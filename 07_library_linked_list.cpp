// Q7: Library management using linked list

#include <iostream>
#include <string>
using namespace std;

struct BookNode {
    int id;
    string title;
    string author;
    bool issued;
    BookNode* next;

    BookNode(int i, const string& t, const string& a)
        : id(i), title(t), author(a), issued(false), next(nullptr) {}
};

class Library {
private:
    BookNode* head;

public:
    Library() : head(nullptr) {}

    void addBook(int id, const string& title, const string& author) {
        BookNode* newBook = new BookNode(id, title, author);
        newBook->next = head;
        head = newBook;
        cout << "Book added: \"" << title << "\"" << endl;
    }

    void issueBook(int id) {
        BookNode* curr = head;
        while (curr) {
            if (curr->id == id) {
                if (curr->issued)
                    cout << "Book \"" << curr->title << "\" is already issued." << endl;
                else {
                    curr->issued = true;
                    cout << "Book \"" << curr->title << "\" issued successfully." << endl;
                }
                return;
            }
            curr = curr->next;
        }
        cout << "Book with ID " << id << " not found." << endl;
    }

    void returnBook(int id) {
        BookNode* curr = head;
        while (curr) {
            if (curr->id == id) {
                if (!curr->issued)
                    cout << "Book \"" << curr->title << "\" was not issued." << endl;
                else {
                    curr->issued = false;
                    cout << "Book \"" << curr->title << "\" returned successfully." << endl;
                }
                return;
            }
            curr = curr->next;
        }
        cout << "Book with ID " << id << " not found." << endl;
    }

    void searchBook(const string& title) const {
        BookNode* curr = head;
        while (curr) {
            if (curr->title == title) {
                cout << "Found: ID=" << curr->id
                     << "  Author: " << curr->author
                     << "  Status: " << (curr->issued ? "Issued" : "Available") << endl;
                return;
            }
            curr = curr->next;
        }
        cout << "Book \"" << title << "\" not found." << endl;
    }

    void displayAll() const {
        if (!head) { cout << "Library is empty." << endl; return; }
        cout << "\n--- Library Catalogue ---" << endl;
        BookNode* curr = head;
        while (curr) {
            cout << "ID: " << curr->id
                 << "  Title: " << curr->title
                 << "  Author: " << curr->author
                 << "  [" << (curr->issued ? "Issued" : "Available") << "]" << endl;
            curr = curr->next;
        }
        cout << "-------------------------" << endl;
    }

    ~Library() {
        BookNode* curr = head;
        while (curr) {
            BookNode* temp = curr;
            curr = curr->next;
            delete temp;
        }
    }
};

int main() {
    Library lib;

    lib.addBook(1, "The_Pragmatic_Programmer", "Hunt_Thomas");
    lib.addBook(2, "Clean_Code",               "Robert_Martin");
    lib.addBook(3, "Design_Patterns",           "Gang_of_Four");

    lib.displayAll();

    lib.issueBook(2);
    lib.issueBook(2);  // already issued
    lib.displayAll();

    lib.returnBook(2);
    lib.searchBook("Clean_Code");

    return 0;
}
