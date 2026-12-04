#include <iostream>
using std::cin;
using std::cout;

int queue[10];
int front = 0;
int rear = 0;
int count = 0;

/**
 * @brief Adds a value to the circular queue when it is not full.
 * @param x The integer value to add.
 * @returns void. On success, the value is written at the rear position and
 * the rear index and count advance. When all 10 slots are occupied, the
 * function prints "Overflow" and leaves the queue unchanged.
 * @details The queue has a fixed capacity of 10. Enque does not return a
 * status value; callers can observe a successful insertion through the queue
 * contents and count.
 */
void Enque(int x) {
    if (count == 10) {
        cout << "\nOverflow";
    } else {
        queue[rear] = x;
        rear = (rear + 1) % 10;
        count++;
    }
}

void Deque() {
    if (count == 0) {
        cout << "\nUnderflow";
    }

    else {
        cout << "\n" << queue[front] << " deleted";
        front = (front + 1) % 10;
        count--;
    }
}

void show() {
    for (int i = 0; i < count; i++) {
        cout << queue[(i + front) % 10] << "\t";
    }
}

#ifndef CIRCULAR_QUEUE_USING_ARRAY_TEST
int main() {
    int ch, x;
    do {
        cout << "\n1. Enque";
        cout << "\n2. Deque";
        cout << "\n3. Print";
        cout << "\nEnter Your Choice : ";
        cin >> ch;
        if (ch == 1) {
            cout << "\nInsert : ";
            cin >> x;
            Enque(x);
        } else if (ch == 2) {
            Deque();
        } else if (ch == 3) {
            show();
        }
    } while (ch != 0);

    return 0;
}
#endif
