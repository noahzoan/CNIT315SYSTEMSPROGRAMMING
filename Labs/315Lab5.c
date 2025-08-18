#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXSIZE 100

typedef struct student { //creating a node struct that contains student info
    char firstName[50];
    char lastName[50];
    char puid[11];
    int age;
}Student;

typedef struct node { //defining node struct for linked list
    Student data;
    struct node* next;
}Node;

typedef struct stack {
  Node* head;
}Stack;

// Define a struct for the linked list/array queue
typedef struct queue {
    Node* front;
    Node* rear;
}Queue;

Node* head  = NULL;

void pushLL(Stack* stack,Student student) {
    Node* temp;
    temp = (Node*)malloc(sizeof(Node));
    temp->data = student;
    temp->next = stack->head;
    stack->head = temp;
}

void popLL(Stack* stack) {
    if (stack->head == NULL) {
        printf("\nLinked list stack is empty!");
        return;
    }
    Node* temp;
    temp = stack->head;
    stack->head = stack->head->next;
    free(temp);
}

void emptyStackLL(Stack* stack) {
  while (stack->head != NULL) {
    popLL(stack);
  }
}

void stackPrintLL(Stack* stack) {
    Node* temp = stack->head;
    printf("\nLinked list stack:\n");
    while (temp != NULL) {
        printf("%s %s %s %d\n", temp->data.firstName, temp->data.lastName, temp->data.puid, temp->data.age);
        temp = temp->next;
    }
}

// Enqueue a node at the rear of the queue
void enqueueLL(Queue* a, Student x) {
    // Allocate memory for a new node
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = x;
    newNode->next = NULL;

    if (a->rear == NULL) {
        // If the queue is empty, make the new node the front and rear
        a->front = a->rear = newNode;
        return;
    }

    // Otherwise, add the new node to the rear of the queue
    a->rear->next = newNode;
    a->rear = newNode;
}

int dequeueLL(Queue* a) {
    if (a->front == NULL) {
        printf("Queue is empty!\n");
        return -1;
    }

    // Store the data of the front node
    a->front->data;

    // Move the front pointer to the next node
    Node* temp = a->front;
    a->front = a->front->next;

    // If the front is now NULL, the queue is empty
    if (a->front == NULL) {
        a->rear = NULL;
    }

    // Free the memory for the dequeued node
    free(temp);
    return 0;
}

void emptyQueueLL(Queue* queue) {
  while (queue->front != NULL) {
    dequeueLL(queue);
  }
}

void printQueueLL(Queue* a) {
    if (a->front == NULL) {
        printf("Queue is empty\n");
    }
    else {
        printf("Queue contains: ");
        Node* temp = a->front;
        while (temp != NULL) {
            printf("%s %s %s %d\n", temp->data.firstName, temp->data.lastName, temp->data.puid, temp->data.age);
            temp = temp->next;
        }
        printf("\n");
    }
}

//Array Stack Functions
struct student stackArray[MAXSIZE];
int frontIndex = 0, rearIndex = -1;

void pushA(Stack* stack, Student x) {
    if (rearIndex >= MAXSIZE - 1) {
        printf("\nArray stack overflow!");
        return;
    }
    else {
        rearIndex++;
        stackArray[rearIndex] = x;
    }
}

void popA() {
    if (frontIndex > rearIndex) {
        printf("\nArray stack is empty!");
        return;
    }
    else {
        printf("\nPopped element: %s %s %s %d", stackArray[frontIndex].firstName, stackArray[frontIndex].lastName, stackArray[frontIndex].puid, stackArray[frontIndex].age);
        frontIndex++;
    }
}

void emptyStackA(Stack* stack) {
  while (stack->head != NULL) {
    popA(stack);
  }
}

void printA() {
    printf("\nArray queue:\n");
    for (int i = frontIndex; i <= rearIndex; i++) {
        printf("%s %s %s %d\n", stackArray[i].firstName, stackArray[i].lastName, stackArray[i].puid, stackArray[i].age);
    }
}

void enqueueA(Student* student) {
    if (rearIndex >= MAXSIZE - 1) {
        printf("Queue overflow\n");
    } else {
        rearIndex++;
        stackArray[rearIndex] = *student;
    }
}

int dequeueA(Queue* a) {
    if (a->front == NULL) {
        printf("Queue is empty!\n");
        return -1;
    }

    // Store the data of the front node
    a->front->data;

    // Move the front pointer to the next node
    Node* temp = a->front;
    a->front = a->front->next;

    // If the front is now NULL, the queue is empty
    if (a->front == NULL) {
        a->rear = NULL;
    }

    // Free the memory for the dequeued node
    free(temp);
    return 0;
}

void emptyQueueA(Queue* queue) {
  while (queue->front != NULL) {
    dequeueA(queue);
  }
}

void printQueueA(Queue* a) {
    if (a->front == NULL) {
        printf("Queue is empty\n");
    }
    else {
        printf("Queue contains: ");
        Node* temp = a->front;
        while (temp != NULL) {
            printf("%s %s %s %d ", temp->data.firstName, temp->data.lastName, temp->data.puid, temp->data.age);
            temp = temp->next;
        }
        printf("\n");
    }
}

// Function to count the number of moves performed on the stack
int stackMoveCounter(Stack* stack) {
  int count = 0;
  Node* node = stack->head;
  while (node != NULL) {
    count++;
    node = node->next;
  }
  return count;
}

// Function to count the number of moves performed on the queue
int queueMoveCounter(Queue* queue) {
  int count = 0;
  Node* node = queue->front;
  while (node != NULL) {
    count++;
    node = node->next;
  }
  return count;
}

int main() {
  struct student newStudent;
  Stack stack = {NULL};
  Queue queue = {NULL, NULL};
  int choiceNum, nestChoiceNum;
do { //do while loop for main menu
  printf("\nIf you would like to use linked lists, please enter 1.\n");
  printf("If you would like to use arrays, please enter 2.\n");
  printf("If you would like to exit the program, please enter 3.\n");
  printf("Please enter an option: ");
  scanf("%i", &choiceNum);

  if (choiceNum == 1) { //linked list stack and queue
    do{ //do while loop for sub menu for inserting
    printf("If you would like to push a node to the top of the linked list stack, please enter 1.\n");
    printf("If you would like to remove the top node of the linked list stack, please enter 2.\n");
    printf("If you would like to print the linked list stack, please enter 3.\n");
    printf("If you would like to add a node to the linked list queue, please enter 4.\n");
    printf("If you would like to delete a node from the linked list queue, please enter 5.\n");
    printf("If you would like to empty the stack, please enter 6.\n");
    printf("If you would like to empty the queue, please enter 7.\n");
    printf("If you would like to print the linked list queue, please enter 8.\n");
    printf("If you would like to know the total number of moves for the linked list stack/queue, please enter 9.\n");
    printf("Please enter an option: ");
    scanf("%i", &nestChoiceNum);

    if (nestChoiceNum==1){
      printf("Enter First Name: ");
      scanf("%s", newStudent.firstName);
      printf("Enter Last Name: ");
      scanf("%s", newStudent.lastName);
      printf("Enter a PUID (XXXXX-XXXXX): ");
      scanf("%s", newStudent.puid);
      printf("Enter Age: ");
      scanf("%d", &newStudent.age);

      pushLL(&stack,newStudent);
      break;
    }
    if (nestChoiceNum==2){
      popLL(&stack);
      break;
    }
    if (nestChoiceNum==3){
      stackPrintLL(&stack);
      break;
    }
    if (nestChoiceNum==4){
      printf("Enter First Name: ");
      scanf("%s", newStudent.firstName);
      printf("Enter Last Name: ");
      scanf("%s", newStudent.lastName);
      printf("Enter a PUID (XXXXX-XXXXX): ");
      scanf("%s", newStudent.puid);
      printf("Enter Age: ");
      scanf("%d", &newStudent.age);

      enqueueLL(&queue, newStudent);
      break;
    }
    if (nestChoiceNum==5){
      dequeueLL(&queue);
    }
    if(nestChoiceNum==6){
      emptyStackLL(&stack);
    }
    if(nestChoiceNum==7){
      emptyQueueLL(&queue);
    }
    if(nestChoiceNum==8){
      printQueueLL(&queue);
    }
    if(nestChoiceNum==9){
      int stackMoves = stackMoveCounter(&stack) + 1;
      printf("Number of moves for stack: %d\n", stackMoves);
      int queueMoves = queueMoveCounter(&queue) + 1;
      printf("Number of moves for queue: %d\n", queueMoves);
      break;
    }
  }while (nestChoiceNum!=9);
}

  if (choiceNum == 2) { //array stack and queue
    do{ //do while loop for sub menu for inserting
    printf("If you would like to push a node to the top of the array stack, please enter 1.\n");
    printf("If you would like to remove the top node of the array stack, please enter 2.\n");
    printf("If you would like to print the array stack, please enter 3.\n");
    printf("If you would like to add a node to the array queue, please enter 4.\n");
    printf("If you would like to delete a node from the array queue, plase enter 5.\n");
    printf("If you would like to empty the stack, please enter 6.\n");
    printf("If you would like to empty the queue, please enter 7.\n");
    printf("If you would like to print the array queue, please enter 8.\n");
    printf("If you would like to know the total number of moves for the array stack/queue, please enter 9.\n");
    printf("Please enter an option: ");
    scanf("%i", &nestChoiceNum);

    if (nestChoiceNum==1){
      printf("Enter First Name: ");
      scanf("%s", newStudent.firstName);
      printf("Enter Last Name: ");
      scanf("%s", newStudent.lastName);
      printf("Enter a PUID (XXXXX-XXXXX): ");
      scanf("%s", newStudent.puid);
      printf("Enter Age: ");
      scanf("%d", &newStudent.age);

      pushA(&stack,newStudent);
      break;
    }
    if (nestChoiceNum==2){
      popA(&stack);
      break;
    }
    if (nestChoiceNum==3){
      printA();
    }
    if (nestChoiceNum==4){
      printf("Enter First Name: ");
      scanf("%s", newStudent.firstName);
      printf("Enter Last Name: ");
      scanf("%s", newStudent.lastName);
      printf("Enter a PUID (XXXXX-XXXXX): ");
      scanf("%s", newStudent.puid);
      printf("Enter Age: ");
      scanf("%d", &newStudent.age);

      enqueueA(&newStudent);
      break;
    }
    if (nestChoiceNum==5){
      emptyQueueA(&queue);
      break;
    }
    if(nestChoiceNum==6){
      emptyStackLL(&stack);
    }
    if(nestChoiceNum==7){
      emptyQueueLL(&queue);
    }
    if (nestChoiceNum==8){
      printQueueA(&queue);
    }
    if (nestChoiceNum==9){
      int stackMoves = stackMoveCounter(&stack) + 1;
      printf("Number of moves for stack: %d\n", stackMoves);
      int queueMoves = queueMoveCounter(&queue) + 1;
      printf("Number of moves for queue: %d\n", queueMoves);
      break;
    }
  } while (nestChoiceNum!=11);
}


} while (choiceNum != 3);

printf("Thank you for using the program. Have a great day!\n");

return 0;
}

/*Sources:
https://www.geeksforgeeks.org/queue-data-structure/#
https://www.geeksforgeeks.org/introduction-and-array-implementation-of-queue/
https://www.geeksforgeeks.org/queue-linked-list-implementation/
https://www.geeksforgeeks.org/introduction-to-stack-data-structure-and-algorithm-tutorials/
ChatGPT, personal communication 2023
https://www.tutorialspoint.com/data_structures_algorithms/queue_program_in_c.htm
https://www.scaler.com/topics/stack-in-c/
https://www.digitalocean.com/community/tutorials/stack-in-c
*/
