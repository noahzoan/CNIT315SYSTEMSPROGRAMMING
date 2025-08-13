#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct student { //creating a node struct that contains student info
    char firstName[50];
    char lastName[50];
    char major[100];
    float gpa;
    struct student *next;
};

struct linkedList { //creating the start position of the node struct
    struct student *start;
};


void createListNoNodes(struct linkedList* list) { //creating the struct with no nodes
    list->start = NULL;
}

void createListNode(struct linkedList *list, char firstName[], char lastName[], char major[], float gpa) { //creating a single student node
  struct student *newNode = malloc(sizeof(struct student));
  strcpy(newNode->firstName, firstName); //copies argument passed through string into node
  strcpy(newNode->lastName, lastName);
  strcpy(newNode->major, major);
  newNode->gpa = gpa;
  newNode->next = NULL;
  list->start = newNode; //setting the start of the list to a new node
}

void insertFront(struct linkedList *list, char firstName[], char lastName[], char major[], float gpa) { //inserting a node at the beginning of the list
  struct student *newNode = malloc(sizeof(struct student));
  strcpy(newNode->firstName, firstName); //copies argument passed through string into node
  strcpy(newNode->lastName, lastName);
  strcpy(newNode->major, major);
  newNode->gpa = gpa;
  newNode->next = list->start;
  list->start = newNode;
}

void insertMiddle(struct linkedList *list, char firstName[], char lastName[], char major[], float gpa) {//insert a node in the middle of the list.
    struct student *newNode = malloc(sizeof(struct student));
    strcpy(newNode->firstName, firstName); //copies argument passed through string into node
    strcpy(newNode->lastName, lastName);
    strcpy(newNode->major, major);
    newNode->gpa = gpa;
    newNode->next = NULL;
      if (list->start == NULL) {
        list->start = newNode;
    }
    else {// Calculating the middle of the list
        int count = 0;
        struct student *currentNode = list->start;
        while (currentNode != NULL) {
            count++;
            currentNode = currentNode->next;
        }
        int middle = count / 2; // Traversing the list until the middle is reached
        currentNode = list->start;
        int i = 0;
        while (i < middle && currentNode->next != NULL) {
            i++;
            currentNode = currentNode->next; // Insert the new node at the middle position
        }
        newNode->next = currentNode->next;
        currentNode->next = newNode;
    }
}
void insertEnd(struct linkedList *list, char firstName[], char lastName[], char major[], float gpa) { //inserting a node at the end of the list
  struct student *newNode = malloc(sizeof(struct student));
  strcpy(newNode->firstName, firstName); //copies argument passed through string into node
  strcpy(newNode->lastName, lastName);
  strcpy(newNode->major, major);
  newNode->gpa = gpa;
  newNode->next = NULL;
  if (list->start == NULL) { //if there isn't a node, it will start a new node
      list->start = newNode;
  }
  else{
      struct student *currentNode = list->start;
      while (currentNode->next != NULL) {
          currentNode = currentNode->next;
      }
      currentNode->next = newNode;
  }
}

void deleteFront(struct linkedList *list){ //delete the first node in the list.
    if (list->start == NULL){
        printf("List is empty\n");
    }
    else{
        struct student *temp = list->start; //creating a temp node for the start of the list
        list->start = temp->next;
        free(temp); //first node memory will be deleted
    }
  }
void deleteMiddle(struct linkedList *list){ //delete a node in the middle of the list.
if (list->start->next == NULL){
      printf("Linked list has only one node.\n");
      return;
    }
    struct student *prevNode=NULL;
    struct student *currentNode=list->start;
    int count = 0;
    while (currentNode != NULL){
      count++;
      currentNode = currentNode->next;
    }
    int middle = count / 2;
    currentNode = list->start;
    int i = 0;
    while (i < middle && currentNode->next != NULL) {
      i++;
      prevNode = currentNode;
      currentNode = currentNode->next;
    }
    if (currentNode == NULL) {
      printf("Invalid position.\n");
    } else if (prevNode == NULL) {
      list->start = currentNode->next;
      free(currentNode);
    } else {
      prevNode->next = currentNode->next;
      free(currentNode);
    }
  }

void deleteEnd(struct linkedList *list) { //delete a node at the end of the list.
    if (list->start == NULL) {
        printf("Linked list is empty.\n");
        return;
    }
    if (list->start->next == NULL){ // If linked list has only one node
        free(list->start);
        list->start = NULL;
        return;
    }
    struct student *temp = list->start; // Traverse the linked list to find the second last node
    while (temp->next->next != NULL){
        temp = temp->next;
    }
    free(temp->next); // Free the last node and update the second last node's next pointer
    temp->next = NULL;
  }
void traverse(struct linkedList *list, char *major){ //traverse the list based on some key value in the data portion of the node
struct student *currentNode=list->start;
while (currentNode!=NULL){
    if (strcmp(currentNode->major, major)==0){ // Check if the current node's major matches the given major
        printf("First name: %s\n", currentNode->firstName); // Print out the node's information
        printf("Last name: %s\n", currentNode->lastName);
        printf("Major: %s\n", currentNode->major);
        printf("GPA: %.2f\n", currentNode->gpa);
    }
    currentNode = currentNode->next; // Move on to the next node
  }
}

void lookUpByIndex(struct linkedList *list, int index){ //find a particular node by an index number.Return -1 if that index does not exist.
    struct student *currentNode = list->start;
    int i = 0;
      while (currentNode != NULL){
          if (i == index){
            printf("First name: %s\n", currentNode->firstName); // Print out the node's information
            printf("Last name: %s\n", currentNode->lastName);
            printf("Major: %s\n", currentNode->major);
            printf("GPA: %.2f\n", currentNode->gpa);
            printf("\n");
            return;
        }
        i++;
        currentNode = currentNode->next;
    }
    printf("-1 \n");
  }

void printNode(struct student *currentNode){ //print information in the current node: first name, last name, major, and GPA
  printf("First name: %s\n", currentNode->firstName);
  printf("Last name: %s\n", currentNode->lastName);
  printf("Major: %s\n", currentNode->major);
  printf("GPA: %.2f\n", currentNode->gpa);
}

int main() {
  struct linkedList list;
  createListNoNodes(&list);
  int choiceNum;
  int nestChoiceNum;
do { //do while loop for main menu
  printf("\nIf you would like to add a new student to the list, please enter 1.\n");
  printf("If you would like to insert students, please enter 2.\n");
  printf("If you would like the delete students, please enter 3. \n");
  printf("If you would like to find a list of students in a specific major, please enter 4. \n");
  printf("If you would like to find a student at a specific spot, please enter 5. \n");
  printf("If you would like to print the information for all students, please enter 6.\n");
  printf("If you would like to exit the program, please enter 7.\n");
  printf("Please enter an option: ");
  scanf("%i", &choiceNum);

  if (choiceNum == 1) { //create a node
    char firstName[50];
    char lastName[50];
    char major[100];
    float gpa;

    printf("Please enter the student's first name: ");
    scanf("%s", firstName);
    printf("Please enter the student's last name: ");
    scanf("%s", lastName);
    printf("Please enter the student's major with no spaces: ");
    scanf("%s", major);
    printf("Please enter the student's GPA: ");
    scanf("%f", &gpa);
    createListNode(&list, firstName, lastName, major, gpa);
  }

  if (choiceNum == 2) { //insertion menu
    do{ //do while loop for sub menu for inserting
    printf("If you would like to insert a student at the beginning of the list, please enter 1.\n");
    printf("If you would like the insert a student in the middle of the list, please enter 2. \n");
    printf("If you would like to insert a student at the end of the list, please enter 3.\n");
    printf("If you would like to stop inserting students, please enter 4. \n");
    printf("Please enter an option: ");
    scanf("%i", &nestChoiceNum);
    if (nestChoiceNum==1){
      char firstName[50];
      char lastName[50];
      char major[100];
      float gpa;

      printf("Please enter the student's first name: ");
      scanf("%s", firstName);
      printf("Please enter the student's last name: ");
      scanf("%s", lastName);
      printf("Please enter the student's major separated with an underscore: ");
      scanf("%s", major);
      printf("Please enter the student's GPA: ");
      scanf("%f", &gpa);
      insertFront(&list, firstName, lastName, major, gpa);
      break;
    }
    if (nestChoiceNum==2){
      char firstName[50];
      char lastName[50];
      char major[100];
      float gpa;

      printf("Please enter the student's first name: ");
      scanf("%s", firstName);
      printf("Please enter the student's last name: ");
      scanf("%s", lastName);
      printf("Please enter the student's major separated with an underscore: ");
      scanf("%s", major);
      printf("Please enter the student's GPA: ");
      scanf("%f", &gpa);
      insertMiddle(&list, firstName, lastName, major, gpa);
      break;
    }
    if (nestChoiceNum==3){
      char firstName[50];
      char lastName[50];
      char major[100];
      float gpa;

      printf("Please enter the student's first name: ");
      scanf("%s", firstName);
      printf("Please enter the student's last name: ");
      scanf("%s", lastName);
      printf("Please enter the student's major separated with an underscore: ");
      scanf("%s",major);
      printf("Please enter the student's GPA: ");
      scanf("%f", &gpa);
      insertEnd(&list, firstName, lastName, major, gpa);
      break;
    }
    if (nestChoiceNum==4){
      break;
    }
  } while (nestChoiceNum!=4);
  }

  if (choiceNum == 3) { //delete sub menu
    do{ //do while loop for sub menu for deleting students
    printf("If you would like to delete a student at the beginning of the list, please enter 1.\n");
    printf("If you would like the delete a student in the middle of the list, please enter 2. \n");
    printf("If you would like to delete a student at the end of the list, please enter 3.\n");
    printf("If you would like to stop deleting students, please enter 4. \n");
    printf("Please enter an option: ");
    scanf("%i", &nestChoiceNum);
    if (nestChoiceNum==1){
      deleteFront(&list);
      break;
    }
    if (nestChoiceNum==2){
      deleteMiddle(&list);
      break;
    }
    if (nestChoiceNum==3){
      deleteEnd(&list);
      break;
    }
    if (nestChoiceNum==4){
      break;
    }
  } while (nestChoiceNum!=4);
  }

  if (choiceNum == 4) { //traverse. Prompt the user to input the major they want to search for
    char major[100];
    printf("Enter the major you want to search for with the words separated with an underscore: ");
    scanf("%s", major);
    traverse(&list,major);   //Call the traverse function with the user's input as the second argument
  }

  if (choiceNum == 5) { //index search. Prompt user to input the index they want to search for
    int index;
      printf("Enter the index position to search for: ");
      scanf("%d", &index);
      lookUpByIndex(&list, index); //call the index lookup function with user's input as the second argument
  }

  if (choiceNum == 6) {
    struct student *currentNode = list.start;

    while (currentNode != NULL) {
      printNode(currentNode);
      currentNode = currentNode->next;
    }
  }

} while (choiceNum != 7);

printf("Thank you for using the program. Have a great day!\n");

return 0;
}


/*Sources:
https://www.youtube.com/watch?v=uBZHMkpsTfg
https://www.youtube.com/watch?v=RYk8qSBbmQc
https://www.youtube.com/watch?v=fj6L8Zz1jOw
https://www.youtube.com/watch?v=zK-qTBWozcY
https://www.youtube.com/watch?v=29OANTQ826Y
https://www.programiz.com/dsa/linked-list
https://www.edureka.co/blog/linked-list-in-c/
https://www.geeksforgeeks.org/what-is-linked-list/
https://www.tutorialspoint.com/data_structures_algorithms/linked_list_program_in_c.htm
https://www.geeksforgeeks.org/search-an-element-in-a-linked-list-iterative-and-recursive/
https://www.prepbytes.com/blog/linked-list/insert-a-node-into-the-middle-of-the-linked-list/
https://www.w3resource.com/c-programming-exercises/linked_list/c-linked_list-exercise-6.php
https://www.geeksforgeeks.org/remove-last-node-of-the-linked-list/
https://www.geeksforgeeks.org/student-record-management-system-using-linked-list/
ChatGPT, personal communication 2023

*/
