#include <iostream>
#include <string>
#include <ctime>
using namespace std;

// ---------------- Personalized parameters ----------------
const int RR = 77;
const int T_DIGIT = RR / 10;                 // 7
const int U_DIGIT = RR % 10;                 // 7
const int N = 8 + (RR % 5);              // 10 records
const int VIP_ID = RR * 100 + 99;            // 7799
const int SEARCH_ID = RR * 100 + ((RR % N) + 1);  // 7708
const int MISSING_ID = RR * 100;             // 7700

// ---------------- Banner ----------------
void printBanner() {
    time_t now = time(0);
    tm *lt = localtime(&now);
    char dateBuf[20], timeBuf[20];
    strftime(dateBuf, sizeof(dateBuf), "%d-%m-%Y", lt);
    strftime(timeBuf, sizeof(timeBuf), "%H:%M:%S", lt);
    cout << "========================================================\n";
    cout << "DATA STRUCTURES AND ALGORITHMS\n";
    cout << "ASSIGNMENT 3\n";
    cout << "Student Name : Hansa Javed\n";
    cout << "Roll Number  : F24-0677\n";
    cout << "Date         : " << dateBuf << "\n";
    cout << "Time         : " << timeBuf << "\n";
    cout << "========================================================\n";
}

// ---------------- Record ----------------
struct Record {
    int id;
    string name;
    string medicine;
    int priority;
};

int calcPriority(int k) {
    return ((k * (U_DIGIT + 2) + T_DIGIT) % 3) + 1;
}

// Names and medicines (record 1 is the student's own name)
const string NAMES[12] = {
    "Hansa Javed", "Ayesha Khan", "Bilal Ahmed", "Fatima Noor",
    "Usman Ali", "Sana Malik", "Hamza Tariq", "Zainab Raza",
    "Ali Hassan", "Maryam Shah", "Imran Butt", "Noor Fatima"};
const string MEDS[12] = {
    "Panadol 500mg", "Augmentin 625mg", "Brufen 400mg", "Disprin",
    "Ventolin Inhaler", "Arinac Forte", "Flagyl 400mg", "Calpol Syrup",
    "Risek 20mg", "Surbex Z", "Cetirizine 10mg", "Amoxil 500mg"};

Record makeRecord(int k) {  // k = 1..N
    Record r;
    r.id = RR * 100 + k;
    r.name = NAMES[k - 1];
    r.medicine = MEDS[k - 1];
    r.priority = calcPriority(k);
    return r;
}

Record makeVIP() {
    Record r;
    r.id = VIP_ID;
    r.name = "Dr. Sarah Waqar (VIP)";
    r.medicine = "Insulin Injection";
    r.priority = 1;
    return r;
}

void printRecord(const Record &r) {
    cout << "[ID: " << r.id << " | " << r.name << " | " << r.medicine
         << " | Priority: " << r.priority << "]";
}

// ============================================================
// PART 1: QUEUE USING SINGLY LINKED LIST
// ============================================================
struct QNode {
    Record data;
    QNode *next;
};

class Queue {
    QNode *head;  // front
    QNode *tail;  // rear
    int count;

public:
    Queue() : head(0), tail(0), count(0) {}
    ~Queue() {
        while (head) {
            QNode *t = head;
            head = head->next;
            delete t;
        }
    }
    bool isEmpty() { return head == 0; }
    int size() { return count; }

    void enqueue(Record r) {
        QNode *n = new QNode;
        n->data = r;
        n->next = 0;
        if (tail == 0) head = tail = n;
        else {
            tail->next = n;
            tail = n;
        }
        count++;
    }

    bool dequeue(Record &out) {
        if (isEmpty()) return false;
        QNode *t = head;
        out = t->data;
        head = head->next;
        if (head == 0) tail = 0;
        delete t;
        count--;
        return true;
    }

    void front() {
        if (isEmpty()) cout << "Front: queue is empty\n";
        else { cout << "Front: "; printRecord(head->data); cout << "\n"; }
    }
    void rear() {
        if (isEmpty()) cout << "Rear : queue is empty\n";
        else { cout << "Rear : "; printRecord(tail->data); cout << "\n"; }
    }

    void display() {
        if (isEmpty()) { cout << "Queue is empty.\n"; return; }
        cout << "FRONT -> ";
        for (QNode *p = head; p; p = p->next) {
            cout << p->data.id;
            if (p->next) cout << " -> ";
        }
        cout << " <- REAR\n";
        for (QNode *p = head; p; p = p->next) {
            cout << "  ";
            printRecord(p->data);
            cout << "\n";
        }
        cout << "Size: " << count << "\n";
    }
};

void part1() {
    cout << "\n===== PART 1: QUEUE (Singly Linked List, FIFO) =====\n";
    Queue q;
    cout << "\n--- Enqueue all " << N << " records ---\n";
    for (int k = 1; k <= N; k++) {
        Record r = makeRecord(k);
        q.enqueue(r);
        cout << "Enqueued: ";
        printRecord(r);
        cout << "\n";
    }
    cout << "\n--- Complete queue ---\n";
    q.display();

    for (int i = 1; i <= 3; i++) {
        Record r;
        q.dequeue(r);
        cout << "\n--- Dequeue #" << i << " ---\nServed: ";
        printRecord(r);
        cout << "\n";
        q.front();
        q.rear();
        cout << "Current queue size: " << q.size() << "\n";
    }

    cout << "\n--- Emptying the queue ---\n";
    Record r;
    while (q.dequeue(r)) {
        cout << "Served: ";
        printRecord(r);
        cout << "\n";
    }
    cout << "Is queue empty? " << (q.isEmpty() ? "Yes" : "No") << "\n";
    cout << "\n--- Dequeue attempted on EMPTY queue ---\n";
    if (!q.dequeue(r))
        cout << "UNDERFLOW: Cannot dequeue, the queue is empty.\n";
    q.front();
    q.display();
}

// PART 2: PRIORITY QUEUE USING SORTED SINGLY LINKED LIST

struct PNode {
    Record data;
    PNode *next;
};

class PriorityQueue {
    PNode *head;
    int count;

public:
    PriorityQueue() : head(0), count(0) {}
    ~PriorityQueue() {
        while (head) {
            PNode *t = head;
            head = head->next;
            delete t;
        }
    }
    bool isEmpty() { return head == 0; }

    // Sorted insert: lower priority number first. A new node is placed
    // AFTER every node with priority <= its own, so equal priorities
    // keep arrival order (stable / FIFO).
    void insert(Record r) {
        PNode *n = new PNode;
        n->data = r;
        n->next = 0;
        if (head == 0 || r.priority < head->data.priority) {
            n->next = head;
            head = n;
        } else {
            PNode *p = head;
            while (p->next && p->next->data.priority <= r.priority)
                p = p->next;
            n->next = p->next;
            p->next = n;
        }
        count++;
    }

    bool removeFirst(Record &out) {
        if (isEmpty()) return false;
        PNode *t = head;
        out = t->data;
        head = head->next;
        delete t;
        count--;
        return true;
    }

    void display() {
        if (isEmpty()) { cout << "Priority queue is empty.\n"; return; }
        cout << "HEAD -> ";
        for (PNode *p = head; p; p = p->next)
            cout << "[" << p->data.id << " | P" << p->data.priority << "] -> ";
        cout << "NULL\n";
    }
};

void part2() {
    cout << "\n===== PART 2: PRIORITY QUEUE (Sorted Linked List) =====\n";
    PriorityQueue pq;
    for (int k = 1; k <= N; k++) {
        Record r = makeRecord(k);
        pq.insert(r);
        cout << "\nInserted: ";
        printRecord(r);
        cout << "\n";
        pq.display();
    }
    cout << "\n--- Serving all records one at a time ---\n";
    int order = 1;
    Record r;
    while (pq.removeFirst(r)) {
        cout << "Serving #" << order++ << ": ";
        printRecord(r);
        cout << "\n";
    }
    cout << "\nAll records served. Is priority queue empty? "
         << (pq.isEmpty() ? "Yes" : "No") << "\n";
    cout << "NOTE: With RR = 77 every record has priority 2, so serving order\n"
            "equals arrival order (FIFO among equal priorities).\n";
}

// Extra demo so priorities 1/2/3 mixing can be seen
void part2Bonus() {
    cout << "\n===== PART 2 (BONUS): VIP record added to the priority queue =====\n";
    PriorityQueue pq;
    for (int k = 1; k <= 4; k++) pq.insert(makeRecord(k));
    cout << "First 4 records inserted:\n";
    pq.display();
    Record v = makeVIP();
    pq.insert(v);
    cout << "\nVIP inserted: ";
    printRecord(v);
    cout << "\n";
    pq.display();
    cout << "\nVIP (priority 1) moved ahead of the priority 2 records.\n";
}

// ============================================================
// PART 3: DEQUE USING DOUBLY LINKED LIST
// ============================================================
struct DNode {
    Record data;
    DNode *prev;
    DNode *next;
};

class Deque {
    DNode *head;
    DNode *tail;
    int count;

public:
    Deque() : head(0), tail(0), count(0) {}
    ~Deque() {
        while (head) {
            DNode *t = head;
            head = head->next;
            delete t;
        }
    }
    bool isEmpty() { return head == 0; }

    void insertFront(Record r) {
        DNode *n = new DNode;
        n->data = r;
        n->prev = 0;
        n->next = head;
        if (head) head->prev = n;
        else tail = n;
        head = n;
        count++;
    }
    void insertRear(Record r) {
        DNode *n = new DNode;
        n->data = r;
        n->next = 0;
        n->prev = tail;
        if (tail) tail->next = n;
        else head = n;
        tail = n;
        count++;
    }
    bool deleteFront(Record &out) {
        if (isEmpty()) return false;
        DNode *t = head;
        out = t->data;
        head = head->next;
        if (head) head->prev = 0;
        else tail = 0;
        delete t;
        count--;
        return true;
    }
    bool deleteRear(Record &out) {
        if (isEmpty()) return false;
        DNode *t = tail;
        out = t->data;
        tail = tail->prev;
        if (tail) tail->next = 0;
        else head = 0;
        delete t;
        count--;
        return true;
    }
    void display() {
        if (isEmpty()) { cout << "Deque is empty.\n"; return; }
        cout << "FRONT <-> ";
        for (DNode *p = head; p; p = p->next) {
            cout << p->data.id;
            if (p->next) cout << " <-> ";
        }
        cout << " <-> REAR   (size " << count << ")\n";
    }
};

void part3() {
    cout << "\n===== PART 3: DEQUE (Doubly Linked List) =====\n";
    Deque d;
    cout << "\n--- Insert all " << N << " records at the REAR ---\n";
    for (int k = 1; k <= N; k++) {
        Record r = makeRecord(k);
        d.insertRear(r);
        cout << "insertRear(" << r.id << ")\n";
        d.display();
    }

    cout << "\n--- Insert VIP record at the FRONT ---\n";
    Record v = makeVIP();
    d.insertFront(v);
    cout << "insertFront(" << v.id << ")\n";
    d.display();

    cout << "\n--- Delete the most recent original record from the REAR ---\n";
    Record r;
    d.deleteRear(r);
    cout << "deleteRear() removed: ";
    printRecord(r);
    cout << "\n";
    d.display();

    cout << "\n--- Demonstrating both ends ---\n";
    d.deleteFront(r);
    cout << "deleteFront() removed: ";
    printRecord(r);
    cout << "\n";
    d.display();
    Record back = makeRecord(N);
    d.insertRear(back);
    cout << "insertRear(" << back.id << ")\n";
    d.display();
    d.insertFront(v);
    cout << "insertFront(" << v.id << ")\n";
    d.display();
    d.deleteRear(r);
    cout << "deleteRear() removed: ";
    printRecord(r);
    cout << "\n";
    d.display();
}

// ============================================================
// PART 4: LINEAR SEARCH AND BINARY SEARCH
// ============================================================
void linearSearch(Record arr[], int n, int key) {
    int comparisons = 0;
    int foundAt = -1;
    for (int i = 0; i < n; i++) {
        comparisons++;
        if (arr[i].id == key) { foundAt = i; break; }
    }
    cout << "Linear search for ID " << key << ": ";
    if (foundAt >= 0) {
        cout << "FOUND at index " << foundAt << " -> ";
        printRecord(arr[foundAt]);
        cout << "\n";
    } else cout << "NOT FOUND\n";
    cout << "Comparisons: " << comparisons << "\n";
}

void sortById(Record arr[], int n) {  // selection sort (own implementation)
    for (int i = 0; i < n - 1; i++) {
        int m = i;
        for (int j = i + 1; j < n; j++)
            if (arr[j].id < arr[m].id) m = j;
        if (m != i) {
            Record t = arr[i];
            arr[i] = arr[m];
            arr[m] = t;
        }
    }
}

void binarySearch(Record arr[], int n, int key) {
    int low = 0, high = n - 1, comparisons = 0, foundAt = -1, iter = 1;
    cout << "Binary search for ID " << key << ":\n";
    while (low <= high) {
        int mid = (low + high) / 2;
        cout << "  Iteration " << iter++ << ": low = " << low << ", mid = " << mid
             << ", high = " << high << "  (arr[mid].id = " << arr[mid].id << ")\n";
        comparisons++;
        if (arr[mid].id == key) { foundAt = mid; break; }
        else if (arr[mid].id < key) low = mid + 1;
        else high = mid - 1;
    }
    if (foundAt >= 0) {
        cout << "FOUND at index " << foundAt << " -> ";
        printRecord(arr[foundAt]);
        cout << "\n";
    } else cout << "NOT FOUND\n";
    cout << "Comparisons: " << comparisons << "\n";
}

void part4() {
    cout << "\n===== PART 4: SEARCHING =====\n";
    Record arr[N];
    for (int k = 1; k <= N; k++) arr[k - 1] = makeRecord(k);

    cout << "\nOriginal array:\n";
    for (int i = 0; i < N; i++) { cout << "  [" << i << "] "; printRecord(arr[i]); cout << "\n"; }

    cout << "\n--- A. LINEAR SEARCH ---\n";
    linearSearch(arr, N, SEARCH_ID);
    cout << "\n";
    linearSearch(arr, N, MISSING_ID);

    cout << "\n--- B. BINARY SEARCH (array sorted by ID) ---\n";
    sortById(arr, N);
    cout << "Sorted array IDs: ";
    for (int i = 0; i < N; i++) cout << arr[i].id << " ";
    cout << "\n\n";
    binarySearch(arr, N, SEARCH_ID);
    cout << "\n";
    binarySearch(arr, N, MISSING_ID);
}
// MAIN MENU
void showParameters() {
    cout << "\n--- Personalized Parameters (RR = " << RR << ") ---\n";
    cout << "T = " << T_DIGIT << ", U = " << U_DIGIT << "\n";
    cout << "System         : Pharmacy Service Counter (U = 7)\n";
    cout << "N              : 8 + (77 mod 5) = " << N << "\n";
    cout << "Record IDs     : 7701 ... 77" << N << "\n";
    cout << "Priorities     : ";
    for (int k = 1; k <= N; k++) cout << calcPriority(k) << " ";
    cout << "\nVIP ID         : " << VIP_ID << " (priority 1)\n";
    cout << "Existing ID    : " << SEARCH_ID << "\n";
    cout << "Missing ID     : " << MISSING_ID << "\n";
}
int main() {
    int choice;
    do {
        printBanner();
        cout << "PHARMACY SERVICE COUNTER SYSTEM\n";
        cout << "1. Part 1: Queue (Linked List)\n";
        cout << "2. Part 2: Priority Queue (Sorted Linked List)\n";
        cout << "3. Part 3: Deque\n";
        cout << "4. Part 4: Linear and Binary Search\n";
        cout << "5. Show personalized parameters\n";
        cout << "6. Bonus: Priority Queue with VIP\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        if (!(cin >> choice)) break;
        switch (choice) {
            case 1: part1(); break;
            case 2: part2(); break;
            case 3: part3(); break;
            case 4: part4(); break;
            case 5: showParameters(); break;
            case 6: part2Bonus(); break;
            case 0: cout << "Goodbye!\n"; break;
            default: cout << "Invalid choice.\n";
        }
        if (choice != 0) cout << "\n";
    } while (choice != 0);
    return 0;
}
