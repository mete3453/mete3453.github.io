
#include <iostream>
#include <cassert>
#include <stdexcept>
using namespace std;

template <class Type>
struct nodeType {
    Type info;
    nodeType<Type>* link;
};

template <class Type>
class linkedListType {
public:
    linkedListType();
    linkedListType(const linkedListType<Type>& otherList);
    ~linkedListType();

    void initializeList();
    bool isEmptyList() const;
    int length() const;
    void print() const;
    void destroyList();
    Type front() const;
    Type back() const;
    bool search(const Type& searchItem) const;
    void deleteNode(const Type& deleteItem);

    void insertFirst(const Type& newItem);
    void insertLast(const Type& newItem);
    void insertAt(int index, const Type& newItem);
    void removeAt(int index);
    int removeAll(const Type& item);
    const linkedListType<Type>& operator=(
        const linkedListType<Type>& otherList);
    void reverse();

protected:
    void copyList(const linkedListType<Type>& otherList);

    int count;
    nodeType<Type>* first;
    nodeType<Type>* last;
};

// Constructor
template <class Type>
linkedListType<Type>::linkedListType() {
    first = nullptr;
    last = nullptr;
    count = 0;
}

// Copy constructor
template <class Type>
linkedListType<Type>::linkedListType(
    const linkedListType<Type>& otherList) {
    first = nullptr;
    last = nullptr;
    count = 0;
    copyList(otherList);
}

// Destructor
template <class Type>
linkedListType<Type>::~linkedListType() {
    destroyList();
}

template <class Type>
void linkedListType<Type>::initializeList() {
    destroyList();
}

template <class Type>
bool linkedListType<Type>::isEmptyList() const {
    return first == nullptr;
}

template <class Type>
int linkedListType<Type>::length() const {
    return count;
}

template <class Type>
void linkedListType<Type>::print() const {
    for (nodeType<Type>* cur = first;
         cur != nullptr; cur = cur->link) {
        cout << cur->info << " ";
    }
}

template <class Type>
void linkedListType<Type>::destroyList() {
    while (first != nullptr) {
        nodeType<Type>* temp = first;
        first = first->link;
        delete temp;
    }

    last = nullptr;
    count = 0;
}

template <class Type>
Type linkedListType<Type>::front() const {
    assert(first != nullptr);
    return first->info;
}

template <class Type>
Type linkedListType<Type>::back() const {
    assert(last != nullptr);
    return last->info;
}

template <class Type>
bool linkedListType<Type>::search(
    const Type& searchItem) const {
    for (nodeType<Type>* cur = first;
         cur != nullptr; cur = cur->link) {
        if (cur->info == searchItem)
            return true;
    }
    return false;
}

template <class Type>
void linkedListType<Type>::deleteNode(
    const Type& deleteItem) {
    if (first == nullptr) {
        cerr << "Cannot delete from an empty list." << endl;
        return;
    }

    if (first->info == deleteItem) {
        nodeType<Type>* current = first;
        first = first->link;

        if (first == nullptr)
            last = nullptr;

        delete current;
        count--;
        return;
    }

    nodeType<Type>* trailCurrent = first;
    nodeType<Type>* current = first->link;

    while (current != nullptr &&
           !(current->info == deleteItem)) {
        trailCurrent = current;
        current = current->link;
    }

    if (current == nullptr) {
        cerr << "The item to be deleted is not in the list."
             << endl;
        return;
    }

    trailCurrent->link = current->link;

    if (current == last)
        last = trailCurrent;

    delete current;
    count--;
}

// ==========================================================
// TASK 1a: insertFirst
// ==========================================================
template <class Type>
void linkedListType<Type>::insertFirst(
    const Type& newItem) {

    nodeType<Type>* newNode = new nodeType<Type>;
    newNode->info = newItem;
    newNode->link = first;

    first = newNode;

    if (last == nullptr)
        last = newNode;

    count++;
}

// ==========================================================
// TASK 1b: insertLast - O(1)
// ==========================================================
template <class Type>
void linkedListType<Type>::insertLast(
    const Type& newItem) {

    nodeType<Type>* newNode = new nodeType<Type>;
    newNode->info = newItem;
    newNode->link = nullptr;

    if (first == nullptr) {
        first = newNode;
        last = newNode;
    } else {
        last->link = newNode;
        last = newNode;
    }

    count++;
}

// ==========================================================
// TASK 2: insertAt
// ==========================================================
template <class Type>
void linkedListType<Type>::insertAt(
    int index, const Type& newItem) {

    if (index < 0 || index > count) {
        cerr << "Invalid index for insertAt." << endl;
        return;
    }

    if (index == 0) {
        insertFirst(newItem);
        return;
    }

    if (index == count) {
        insertLast(newItem);
        return;
    }

    nodeType<Type>* current = first;

    for (int i = 0; i < index - 1; i++)
        current = current->link;

    nodeType<Type>* newNode = new nodeType<Type>;
    newNode->info = newItem;
    newNode->link = current->link;

    current->link = newNode;
    count++;
}

// ==========================================================
// TASK 3: removeAt
// ==========================================================
template <class Type>
void linkedListType<Type>::removeAt(int index) {

    if (index < 0 || index >= count) {
        cerr << "Invalid index for removeAt." << endl;
        return;
    }

    nodeType<Type>* current = first;

    if (index == 0) {
        first = first->link;
        delete current;
        count--;

        if (count == 0)
            last = nullptr;

        return;
    }

    nodeType<Type>* previous = first;

    for (int i = 0; i < index - 1; i++)
        previous = previous->link;

    current = previous->link;
    previous->link = current->link;

    if (current == last)
        last = previous;

    delete current;
    count--;
}

// ==========================================================
// TASK 4: removeAll - O(n)
// ==========================================================
template <class Type>
int linkedListType<Type>::removeAll(
    const Type& item) {

    int removed = 0;

    // Remove matching nodes at the beginning.
    while (first != nullptr && first->info == item) {
        nodeType<Type>* temp = first;
        first = first->link;

        delete temp;
        count--;
        removed++;
    }

    // If the list became empty.
    if (first == nullptr) {
        last = nullptr;
        return removed;
    }

    // Remove matching nodes after the first node.
    nodeType<Type>* previous = first;

    while (previous->link != nullptr) {
        nodeType<Type>* current = previous->link;

        if (current->info == item) {
            previous->link = current->link;

            if (current == last)
                last = previous;

            delete current;
            count--;
            removed++;
        } else {
            previous = current;
        }
    }

    return removed;
}

// ==========================================================
// TASK 5a: copyList - deep copy
// ==========================================================
template <class Type>
void linkedListType<Type>::copyList(
    const linkedListType<Type>& otherList) {

    // The destination list is expected to be empty.
    nodeType<Type>* current = otherList.first;

    while (current != nullptr) {
        insertLast(current->info);
        current = current->link;
    }
}

// ==========================================================
// TASK 5b: assignment operator - deep copy
// ==========================================================
template <class Type>
const linkedListType<Type>&
linkedListType<Type>::operator=(
    const linkedListType<Type>& otherList) {

    if (this != &otherList) {
        destroyList();
        copyList(otherList);
    }

    return *this;
}

// ==========================================================
// TASK 6: reverse - in place, O(n), O(1) extra space
// ==========================================================
template <class Type>
void linkedListType<Type>::reverse() {

    nodeType<Type>* previous = nullptr;
    nodeType<Type>* current = first;
    nodeType<Type>* next = nullptr;

    // The old first node becomes the new last node.
    last = first;

    while (current != nullptr) {
        next = current->link;
        current->link = previous;

        previous = current;
        current = next;
    }

    first = previous;
}

// ==========================================================
// MAIN
// ==========================================================
#ifndef AUTOGRADING

template <class Type>
void show(const char* label,
          const linkedListType<Type>& list) {
    cout << label << "{ ";
    list.print();
    cout << "} (size " << list.length() << ")" << endl;
}

int main() {

    cout << "=== Task 1 ===" << endl;
    linkedListType<int> a;

    a.insertLast(20);
    a.insertLast(30);
    a.insertFirst(10);

    show("List: ", a);
    cout << "Front: " << a.front() << endl;
    cout << "Back: " << a.back() << endl;

    cout << "\n=== Task 2 ===" << endl;
    a.insertAt(1, 99);
    a.insertAt(0, 5);
    a.insertAt(a.length(), 77);
    show("After insertAt: ", a);

    cout << "\n=== Task 3 ===" << endl;
    a.removeAt(1);
    show("After removeAt: ", a);

    cout << "\n=== Task 4 ===" << endl;
    linkedListType<int> b;
    for (int x : {7, 5, 7, 7, 3, 7})
        b.insertLast(x);

    int removed = b.removeAll(7);
    show("After removeAll: ", b);
    cout << "Removed: " << removed << endl;

    cout << "\n=== Task 5 ===" << endl;
    linkedListType<int> original;
    for (int x : {1, 2, 3})
        original.insertLast(x);

    linkedListType<int> copy1(original);
    linkedListType<int> copy2;
    copy2.insertLast(100);
    copy2 = original;

    copy1.insertLast(4);
    copy2.insertFirst(0);
    original = original;

    show("Original: ", original);
    show("Copy 1: ", copy1);
    show("Copy 2: ", copy2);

    cout << "\n=== Task 6 ===" << endl;
    original.reverse();
    show("Reversed: ", original);
    cout << "Front: " << original.front() << endl;
    cout << "Back: " << original.back() << endl;

    cout << "\n=== DONE ===" << endl;

    return 0;
}

#endif
