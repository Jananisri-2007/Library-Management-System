// Complete Library Management System with ISBN Support + Report Generation
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <ctime>

using namespace std;

string getCurrentDate()
{
    time_t now = time(0);
    tm *ltm = localtime(&now);

    char buf[20];
    sprintf(buf, "%02d-%02d-%04d",
            ltm->tm_mday,
            ltm->tm_mon + 1,
            ltm->tm_year + 1900);

    return buf;
}

void writeLog(string msg)
{
    ofstream f("log.txt", ios::app);
    f << getCurrentDate() << " : " << msg << "\n";
}

class Resource
{
public:
    int id;
    string title;
    string author;
    string isbn;
    bool available;
    string borrowDate;
    string returnDate;

    Resource()
    {
        available = true;
    }

    void display() const
    {
        cout << "\nID: " << id
             << "\nTitle: " << title
             << "\nAuthor: " << author
             << "\nISBN: " << isbn
             << "\nStatus: " << (available ? "Available" : "Borrowed")
             << "\nBorrow Date: " << borrowDate
             << "\nReturn Date: " << returnDate
             << "\n";
    }
};

vector<Resource> resources;

void saveResources()
{
    ofstream f("resources.txt");

    for (auto &r : resources)
    {
        f << r.id << "|"
          << r.title << "|"
          << r.author << "|"
          << r.isbn << "|"
          << r.available << "|"
          << r.borrowDate << "|"
          << r.returnDate << "\n";
    }
}

void loadResources()
{
    ifstream f("resources.txt");
    string line;

    while (getline(f, line))
    {
        vector<string> p;
        string temp;

        for (char c : line)
        {
            if (c == '|')
            {
                p.push_back(temp);
                temp.clear();
            }
            else
                temp += c;
        }

        p.push_back(temp);

        if (p.size() < 7)
            continue;

        Resource r;
        r.id = stoi(p[0]);
        r.title = p[1];
        r.author = p[2];
        r.isbn = p[3];
        r.available = stoi(p[4]);
        r.borrowDate = p[5];
        r.returnDate = p[6];

        resources.push_back(r);
    }
}

int calculateDays(string borrow, string ret)
{
    tm a = {}, b = {};

    sscanf(borrow.c_str(), "%d-%d-%d",
           &a.tm_mday, &a.tm_mon, &a.tm_year);

    sscanf(ret.c_str(), "%d-%d-%d",
           &b.tm_mday, &b.tm_mon, &b.tm_year);

    a.tm_mon--;
    b.tm_mon--;
    a.tm_year -= 1900;
    b.tm_year -= 1900;

    return (int)(difftime(mktime(&b), mktime(&a)) / 86400);
}

void addResource()
{
    Resource r;

    cout << "ID: ";
    cin >> r.id;
    cin.ignore();

    cout << "Title: ";
    getline(cin, r.title);

    cout << "Author: ";
    getline(cin, r.author);

    cout << "ISBN: ";
    getline(cin, r.isbn);

    resources.push_back(r);
    cout << "Book Added Successfully\n";
}

void viewResources()
{
    for (auto &r : resources)
    {
        r.display();
        cout << "---------------------------\n";
    }
}

void searchResource()
{
    int id;
    cout << "Enter ID: ";
    cin >> id;

    for (auto &r : resources)
    {
        if (r.id == id)
        {
            r.display();
            return;
        }
    }

    cout << "Book Not Found\n";
}

void searchByISBN()
{
    string isbn;
    cin.ignore();

    cout << "Enter ISBN: ";
    getline(cin, isbn);

    for (auto &r : resources)
    {
        if (r.isbn == isbn)
        {
            r.display();
            return;
        }
    }

    cout << "Book Not Found\n";
}

void borrowResource()
{
    int id;
    cout << "Enter Book ID: ";
    cin >> id;

    for (auto &r : resources)
    {
        if (r.id == id)
        {
            if (!r.available)
            {
                cout << "Already Borrowed\n";
                return;
            }

            r.available = false;
            r.borrowDate = getCurrentDate();
            cout << "Borrowed Successfully\n";
            return;
        }
    }

    cout << "Book Not Found\n";
}

void returnResource()
{
    int id;
    cout << "Enter Book ID: ";
    cin >> id;

    for (auto &r : resources)
    {
        if (r.id == id && !r.available)
        {
            r.available = true;
            r.returnDate = getCurrentDate();

            int days = calculateDays(r.borrowDate, r.returnDate);

            if (days > 14)
            {
                double fine = (days - 14) * 5;
                cout << "Fine: Rs." << fine << endl;
            }

            cout << "Returned Successfully\n";
            return;
        }
    }

    cout << "Book Not Found\n";
}

void deleteResource()
{
    int id;
    cout << "Enter Book ID: ";
    cin >> id;

    for (auto it = resources.begin(); it != resources.end(); ++it)
    {
        if (it->id == id)
        {
            resources.erase(it);
            cout << "Book Deleted\n";
            return;
        }
    }

    cout << "Book Not Found\n";
}

void totalBooks()
{
    cout << "\nTotal Books: " << resources.size() << endl;
}

void generateReport()
{
    ofstream report("report.txt");

    report << "=========================================\n";
    report << "     DIGITAL LIBRARY REPORT\n";
    report << "=========================================\n";
    report << "Generated On: " << getCurrentDate() << "\n\n";
    report << "Total Books: " << resources.size() << "\n\n";

    for (auto &r : resources)
    {
        report << "ID           : " << r.id << "\n";
        report << "Title        : " << r.title << "\n";
        report << "Author       : " << r.author << "\n";
        report << "ISBN         : " << r.isbn << "\n";
        report << "Status       : " << (r.available ? "Available" : "Borrowed") << "\n";
        report << "Borrow Date  : " << r.borrowDate << "\n";
        report << "Return Date  : " << r.returnDate << "\n";
        report << "-----------------------------------------\n";
    }

    report.close();
    cout << "\nReport Generated Successfully (report.txt)\n";
}

bool userLogin()
{
    string email, pass;

    cout << "Email: ";
    cin >> email;

    cout << "Password: ";
    cin >> pass;

    return pass == "1234";
}

bool librarianLogin()
{
    string id, pass;

    cout << "ID: ";
    cin >> id;

    cout << "Password: ";
    cin >> pass;

    return pass == "admin";
}

void userMenu()
{
    int ch;

    do
    {
        cout << "\nUSER MENU";
        cout << "\n1.View Books";
        cout << "\n2.Search By ID";
        cout << "\n3.Search By ISBN";
        cout << "\n4.Borrow Book";
        cout << "\n5.Return Book";
        cout << "\n6.Back";
        cout << "\nChoice: ";
        cin >> ch;

        switch (ch)
        {
        case 1: viewResources(); break;
        case 2: searchResource(); break;
        case 3: searchByISBN(); break;
        case 4: borrowResource(); break;
        case 5: returnResource(); break;
        }
    } while (ch != 6);
}

void librarianMenu()
{
    int ch;

    do
    {
        cout << "\nLIBRARIAN MENU";
        cout << "\n1.View Books";
        cout << "\n2.Add Book";
        cout << "\n3.Delete Book";
        cout << "\n4.Total Books";
        cout << "\n5.Generate Report";
        cout << "\n6.Back";
        cout << "\nChoice: ";
        cin >> ch;

        switch (ch)
        {
        case 1: viewResources(); break;
        case 2: addResource(); break;
        case 3: deleteResource(); break;
        case 4: totalBooks(); break;
        case 5: generateReport(); break;
        }
    } while (ch != 6);
}

int main()
{
    loadResources();

    int choice;

    do
    {
        cout << "\n===== DIGITAL LIBRARY MANAGEMENT SYSTEM =====";
        cout << "\n1.User Login";
        cout << "\n2.Librarian Login";
        cout << "\n3.Exit";
        cout << "\nChoice: ";
        cin >> choice;

        if (choice == 1)
        {
            if (userLogin())
                userMenu();
            else
                cout << "Invalid Login\n";
        }
        else if (choice == 2)
        {
            if (librarianLogin())
                librarianMenu();
            else
                cout << "Invalid Login\n";
        }

    } while (choice != 3);

    saveResources();
    return 0;
}
