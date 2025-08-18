#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the struct to store the data
typedef struct data {
    char first_name[20];
    char last_name[20];
    int puid;
    int age;
} Data;

// Define the node structure for the linked list
typedef struct node {
    Data data;
    struct node* next;
} Node;

// Define the stack structure
typedef struct stack {
    Node* head;
} Stack;

// Define the queue structure
typedef struct queue {
    Node* head;
    Node* tail;
} Queue;

// Function to push a new node to the stack
void push(Stack* stack, Data data) {
    Node* node = (Node*) malloc(sizeof(Node));
    node->data = data;
    node->next = stack->head;
    stack->head = node;
}

// Function to pop the top node from the stack
void pop(Stack* stack) {
    if (stack->head == NULL) {
        printf("Stack is empty\n");
        return;
    }
    Node* node = stack->head;
    stack->head = stack->head->next;
    free(node);
}

// Function to add a new node to the queue
void enqueue(Queue* queue, Data data) {
    Node* node = (Node*) malloc(sizeof(Node));
    node->data = data;
    node->next = NULL;
    if (queue->tail == NULL) {
        queue->head = node;
        queue->tail = node;
    } else {
        queue->tail->next = node;
        queue->tail = node;
    }
}

// Function to remove the first node from the queue
void dequeue(Queue* queue) {
    if (queue->head == NULL) {
        printf("Queue is empty\n");
        return;
    }
    Node* node = queue->head;
    queue->head = queue->head->next;
    free(node);
    if (queue->head == NULL) {
        queue->tail = NULL;
    }
}

// Function to empty the stack
void empty_stack(Stack* stack) {
while (stack->head != NULL) {
pop(stack);
}
}

// Function to empty the queue
void empty_queue(Queue* queue) {
while (queue->head != NULL) {
dequeue(queue);
}
}

// Function to print the contents of the stack in reverse order
void print_stack(Stack* stack) {
printf("Stack:\n");
Node* node = stack->head;
while (node != NULL) {
printf("%s %s (%d, %d)\n", node->data.first_name, node->data.last_name, node->data.puid, node->data.age);
node = node->next;
}
}

// Function to print the contents of the queue in order of arrival
void print_queue(Queue* queue) {
printf("Queue:\n");
Node* node = queue->head;
while (node != NULL) {
printf("%s %s (%d, %d)\n", node->data.first_name, node->data.last_name, node->data.puid, node->data.age);
node = node->next;
}
}

// Function to count the number of moves performed on the stack
int count_moves_stack(Stack* stack) {
int count = 0;
Node* node = stack->head;
while (node != NULL) {
count++;
node = node->next;
}
return count;
}

// Function to count the number of moves performed on the queue
int count_moves_queue(Queue* queue) {
int count = 0;
Node* node = queue->head;
while (node != NULL) {
count++;
node = node->next;
}
return count;
}

// Function to read input data from the user
Data read_data() {
Data data;
printf("First name: ");
scanf("%s", data.first_name);
printf("Last name: ");
scanf("%s", data.last_name);
printf("PUID: ");
scanf("%d", &data.puid);
printf("Age: ");
scanf("%d", &data.age);
return data;
}

int main() {
Stack stack = {NULL};
Queue queue = {NULL, NULL};
int choice;
do {
printf("\nChoose an option:\n");
printf("1. Push (add to stack)\n");
printf("2. Pop (remove from stack)\n");
printf("3. Enqueue (add to queue)\n");
printf("4. Dequeue (remove from queue)\n");
printf("5. Add element (both push and enqueue)\n");
printf("6. Remove element (both pop and dequeue)\n");
printf("7. Empty stack\n");
printf("8. Empty queue\n");
printf("9. Print stack\n");
printf("10. Print queue\n");
printf("11. Print number of moves for stack\n");
printf("12. Print number of moves for queue\n");
printf("13. Exit\n");
printf("Enter your choice: ");
scanf("%d", &choice);
switch (choice) {
        case 1: {
            Data data = read_data();
            push(&stack, data);
            enqueue(&queue, data);
            break;
        }
        case 2: {
            pop(&stack);
            break;
        }
        case 3: {
            Data data = read_data();
            enqueue(&queue, data);
            push(&stack, data);
            break;
        }
        case 4: {
            dequeue(&queue);
            break;
        }
        case 5: {
            Data data = read_data();
            push(&stack, data);
            enqueue(&queue, data);
            break;
        }
        case 6: {
            pop(&stack);
            dequeue(&queue);
            break;
        }
        case 7: {
            empty_stack(&stack);
            break;
        }
        case 8: {
            empty_queue(&queue);
            break;
        }
        case 9: {
            print_stack(&stack);
            break;
        }
        case 10: {
            print_queue(&queue);
            break;
        }
        case 11: {
            int moves = count_moves_stack(&stack) + 1;
            printf("Number of moves for stack: %d\n", moves);
            break;
        }
        case 12: {
            int moves = count_moves_queue(&queue) + 1;
            printf("Number of moves for queue: %d\n", moves);
            break;
        }
        case 13: {
            printf("Exiting program...\n");
            break;
        }
        default: {
            printf("Invalid choice, please try again.\n");
            break;
        }
    }
} while (choice != 13);

return 0;
}
