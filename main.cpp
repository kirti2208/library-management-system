#include <iostream>
#include <fstream>
#include <sstream>
using namespace std;

class Book
{
public:
    int id;
    string title;
    string author;
    string status;
};

void addBook()
{
    Book b;

    cout << "\nEnter Book ID: ";
    cin >> b.id;

    cin.ignore();

    cout << "Enter Book Title: ";
    getline(cin, b.title);

    cout << "Enter Author Name: ";
    getline(cin, b.author);

    b.status = "Available";

    ofstream file("books.txt", ios::app);

    file << b.id << "|"
         << b.title << "|"
         << b.author << "|"
         << b.status << endl;

    file.close();

    cout << "\nBook Added Successfully!\n";
}

void displayBooks()
{
    ifstream file("books.txt");

    string line;

    cout << "\n===== BOOK LIST =====\n";

    while (getline(file, line))
    {
        stringstream ss(line);

        string id, title, author, status;

        getline(ss, id, '|');
        getline(ss, title, '|');
        getline(ss, author, '|');
        getline(ss, status);

        cout << "\nBook ID : " << id;
        cout << "\nTitle   : " << title;
        cout << "\nAuthor  : " << author;
        cout << "\nStatus  : " << status;
        cout << "\n----------------------";
    }

    file.close();
}

void searchBook()
{
    string keyword;

    cin.ignore();

    cout << "\nEnter Book Title or Author: ";
    getline(cin, keyword);

    ifstream file("books.txt");

    string line;
    bool found = false;

    while (getline(file, line))
    {
        if (line.find(keyword) != string::npos)
        {
            cout << "\n" << line << endl;
            found = true;
        }
    }

    if (!found)
        cout << "\nBook Not Found!\n";

    file.close();
}

void issueBook()
{
    int bookID;

    cout << "\nEnter Book ID to Issue: ";
    cin >> bookID;

    ifstream file("books.txt");
    ofstream temp("temp.txt");

    string line;
    bool found = false;

    while (getline(file, line))
    {
        stringstream ss(line);

        string id, title, author, status;

        getline(ss, id, '|');
        getline(ss, title, '|');
        getline(ss, author, '|');
        getline(ss, status);

        if (stoi(id) == bookID && status == "Available")
        {
            temp << id << "|"
                 << title << "|"
                 << author << "|Issued" << endl;

            found = true;
        }
        else
        {
            temp << line << endl;
        }
    }

    file.close();
    temp.close();

    remove("books.txt");
    rename("temp.txt", "books.txt");

    if (found)
        cout << "\nBook Issued Successfully!\n";
    else
        cout << "\nBook Not Available!\n";
}

void returnBook()
{
    int bookID;

    cout << "\nEnter Book ID to Return: ";
    cin >> bookID;

    ifstream file("books.txt");
    ofstream temp("temp.txt");

    string line;
    bool found = false;

    while (getline(file, line))
    {
        stringstream ss(line);

        string id, title, author, status;

        getline(ss, id, '|');
        getline(ss, title, '|');
        getline(ss, author, '|');
        getline(ss, status);

        if (stoi(id) == bookID)
        {
            temp << id << "|"
                 << title << "|"
                 << author << "|Available" << endl;

            found = true;
        }
        else
        {
            temp << line << endl;
        }
    }

    file.close();
    temp.close();

    remove("books.txt");
    rename("temp.txt", "books.txt");

    if (found)
        cout << "\nBook Returned Successfully!\n";
    else
        cout << "\nBook Not Found!\n";
}

int main()
{
    int choice;

    do
    {
        cout << "\n\n===== LIBRARY MANAGEMENT SYSTEM =====";
        cout << "\n1. Add Book";
        cout << "\n2. Display Books";
        cout << "\n3. Search Book";
        cout << "\n4. Issue Book";
        cout << "\n5. Return Book";
        cout << "\n6. Exit";

        cout << "\n\nEnter Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            addBook();
            break;

        case 2:
            displayBooks();
            break;

        case 3:
            searchBook();
            break;

        case 4:
            issueBook();
            break;

        case 5:
            returnBook();
            break;

        case 6:
            cout << "\nThank You!\n";
            break;

        default:
            cout << "\nInvalid Choice!";
        }

    } while (choice != 6);

    return 0;
}