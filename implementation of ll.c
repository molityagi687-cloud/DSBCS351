#include <stdio.h>
#include <stdlib.h>

// Node structure
struct Node {
    int data;
    struct Node *next;
};

// Create a new node
struct Node* createNode(int data) {
    struct Node *newNode = (struct Node*)malloc(sizeof(struct Node));

    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    newNode->data = data;
    newNode->next = NULL;

    return newNode;
}

// Insert at the beginning
void insertAtBeginning(struct Node **head, int data) {
    struct Node *newNode = createNode(data);

    newNode->next = *head;
    *head = newNode;

    printf("%d inserted successfully.\n", data);
}

// Insert at the end
void insertAtEnd(struct Node **head, int data) {
    struct Node *newNode = createNode(data);

    if (*head == NULL) {
        *head = newNode;
        return;
    }

    struct Node *temp = *head;

    while (temp->next != NULL) {
        temp = temp->next;
    }

    temp->next = newNode;

    printf("%d inserted successfully.\n", data);
}

// Delete a node
void deleteNode(struct Node **head, int data) {
    if (*head == NULL) {
        printf("Linked list is empty.\n");
        return;
    }

    struct Node *temp = *head;
    struct Node *previous = NULL;

    // If the first node contains the data
    if (temp->data == data) {
        *head = temp->next;
        free(temp);
        printf("%d deleted successfully.\n", data);
        return;
    }

    // Search for the node
    while (temp != NULL && temp->data != data) {
        previous = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("%d not found in the list.\n", data);
        return;
    }

    previous->next = temp->next;
    free(temp);

    printf("%d deleted successfully.\n", data);
}

// Search for a value
void search(struct Node *head, int data) {
    int position = 1;

    while (head != NULL) {
        if (head->data == data) {
            printf("%d found at position %d.\n", data, position);
            return;
        }

        head = head->next;
        position++;
    }

    printf("%d not found in the list.\n", data);
}

// Display the linked list
void display(struct Node *head) {
    if (head == NULL) {
        printf("Linked list is empty.\n");
        return;
    }

    printf("Linked List: ");

    while (head != NULL) {
        printf("%d", head->data);

        if (head->next != NULL) {
            printf(" -> ");
        }

        head = head->next;
    }

    printf(" -> NULL\n");
}

// Free all nodes
void freeList(struct Node **head) {
    struct Node *temp;

    while (*head != NULL) {
        temp = *head;
        *head = (*head)->next;
        free(temp);
    }
}

int main() {
    struct Node *head = NULL;
    int choice, data;

    while (1) {
        printf("\n===== LINKED LIST MENU =====\n");
        printf("1. Insert at Beginning\n");
        printf("2. Insert at End\n");
        printf("3. Delete Node\n");
        printf("4. Search\n");
        printf("5. Display\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");

        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter data: ");
                scanf("%d", &data);
                insertAtBeginning(&head, data);
                break;

            case 2:
                printf("Enter data: ");
                scanf("%d", &data);
                insertAtEnd(&head, data);
                break;

            case 3:
                printf("Enter data to delete: ");
                scanf("%d", &data);
                deleteNode(&head, data);
                break;

            case 4:
                printf("Enter data to search: ");
                scanf("%d", &data);
                search(head, data);
                break;

            case 5:
                display(head);
                break;

            case 6:
                freeList(&head);
                printf("Program ended.\n");
                return 0;

            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}
