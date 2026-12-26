
#include <iostream>
#include <string>
#include <limits>
using namespace std;

// ======================================================
// LIBRARY MANAGEMENT SYSTEM
// Concepts: Arrays, Structures, Singly Linked List,
// Stack, Queue, Linear Search, Binary Search,
// Bubble Sort, Selection Sort and Insertion Sort.
// ======================================================

// -------------------- BOOK ARRAY ---------------------

const int MAX_BOOKS = 100;

struct Book
{
    int id;
    string title;
    string author;
    bool issued;
};

// Array to store book records
Book books[MAX_BOOKS];
int bookCount = 0;

// -------------------- MEMBER LINKED LIST -------------

// Each member node stores member information
struct MemberNode
{
    int id;
    string name;
    MemberNode* next;
};

// Head points to the first member node
MemberNode* memberHead = NULL;

// -------------------- STACK (ARRAY IMPLEMENTATION) ---

const int MAX_STACK = 100;

int issueStack[MAX_STACK];
int top = -1;

// Check whether stack is empty
int isStackEmpty()
{
    if (top == -1)
        return 1;
    else
        return 0;
}

// Check whether stack is full
int isStackFull()
{
    if (top == MAX_STACK - 1)
        return 1;
    else
        return 0;
}

// Push a book ID onto the stack
void push(int bookID)
{
    if (!isStackFull())
    {
        top = top + 1;
        issueStack[top] = bookID;
    }
    else
    {
        cout << "Issue history stack is full.\n";
    }
}

// Pop the most recent book ID from the stack
int pop()
{
    int data;

    if (!isStackEmpty())
    {
        data = issueStack[top];
        top = top - 1;
        return data;
    }
    else
    {
        cout << "Issue history stack is empty.\n";
        return -1;
    }
}

// Display stack elements from top to bottom
void displayStack()
{
    if (isStackEmpty())
    {
        cout << "No issue history available.\n";
        return;
    }

    cout << "\nIssue History (latest first):\n";

    for (int i = top; i >= 0; i--)
    {
        cout << "Book ID: " << issueStack[i] << endl;
    }
}

// -------------------- QUEUE (LINKED LIST) ------------

struct QueueNode
{
    int memberID;
    QueueNode* next;
};

// Front points to the first waiting member.
// Rear points to the last waiting member.
QueueNode* front = NULL;
QueueNode* rear = NULL;

// Check whether the queue is empty
bool isQueueEmpty()
{
    return front == NULL;
}

// Add a member ID at the rear of the queue
void enqueue(int memberID)
{
    QueueNode* newNode = new QueueNode();

    newNode->memberID = memberID;
    newNode->next = NULL;

    // If queue is empty, both front and rear point to new node
    if (isQueueEmpty())
    {
        front = rear = newNode;
    }
    else
    {
        // Connect the new node after the current rear
        rear->next = newNode;
        rear = newNode;
    }

    cout << "Member added to waiting queue.\n";
}

// Remove a member ID from the front of the queue
void dequeue()
{
    if (isQueueEmpty())
    {
        cout << "Waiting queue is empty.\n";
        return;
    }

    QueueNode* temp = front;

    cout << "Removed member ID: " << temp->memberID << endl;

    front = temp->next;

    // If the last node was removed, rear must also become NULL
    if (front == NULL)
    {
        rear = NULL;
    }

    delete temp;
}

// Display all waiting member IDs
void printQueue()
{
    if (isQueueEmpty())
    {
        cout << "Waiting queue is empty.\n";
        return;
    }

    QueueNode* temp = front;

    cout << "\nWaiting Members (FIFO order): ";

    while (temp != NULL)
    {
        cout << temp->memberID << " ";
        temp = temp->next;
    }

    cout << endl;
}

// -------------------- INPUT FUNCTIONS ----------------

// Read an integer safely
int readInteger(string message)
{
    int value;

    cout << message;

    while (!(cin >> value))
    {
        cout << "Invalid input. Enter a number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    return value;
}

// -------------------- BOOK FUNCTIONS -----------------

// Find a book using Linear Search
int linearSearchBook(int key)
{
    // Check every book one by one
    for (int i = 0; i < bookCount; i++)
    {
        if (books[i].id == key)
        {
            return i;
        }
    }

    return -1;
}

// Add a new book to the array
void addBook()
{
    if (bookCount == MAX_BOOKS)
    {
        cout << "Book storage is full.\n";
        return;
    }

    int id = readInteger("Enter Book ID: ");

    // Do not allow duplicate book IDs
    if (linearSearchBook(id) != -1)
    {
        cout << "A book with this ID already exists.\n";
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    books[bookCount].id = id;

    cout << "Enter Book Title: ";
    getline(cin, books[bookCount].title);

    cout << "Enter Author Name: ";
    getline(cin, books[bookCount].author);

    books[bookCount].issued = false;

    bookCount++;

    cout << "Book added successfully.\n";
}

// Display all books
void displayBooks()
{
    if (bookCount == 0)
    {
        cout << "No books are available in the library.\n";
        return;
    }

    cout << "\n================ BOOK RECORDS ================\n";

    for (int i = 0; i < bookCount; i++)
    {
        cout << "\nBook ID: " << books[i].id;
        cout << "\nTitle: " << books[i].title;
        cout << "\nAuthor: " << books[i].author;

        if (books[i].issued == true)
            cout << "\nStatus: Issued\n";
        else
            cout << "\nStatus: Available\n";
    }
}

// Search for a book using Linear Search
void searchBookLinear()
{
    if (bookCount == 0)
    {
        cout << "No books are available to search.\n";
        return;
    }

    int key = readInteger("Enter Book ID to search: ");

    int index = linearSearchBook(key);

    if (index != -1)
    {
        cout << "\nBook Found!\n";
        cout << "Book ID: " << books[index].id << endl;
        cout << "Title: " << books[index].title << endl;
        cout << "Author: " << books[index].author << endl;

        if (books[index].issued)
            cout << "Status: Issued\n";
        else
            cout << "Status: Available\n";
    }
    else
    {
        cout << "Book not found.\n";
    }
}

// -------------------- SORTING ALGORITHMS --------------

// Bubble Sort: compare adjacent book IDs and swap records
void bubbleSort(Book arr[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (arr[j].id > arr[j + 1].id)
            {
                Book temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Selection Sort: find the smallest ID and place it
// at the correct position in each pass
void selectionSort(Book arr[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        int minIndex = i;

        for (int j = i + 1; j < n; j++)
        {
            if (arr[j].id < arr[minIndex].id)
            {
                minIndex = j;
            }
        }

        Book temp = arr[i];
        arr[i] = arr[minIndex];
        arr[minIndex] = temp;
    }
}

// Insertion Sort: place each book in its correct
// position in the already sorted left part
void insertionSort(Book arr[], int n)
{
    for (int i = 1; i < n; i++)
    {
        Book key = arr[i];
        int j = i - 1;

        while (j >= 0 && key.id < arr[j].id)
        {
            arr[j + 1] = arr[j];
            j = j - 1;
        }

        arr[j + 1] = key;
    }
}

// Display a book array
void displaySortedBooks(Book arr[], int n)
{
    if (n == 0)
    {
        cout << "No books available.\n";
        return;
    }

    cout << "\nBooks sorted by ID (ascending):\n";

    for (int i = 0; i < n; i++)
    {
        cout << "ID: " << arr[i].id
             << " | Title: " << arr[i].title
             << " | Author: " << arr[i].author << endl;
    }
}

// Make a copy of the original book array.
// Sorting the copy keeps the original array unchanged.
void copyBooks(Book destination[], Book source[], int n)
{
    for (int i = 0; i < n; i++)
    {
        destination[i] = source[i];
    }
}

// Menu to choose a sorting algorithm
void sortBooks()
{
    if (bookCount == 0)
    {
        cout << "No books available to sort.\n";
        return;
    }

    Book sortedBooks[MAX_BOOKS];

    copyBooks(sortedBooks, books, bookCount);

    cout << "\n---------- SORT BOOKS ----------\n";
    cout << "1. Bubble Sort\n";
    cout << "2. Selection Sort\n";
    cout << "3. Insertion Sort\n";

    int choice = readInteger("Enter your choice: ");

    if (choice == 1)
    {
        bubbleSort(sortedBooks, bookCount);
        cout << "\nBubble Sort completed.\n";
    }
    else if (choice == 2)
    {
        selectionSort(sortedBooks, bookCount);
        cout << "\nSelection Sort completed.\n";
    }
    else if (choice == 3)
    {
        insertionSort(sortedBooks, bookCount);
        cout << "\nInsertion Sort completed.\n";
    }
    else
    {
        cout << "Invalid sorting choice.\n";
        return;
    }

    displaySortedBooks(sortedBooks, bookCount);
}

// Binary Search works only on a sorted array.
// Here, we sort a copy of the books by ID first.
void binarySearchBook()
{
    if (bookCount == 0)
    {
        cout << "No books are available to search.\n";
        return;
    }

    Book sortedBooks[MAX_BOOKS];

    copyBooks(sortedBooks, books, bookCount);
    insertionSort(sortedBooks, bookCount);

    int key = readInteger("Enter Book ID to search: ");

    int low = 0;
    int high = bookCount - 1;
    int foundIndex = -1;

    // Repeatedly divide the search range into halves
    while (low <= high)
    {
        int mid = (low + high) / 2;

        if (sortedBooks[mid].id == key)
        {
            foundIndex = mid;
            break;
        }
        else if (key > sortedBooks[mid].id)
        {
            // Search in the right half
            low = mid + 1;
        }
        else
        {
            // Search in the left half
            high = mid - 1;
        }
    }

    if (foundIndex != -1)
    {
        cout << "\nBook Found!\n";
        cout << "Book ID: " << sortedBooks[foundIndex].id << endl;
        cout << "Title: " << sortedBooks[foundIndex].title << endl;
        cout << "Author: " << sortedBooks[foundIndex].author << endl;

        if (sortedBooks[foundIndex].issued)
            cout << "Status: Issued\n";
        else
            cout << "Status: Available\n";
    }
    else
    {
        cout << "Book not found.\n";
    }
}

// Issue a book and push its ID onto the issue-history stack
void issueBook()
{
    if (bookCount == 0)
    {
        cout << "No books are available in the library.\n";
        return;
    }

    int id = readInteger("Enter Book ID to issue: ");

    int index = linearSearchBook(id);

    if (index == -1)
    {
        cout << "Book not found.\n";
    }
    else if (books[index].issued == true)
    {
        cout << "This book has already been issued.\n";
    }
    else
    {
        books[index].issued = true;

        // Save the issued book ID in the stack
        push(id);

        cout << "Book issued successfully.\n";
    }
}

// Return a book
void returnBook()
{
    if (bookCount == 0)
    {
        cout << "No books are available in the library.\n";
        return;
    }

    int id = readInteger("Enter Book ID to return: ");

    int index = linearSearchBook(id);

    if (index == -1)
    {
        cout << "Book not found.\n";
    }
    else if (books[index].issued == false)
    {
        cout << "This book is already available.\n";
    }
    else
    {
        books[index].issued = false;
        cout << "Book returned successfully.\n";
    }
}

// -------------------- MEMBER LINKED LIST --------------

// Search for a member in the linked list
MemberNode* searchMember(int key)
{
    MemberNode* nodePtr = memberHead;

    while (nodePtr != NULL)
    {
        if (nodePtr->id == key)
        {
            return nodePtr;
        }

        nodePtr = nodePtr->next;
    }

    return NULL;
}

// Add a member at the end of the linked list
void addMember()
{
    int id = readInteger("Enter Member ID: ");

    if (searchMember(id) != NULL)
    {
        cout << "A member with this ID already exists.\n";
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    MemberNode* newNode = new MemberNode;

    newNode->id = id;

    cout << "Enter Member Name: ";
    getline(cin, newNode->name);

    newNode->next = NULL;

    // If the list is empty, new node becomes the head
    if (memberHead == NULL)
    {
        memberHead = newNode;
    }
    else
    {
        // Traverse to the last node
        MemberNode* nodePtr = memberHead;

        while (nodePtr->next != NULL)
        {
            nodePtr = nodePtr->next;
        }

        // Link the last node with the new node
        nodePtr->next = newNode;
    }

    cout << "Member added successfully.\n";
}

// Display all members by traversing the linked list
void displayMembers()
{
    if (memberHead == NULL)
    {
        cout << "No members are registered.\n";
        return;
    }

    MemberNode* nodePtr = memberHead;

    cout << "\n---------- LIBRARY MEMBERS ----------\n";

    while (nodePtr != NULL)
    {
        cout << "Member ID: " << nodePtr->id << endl;
        cout << "Name: " << nodePtr->name << endl;
        cout << "--------------------------\n";

        nodePtr = nodePtr->next;
    }
}

// Delete a member from the linked list using member ID
void deleteMember()
{
    if (memberHead == NULL)
    {
        cout << "Member list is empty.\n";
        return;
    }

    int key = readInteger("Enter Member ID to delete: ");

    MemberNode* nodePtr = memberHead;
    MemberNode* previousNode = NULL;

    // If the first node contains the required ID
    if (memberHead->id == key)
    {
        memberHead = memberHead->next;
        delete nodePtr;

        cout << "Member deleted successfully.\n";
        return;
    }

    // Search for the required node
    while (nodePtr != NULL && nodePtr->id != key)
    {
        previousNode = nodePtr;
        nodePtr = nodePtr->next;
    }

    if (nodePtr == NULL)
    {
        cout << "Member not found.\n";
        return;
    }

    // Connect previous node with the next node
    previousNode->next = nodePtr->next;

    delete nodePtr;

    cout << "Member deleted successfully.\n";
}

// -------------------- MENUS ---------------------------

void memberMenu()
{
    int choice;

    do
    {
        cout << "\n========== MEMBER MANAGEMENT ==========\n";
        cout << "1. Add Member\n";
        cout << "2. Display Members\n";
        cout << "3. Delete Member\n";
        cout << "0. Back to Main Menu\n";

        choice = readInteger("Enter your choice: ");

        switch (choice)
        {
            case 1:
                addMember();
                break;

            case 2:
                displayMembers();
                break;

            case 3:
                deleteMember();
                break;

            case 0:
                cout << "Returning to main menu.\n";
                break;

            default:
                cout << "Invalid choice.\n";
        }

    } while (choice != 0);
}

void queueMenu()
{
    int choice;

    do
    {
        cout << "\n========== WAITING QUEUE ==========\n";
        cout << "1. Add Member to Waiting Queue (Enqueue)\n";
        cout << "2. Serve Next Member (Dequeue)\n";
        cout << "3. Display Waiting Queue\n";
        cout << "0. Back to Main Menu\n";

        choice = readInteger("Enter your choice: ");

        switch (choice)
        {
            case 1:
            {
                int id = readInteger("Enter Member ID: ");

                if (searchMember(id) == NULL)
                {
                    cout << "This member is not registered.\n";
                }
                else
                {
                    enqueue(id);
                }

                break;
            }

            case 2:
                dequeue();
                break;

            case 3:
                printQueue();
                break;

            case 0:
                cout << "Returning to main menu.\n";
                break;

            default:
                cout << "Invalid choice.\n";
        }

    } while (choice != 0);
}

void stackMenu()
{
    int choice;

    do
    {
        cout << "\n========== ISSUE HISTORY STACK ==========\n";
        cout << "1. Display Issue History\n";
        cout << "2. Remove Latest History Entry (Pop)\n";
        cout << "0. Back to Main Menu\n";

        choice = readInteger("Enter your choice: ");

        switch (choice)
        {
            case 1:
                displayStack();
                break;

            case 2:
            {
                int value = pop();

                if (value != -1)
                {
                    cout << "Removed latest history entry for Book ID: "
                         << value << endl;
                }

                break;
            }

            case 0:
                cout << "Returning to main menu.\n";
                break;

            default:
                cout << "Invalid choice.\n";
        }

    } while (choice != 0);
}

// -------------------- MAIN FUNCTION ------------------

int main()
{
    int choice;

    do
    {
        cout << "\n\n";
        cout << "============================================\n";
        cout << "          LIBRARY MANAGEMENT SYSTEM         \n";
        cout << "============================================\n";

        cout << "1. Add Book\n";
        cout << "2. Display All Books\n";
        cout << "3. Search Book (Linear Search)\n";
        cout << "4. Search Book (Binary Search)\n";
        cout << "5. Sort Books\n";
        cout << "6. Issue Book\n";
        cout << "7. Return Book\n";
        cout << "8. Member Management (Linked List)\n";
        cout << "9. Waiting Queue\n";
        cout << "10. Issue History Stack\n";
        cout << "0. Exit\n";

        choice = readInteger("Enter your choice: ");

        switch (choice)
        {
            case 1:
                addBook();
                break;

            case 2:
                displayBooks();
                break;

            case 3:
                searchBookLinear();
                break;

            case 4:
                binarySearchBook();
                break;

            case 5:
                sortBooks();
                break;

            case 6:
                issueBook();
                break;

            case 7:
                returnBook();
                break;

            case 8:
                memberMenu();
                break;

            case 9:
                queueMenu();
                break;

            case 10:
                stackMenu();
                break;

            case 0:
                cout << "\nThank you for using Library Management System.\n";
                break;

            default:
                cout << "Invalid choice. Please try again.\n";
        }

    } while (choice != 0);

    // Release all remaining member nodes before program ends
    while (memberHead != NULL)
    {
        MemberNode* temp = memberHead;
        memberHead = memberHead->next;
        delete temp;
    }

    // Release all remaining queue nodes before program ends
    while (front != NULL)
    {
        QueueNode* temp = front;
        front = front->next;
        delete temp;
    }

    rear = NULL;

    return 0;
}
