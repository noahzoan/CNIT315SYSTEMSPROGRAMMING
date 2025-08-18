#include <stdio.h>
#include <stdlib.h>


struct Node {
    int data;
    struct Node* left;
    struct Node* right;
};

struct Node* CreateTree0() {
    return NULL;
}

struct Node* CreateTree1(int data) {
    struct Node* root = (struct Node*) malloc(sizeof(struct Node));
    root->data = data;
    root->left = NULL;
    root->right = NULL;
    return root;
}

void addNodeHelper(struct Node* root, struct Node* newNode) {
    if (newNode->data < root->data) {
        if (root->left == NULL) {
            root->left = newNode;
        } else {
            addNodeHelper(root->left, newNode);
        }
    } else {
        if (root->right == NULL) {
            root->right = newNode;
        } else {
            addNodeHelper(root->right, newNode);
        }
    }
}

struct Node* addNode(struct Node* root, struct Node* newNode) {
    if (root == NULL) {
        return newNode;
    } else {
        addNodeHelper(root, newNode);
        return root;
    }
}

struct Node* addNodeWithValue(struct Node* root, int value) {
    struct Node* newNode = (struct Node*) malloc(sizeof(struct Node));
    newNode->data = value;
    newNode->left = NULL;
    newNode->right = NULL;
    return addNode(root, newNode);
}


void traverseInOrderPrint(struct Node* root) {
    if (root != NULL) {
        traverseInOrderPrint(root->left);
        printf("%d ", root->data);
        traverseInOrderPrint(root->right);
    }
}

void traversePreOrderPrint(struct Node* root) {
    if (root != NULL) {
        printf("%d ", root->data);
        traversePreOrderPrint(root->left);
        traversePreOrderPrint(root->right);
    }
}

void traversePostOrderPrint(struct Node* root) {
  if (root != NULL) {
    traversePostOrderPrint(root->left);
    traversePostOrderPrint(root->right);
    printf("%d ", root->data);
  }
}

struct Node* findMinNode(struct Node* root) {
    while (root->left != NULL) {
        root = root->left;
    }
    return root;
}

struct Node* deleteNode(struct Node* root, int value) {
    if (root == NULL) {
        return NULL;
    } else if (value < root->data) {
        root->left = deleteNode(root->left, value);
    } else if (value > root->data) {
        root->right = deleteNode(root->right, value);
    } else {
        if (root->left == NULL && root->right == NULL) {
            free(root);
            return NULL;
        } else if (root->left == NULL) {
            struct Node* temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            struct Node* temp = root->left;
            free(root);
            return temp;
        } else {
            struct Node* temp = findMinNode(root->right);
            root->data = temp->data;
            root->right = deleteNode(root->right, temp->data);
        }
    }
    return root;
}


int main(){
  struct Node* root = CreateTree0();

  // insert 45
  root = addNodeWithValue(root, 45);

  // insert 10
  root = addNodeWithValue(root, 10);

  // insert 9
  root = addNodeWithValue(root, 9);

  // insert 11
  root = addNodeWithValue(root, 11);

  // traverse in-order
  printf("In-order traversal: ");
  traverseInOrderPrint(root);
  printf("\n");

  // insert 70
  root = addNodeWithValue(root, 70);

  // insert 80
  root = addNodeWithValue(root, 80);

  // insert 7
  root = addNodeWithValue(root, 7);

  // traverse pre-order
  printf("Pre-order traversal: ");
  traversePreOrderPrint(root);
  printf("\n");

  // traverse post-order
  printf("Post-order traversal: ");
  traversePostOrderPrint(root);
  printf("\n");

  // traverse in-order
  printf("In-order traversal: ");
  traverseInOrderPrint(root);
  printf("\n");

  // delete 7
  root = deleteNode(root, 7);

  // delete 10
  root = deleteNode(root, 10);

  // traverse in-order
  printf("In-order traversal: ");
  traverseInOrderPrint(root);
  printf("\n");

  // insert 100
  root = addNodeWithValue(root, 100);

  // delete 101 (not in the tree)
  root = deleteNode(root, 101);

  return 0;






}
