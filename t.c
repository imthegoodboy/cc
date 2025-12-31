#include <stdio.h>
#include <stdlib.h>

#define MAX 5

int deque[MAX];
int front = -1;
int rear = -1;

int isFull() {
    return (front == 0 && rear == MAX - 1) || (front == rear + 1);
}

int isEmpty() {
    return front == -1;
}

void insertFront(int data) {
    if (isFull()) {
        printf("Deque is full. Cannot insert at front.\n");
        return;
    }
    if (front == -1) {
        front = 0;
        rear = 0;
    } else if (front == 0) {
        front = MAX - 1;
    } else {
        front--;
    }
    deque[front] = data;
    printf("%d inserted at front.\n", data);
}

void insertRear(int data) {
    if (isFull()) {
        printf("Deque is full. Cannot insert at rear.\n");
        return;
    }
    if (front == -1) {
        front = 0;
        rear = 0;
    } else if (rear == MAX - 1) {
        rear = 0;
    } else {
        rear++;
    }
    deque[rear] = data;
    printf("%d inserted at rear.\n", data);
}

void deleteFront() {
    if (isEmpty()) {
        printf("Deque is empty. Cannot delete from front.\n");
        return;
    }
    int deletedItem = deque[front];
    if (front == rear) {
        front = -1;
        rear = -1;
    } else if (front == MAX - 1) {
        front = 0;
    } else {
        front++;
    }
    printf("%d deleted from front.\n", deletedItem);
}

void deleteRear() {
    if (isEmpty()) {
        printf("Deque is empty. Cannot delete from rear.\n");
        return;
    }
    int deletedItem = deque[rear];
    if (front == rear) {
        front = -1;
        rear = -1;
    } else if (rear == 0) {
        rear = MAX - 1;
    } else {
        rear--;
    }
    printf("%d deleted from rear.\n", deletedItem);
}

void display() {
    if (isEmpty()) {
        printf("Deque is empty.\n");
        return;
    }
    printf("Deque elements: ");
    int i = front;
    while (1) {
        printf("%d ", deque[i]);
        if (i == rear)
            break;
        i = (i + 1) % MAX;
    }
    printf("\n");
}

int main() {
    int choice, data;

    while (1) {
        printf("\n--- Deque Operations Menu ---\n");
        printf("1. Insert at Front\n");
        printf("2. Insert at Rear\n");
        printf("3. Delete from Front\n");
        printf("4. Delete from Rear\n");
        printf("5. Display Deque\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter integer to insert at front: ");
                scanf("%d", &data);
                insertFront(data);
                break;
            case 2:
                printf("Enter integer to insert at rear: ");
                scanf("%d", &data);
                insertRear(data);
                break;
            case 3:
                deleteFront();
                break;
            case 4:
                deleteRear();
                break;
            case 5:
                display();
                break;
            case 6:
                printf("Exiting program.\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}

/* ======================== EXPERIMENT 6 ======================== */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    char usn[15];
    char name[50];
    char branch[10];
    int sem;
    char phno[15];
    struct Student *next;
};

struct Student *head = NULL;

struct Student* createNode() {
    struct Student *newNode = (struct Student*)malloc(sizeof(struct Student));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    printf("Enter USN: ");
    scanf("%s", newNode->usn);
    printf("Enter Name: ");
    scanf(" %[^\n]s", newNode->name);
    printf("Enter Branch: ");
    scanf("%s", newNode->branch);
    printf("Enter Semester: ");
    scanf("%d", &newNode->sem);
    printf("Enter Phone Number: ");
    scanf("%s", newNode->phno);
    newNode->next = NULL;
    return newNode;
}

void createSLLFrontInsertion(int n) {
    for (int i = 0; i < n; i++) {
        struct Student *newNode = createNode();
        newNode->next = head;
        head = newNode;
        printf("Student added to the front.\n");
    }
}

void displaySLL() {
    if (head == NULL) {
        printf("Singly Linked List is empty.\n");
        return;
    }
    struct Student *current = head;
    int count = 0;
    printf("\n--- Student Data in SLL ---\n");
    while (current != NULL) {
        printf("USN: %s, Name: %s, Branch: %s, Sem: %d, PhNo: %s\n",
               current->usn, current->name, current->branch, current->sem, current->phno);
        current = current->next;
        count++;
    }
    printf("---------------------------\n");
    printf("Total number of nodes: %d\n", count);
}

void insertAtEnd() {
    struct Student *newNode = createNode();
    if (head == NULL) {
        head = newNode;
    } else {
        struct Student *current = head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newNode;
    }
    printf("Student added to the end.\n");
}

void deleteAtEnd() {
    if (head == NULL) {
        printf("SLL is empty, cannot delete from end.\n");
        return;
    }
    if (head->next == NULL) {
        printf("Deleted: USN: %s\n", head->usn);
        free(head);
        head = NULL;
        return;
    }
    struct Student *current = head;
    struct Student *prev = NULL;
    while (current->next != NULL) {
        prev = current;
        current = current->next;
    }
    printf("Deleted: USN: %s\n", current->usn);
    free(current);
    prev->next = NULL;
}

void insertAtFront() {
    struct Student *newNode = createNode();
    newNode->next = head;
    head = newNode;
    printf("Student added to the front (Stack Push operation).\n");
}

void deleteAtFront() {
    if (head == NULL) {
        printf("SLL is empty, cannot delete from front (Stack Pop operation).\n");
        return;
    }
    struct Student *temp = head;
    head = head->next;
    printf("Deleted: USN: %s (Stack Pop operation).\n", temp->usn);
    free(temp);
}

int main() {
    int choice, n;

    while (1) {
        printf("\n--- Singly Linked List Operations (Student Data) ---\n");
        printf("1. Create SLL (Front Insertion)\n");
        printf("2. Display SLL and Count Nodes\n");
        printf("3. Insert at End\n");
        printf("4. Delete at End\n");
        printf("5. Insert at Front (Stack Push)\n");
        printf("6. Delete at Front (Stack Pop)\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter the number of students to add: ");
                scanf("%d", &n);
                createSLLFrontInsertion(n);
                break;
            case 2:
                displaySLL();
                break;
            case 3:
                insertAtEnd();
                break;
            case 4:
                deleteAtEnd();
                break;
            case 5:
                insertAtFront();
                break;
            case 6:
                deleteAtFront();
                break;
            case 7:
                printf("Exiting program.\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}

/* ======================== EXPERIMENT 7 ======================== */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct EmployeeNode {
    char ssn[15], name[50],dept[30],designation[30], phno[15];
    float salary;
    struct EmployeeNode *prev;
    struct EmployeeNode *next;
};

struct EmployeeNode *head = NULL;
struct EmployeeNode *tail = NULL;
int nodeCount = 0;

struct EmployeeNode* createNode() {
    struct EmployeeNode *newNode = (struct EmployeeNode*)malloc(sizeof(struct EmployeeNode));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    printf("Enter SSN: ");
    scanf("%s", newNode->ssn);
    printf("Enter Name: ");
    scanf(" %[^\n]", newNode->name);
    printf("Enter Department: ");
    scanf(" %[^\n]", newNode->dept);
    printf("Enter Designation: ");
    scanf(" %[^\n]", newNode->designation);
    printf("Enter Salary: ");
    scanf("%f", &newNode->salary);
    printf("Enter Phone Number: ");
    scanf("%s", newNode->phno);
    newNode->prev = NULL;
    newNode->next = NULL;
    return newNode;
}

void createDLL() {
    int n, i;
    printf("Enter the number of employees to add: ");
    scanf("%d", &n);
    for (i = 0; i < n; i++) {
        printf("\nEnter details for employee %d:\n", i + 1);
        struct EmployeeNode *newNode = createNode();
        if (head == NULL) {
            head = newNode;
            tail = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
        nodeCount++;
    }
    printf("DLL created with %d employee nodes.\n", n);
}

void displayDLL() {
    if (head == NULL) {
        printf("Doubly Linked List is empty.\n");
        return;
    }
    struct EmployeeNode *current = head;
    int i = 1;
    printf("\n--- Employee Data in DLL ---\n");
    while (current != NULL) {
        printf("Employee %d:\n", i++);
        printf("  SSN: %s\n", current->ssn);
        printf("  Name: %s\n", current->name);
        printf("  Department: %s\n", current->dept);
        printf("  Designation: %s\n", current->designation);
        printf("  Salary: %.2f\n", current->salary);
        printf("  Phone Number: %s\n", current->phno);
        printf("---------------------------\n");
        current = current->next;
    }
    printf("Total number of nodes in DLL: %d\n", nodeCount);
}

void insertAtEnd() {
    struct EmployeeNode *newNode = createNode();
    if (head == NULL) {
        head = newNode;
        tail = newNode;
    } else {
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }
    nodeCount++;
    printf("Employee inserted at the end.\n");
}

void deleteAtEnd() {
    if (head == NULL) {
        printf("DLL is empty. Cannot delete from end.\n");
        return;
    }
    struct EmployeeNode *temp = tail;
    if (head == tail) {
        head = NULL;
        tail = NULL;
    } else {
        tail = tail->prev;
        tail->next = NULL;
    }
    printf("Employee with SSN %s deleted from the end.\n", temp->ssn);
    free(temp);
    nodeCount--;
}

void insertAtFront() {
    struct EmployeeNode *newNode = createNode();
    if (head == NULL) {
        head = newNode;
        tail = newNode;
    } else {
        newNode->next = head;
        head->prev = newNode;
        head = newNode;
    }
    nodeCount++;
    printf("Employee inserted at the front.\n");
}

void deleteAtFront() {
    if (head == NULL) {
        printf("DLL is empty. Cannot delete from front.\n");
        return;
    }
    struct EmployeeNode *temp = head;
    if (head == tail) {
        head = NULL;
        tail = NULL;
    } else {
        head = head->next;
        head->prev = NULL;
    }
    printf("Employee with SSN %s deleted from the front.\n", temp->ssn);
    free(temp);
    nodeCount--;
}

void demonstrateDeque() {
    printf("\n--- Demonstrating DLL as a Double Ended Queue (Deque) ---\n");
    printf("1. Enqueue (Insert) at Front\n");
    insertAtFront();
    displayDLL();

    printf("\n2. Enqueue (Insert) at Rear (End)\n");
    insertAtEnd();
    displayDLL();

    printf("\n3. Dequeue (Delete) from Front\n");
    deleteAtFront();
    displayDLL();

    printf("\n4. Dequeue (Delete) from Rear (End)\n");
    deleteAtEnd();
    displayDLL();
}

int main() {
    int choice;
    do {
        printf("\n--- Doubly Linked List Operations Menu ---\n");
        printf("1. Create DLL (End Insertion)\n");
        printf("2. Display DLL Status and Count Nodes\n");
        printf("3. Insert at End\n");
        printf("4. Delete at End\n");
        printf("5. Insert at Front\n");
        printf("6. Delete at Front\n");
        printf("7. Demonstrate as Double Ended Queue\n");
        printf("8. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                createDLL();
                break;
            case 2:
                displayDLL();
                break;
            case 3:
                insertAtEnd();
                break;
            case 4:
                deleteAtEnd();
                break;
            case 5:
                insertAtFront();
                break;
            case 6:
                deleteAtFront();
                break;
            case 7:
                demonstrateDeque();
                break;
            case 8:
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 8);

    struct EmployeeNode *current = head;
    while (current != NULL) {
        struct EmployeeNode *temp = current;
        current = current->next;
        free(temp);
    }
    return 0;
}

/* ======================== EXPERIMENT 8 ======================== */

#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *left;
    struct Node *right;
};

struct Node* createNode(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

struct Node* insert(struct Node* root, int data) {
    if (root == NULL) {
        return createNode(data);
    }
    if (data < root->data) {
        root->left = insert(root->left, data);
    } else if (data > root->data) {
        root->right = insert(root->right, data);
    }
    return root;
}

void inorderTraversal(struct Node* root) {
    if (root != NULL) {
        inorderTraversal(root->left);
        printf("%d ", root->data);
        inorderTraversal(root->right);
    }
}

void preorderTraversal(struct Node* root) {
    if (root != NULL) {
        printf("%d ", root->data);
        preorderTraversal(root->left);
        preorderTraversal(root->right);
    }
}

void postorderTraversal(struct Node* root) {
    if (root != NULL) {
        postorderTraversal(root->left);
        postorderTraversal(root->right);
        printf("%d ", root->data);
    }
}

struct Node* search(struct Node* root, int key) {
    if (root == NULL || root->data == key) {
        return root;
    }
    if (key < root->data) {
        return search(root->left, key);
    } else {
        return search(root->right, key);
    }
}

int main() {
    struct Node* root = NULL;
    int choice, data, key;
    int initial_elements[] = {6, 9, 5, 2, 8, 15, 24, 14, 7, 8, 5, 2};
    int num_initial_elements = sizeof(initial_elements) / sizeof(initial_elements[0]);

    do {
        printf("\n--- Binary Search Tree Operations ---\n");
        printf("1. Create BST with initial elements\n");
        printf("2. Traverse BST (Inorder, Preorder, Postorder)\n");
        printf("3. Search for an element\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                if (root != NULL) {
                    printf("BST already created. Re-creating will overwrite.\n");
                }
                root = NULL;
                for (int i = 0; i < num_initial_elements; i++) {
                    root = insert(root, initial_elements[i]);
                }
                printf("BST created with initial elements.\n");
                break;
            case 2:
                if (root == NULL) {
                    printf("BST is empty. Please create the BST first.\n");
                } else {
                    printf("Inorder Traversal: ");
                    inorderTraversal(root);
                    printf("\n");
                    printf("Preorder Traversal: ");
                    preorderTraversal(root);
                    printf("\n");
                    printf("Postorder Traversal: ");
                    postorderTraversal(root);
                    printf("\n");
                }
                break;
            case 3:
                if (root == NULL) {
                    printf("BST is empty. Please create the BST first.\n");
                } else {
                    printf("Enter the element to search: ");
                    scanf("%d", &key);
                    if (search(root, key) != NULL) {
                        printf("Element %d found in the BST.\n", key);
                    } else {
                        printf("Element %d not found in the BST.\n", key);
                    }
                }
                break;
            case 4:
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 4);

    return 0;
}

/* ======================== EXPERIMENT 9 ======================== */

#include <stdio.h>
#include <stdlib.h>

#define MAX_CITIES 20

int adjMatrix[MAX_CITIES][MAX_CITIES];
int visited[MAX_CITIES];
int numCities;

void createGraph() {
    int i, j;
    printf("Enter the number of cities (max %d): ", MAX_CITIES);
    scanf("%d", &numCities);

    if (numCities > MAX_CITIES || numCities <= 0) {
        printf("Invalid number of cities. Exiting.\n");
        exit(0);
    }

    printf("Enter the adjacency matrix (1 if there is a directed path, 0 otherwise):\n");
    for (i = 0; i < numCities; i++) {
        for (j = 0; j < numCities; j++) {
            scanf("%d", &adjMatrix[i][j]);
        }
    }
}

void dfs(int startNode) {
    int j;
    visited[startNode] = 1;
    printf("%d ", startNode);

    for (j = 0; j < numCities; j++) {
        if (adjMatrix[startNode][j] == 1 && !visited[j]) {
            dfs(j);
        }
    }
}

int main() {
    int startNode, i;

    createGraph();

    printf("\nEnter the starting node (0 to %d) to find reachable nodes: ", numCities - 1);
    scanf("%d", &startNode);

    if (startNode >= numCities || startNode < 0) {
        printf("Invalid starting node.\n");
        return 1;
    }

    for (i = 0; i < numCities; i++) {
        visited[i] = 0;
    }

    printf("Nodes reachable from starting node %d using DFS:\n", startNode);
    dfs(startNode);
    printf("\n");

    return 0;
}

/* ======================== EXPERIMENT 10 ======================== */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int key;
    char name[50];
} Employee;

Employee *hashTable[100];
int tableSize;

int fnCompHash(int k) {
    return k % tableSize;
}

void fnInsRecord(Employee *emp) {
    int index = fnCompHash(emp->key);

    while (hashTable[index] != NULL) {
        printf("Collision at index %d for key %d. Probing...\n", index, emp->key);
        index = (index + 1) % tableSize;
        if (index == fnCompHash(emp->key)) {
            printf("Hash Table Full! Cannot insert key %d.\n", emp->key);
            return;
        }
    }
    hashTable[index] = emp;
}

Employee *fnSrchRecord(int searchKey) {
    int index = fnCompHash(searchKey);
    int originalIndex = index;

    while (hashTable[index] != NULL) {
        if (hashTable[index]->key == searchKey) {
            return hashTable[index];
        }
        index = (index + 1) % tableSize;
        if (index == originalIndex) {
            break;
        }
    }
    return NULL;
}

void displayHashTable() {
    printf("\n--- Hash Table Contents ---\n");
    for (int i = 0; i < tableSize; i++) {
        printf("Index %d: ", i);
        if (hashTable[i] != NULL) {
            printf("Key: %d, Name: %s\n", hashTable[i]->key, hashTable[i]->name);
        } else {
            printf("Empty\n");
        }
    }
    printf("---------------------------\n");
}

int main() {
    int n;
    printf("Enter the number of employee records (N): ");
    scanf("%d", &n);

    printf("Enter the size of the hash table (m, e.g., 10, 15): ");
    scanf("%d", &tableSize);

    for (int i = 0; i < tableSize; i++) {
        hashTable[i] = NULL;
    }

    printf("\nEnter employee details (4-digit Key, Name):\n");
    for (int i = 0; i < n; i++) {
        Employee *newEmp = (Employee *)malloc(sizeof(Employee));
        if (newEmp == NULL) {
            perror("Memory allocation failed");
            return 1;
        }
        printf("Record %d (Key Name): ", i + 1);
        scanf("%d %s", &newEmp->key, newEmp->name);
        fnInsRecord(newEmp);
    }

    displayHashTable();

    int searchKey;
    printf("\nEnter a 4-digit key to search: ");
    scanf("%d", &searchKey);
    Employee *result = fnSrchRecord(searchKey);
    if (result != NULL) {
        printf("Found: Key %d, Name %s\n", result->key, result->name);
    } else {
        printf("Key %d not found.\n", searchKey);
    }

    return 0;
}
