
#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node* prev;

    Node(int value) {
        data = value;
        next = NULL;
        prev = NULL;
    }
};

// Find last node recursively
Node* getTail(Node* head) {
    if (head == NULL || head->next == NULL)
        return head;

    return getTail(head->next);
}

// Forward traversal
void printForward(Node* head) {
    if (head == NULL) {
        cout << endl;
        return;
    }

    cout << head->data << " ";
    printForward(head->next);
}

// Reverse traversal
void printReverse(Node* tail) {
    if (tail == NULL) {
        cout << endl;
        return;
    }

    cout << tail->data << " ";
    printReverse(tail->prev);
}

// Insert at beginning
Node* insertBeginning(Node* head, int value) {
    Node* newNode = new Node(value);

    newNode->next = head;

    if (head != NULL)
        head->prev = newNode;

    return newNode;
}

// Insert at end
Node* insertEnd(Node* head, int value) {
    if (head == NULL)
        return new Node(value);

    head->next = insertEnd(head->next, value);

    if (head->next != NULL)
        head->next->prev = head;

    return head;
}

// Insert at position
Node* insertPosition(Node* head, int value, int pos) {
    if (pos < 1)
        return head;

    if (pos == 1)
        return insertBeginning(head, value);

    if (head == NULL)
        return NULL;

    head->next = insertPosition(head->next, value, pos - 1);

    if (head->next != NULL)
        head->next->prev = head;

    return head;
}

// Delete by value
Node* deleteValue(Node* head, int value) {
    if (head == NULL)
        return NULL;

    if (head->data == value) {
        Node* temp = head->next;

        if (temp != NULL)
            temp->prev = NULL;

        delete head;
        return temp;
    }

    head->next = deleteValue(head->next, value);

    if (head->next != NULL)
        head->next->prev = head;

    return head;
}

// Delete by position
Node* deletePosition(Node* head, int pos) {
    if (head == NULL || pos < 1)
        return head;

    if (pos == 1) {
        Node* temp = head->next;

        if (temp != NULL)
            temp->prev = NULL;

        delete head;
        return temp;
    }

    head->next = deletePosition(head->next, pos - 1);

    if (head->next != NULL)
        head->next->prev = head;

    return head;
}

// Search
int search(Node* head, int value, int pos = 1) {
    if (head == NULL)
        return -1;

    if (head->data == value)
        return pos;

    return search(head->next, value, pos + 1);
}

// Recursive palindrome helper
bool checkPalindrome(Node* front, Node* rear) {
    if (front == NULL || rear == NULL)
        return true;

    if (front == rear || front->next == rear)
        return true;

    if (front->data != rear->data)
        return false;

    return checkPalindrome(front->next, rear->prev);
}

int main() {
    Node* head = NULL;

    head = insertBeginning(head, 10);
    head = insertEnd(head, 20);
    head = insertEnd(head, 10);

    head = insertPosition(head, 20, 2);

    cout << "Forward: ";
    printForward(head);

    cout << "Reverse: ";
    printReverse(getTail(head));

    cout << "Position of 20: "
        << search(head, 20) << endl;

    cout << "Palindrome: ";

    if (checkPalindrome(head, getTail(head)))
        cout << "Yes" << endl;
    else
        cout << "No" << endl;

    head = deleteValue(head, 20);

    cout << "After deleting 20: ";
    printForward(head);

    head = deletePosition(head, 2);

    cout << "After deleting position 2: ";
    printForward(head);

    return 0;
}
