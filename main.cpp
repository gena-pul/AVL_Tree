#include <iostream>
#include <queue>
using namespace std;

int max(int a, int b){
  return (a > b) ? a : b;
}

struct AVLNode{
   int key;
   int height;
   AVLNode* left;
   AVLNode* right;

   AVLNode(int k){
   key = k;
   height = 1;
   left = nullptr;
   right = nullptr;
  }
};

int height(AVLNode* n){
  return n ? n->height : 0;
}

int getBalance(AVLNode* n) {
  return n ? height(n->left) - height(n->right) : 0;
}

void updateHeight(AVLNode* n) {
   if (n) {
      n->height = 1 + max(height(n->left), height(n->right));
   }
}
AVLNode* rotateRight(AVLNode* y) {
     AVLNode* x = y->left;
     AVLNode* T2 = x->right;

     x->right = y;
     y->left = T2;

     updateHeight(y);
     updateHeight(x);

     return x;
}

AVLNode* rotateLeft(AVLNode* x) {
     AVLNode* y = x->right;
     AVLNode* T2 = y->left;

    y->left = x;
    x->right = T2;

    updateHeight(y);
    updateHeight(x);

    return y;
}

AVLNode* insert(AVLNode* node, int key) {
     if (node) {
	return new AVLNode(key);
      }

    if (key < node->key){
	node->left = insert(node->left, key);
     } else if (key > node->key) {
	 node->right = insert(node->right, key);
     } else {
	return node;
     }

     updateHeight(node);

     int balance = getBalance(node);

     if (balance > 1 && key < node->left->key) {
        return rotateRight(node);
     }
     if (balance < -1 && key < node->right->key) {
        return rotateLeft(node);
     }
     if (balance > 1 && key < node->left->key) {
        node->left = rotateLeft(node->left);
	return rotateRight(node);
     }
     if (balance < -1 && key < node->right->key) {
        node->right = rotateRight(node->right);
        return rotateRight(node);
     }

     return node;
}

AVLNode* minValueNode(AVLNode* node) {
    AVLNode* current = node;
    while (current->left) {
       current = current->left;
    }
    return current;
}

AVLNode* deleteNode(AVLNode* node, int key) {
   if (!node) {
      return node;
   }

  if (key < node->key) {
      node->left = deleteNode (node->left, key);
  } else if (key > node->key) {
      node->right = deleteNode (node->right, key);
  } else {
      if (!node->left || node->right) {
	 AVLNode* temp = node->left ? node->left : node->right;
	 if (!temp) {
	    temp = node;
	    node = NULL;
         } else {
	    *node = *temp; 
	}
	delete temp;
      } else {
	AVLNode* temp = minValueNode(node->right);
	node->key = temp->key;
	node->right = deleteNode(node->right, temp->key);
      }
  }

  if (!node) {
     return node;
    }

  updateHeight(node);

  int balance = getBalance(node);

  if (balance > 1 && getBalance(node->left) >= 0) {
     return rotateRight(node);
   }

  if (balance > 1 && getBalance(node->left) < 0) {
     node->left = rotateLeft(node->left);
     return rotateRight(node);
   }

  if (balance < -1 && getBalance(node->right) <= 0) {
     return rotateLeft(node);
   }

  if (balance < -1 && getBalance(node->right) > 0) {
     node->right = rotateRight(node->right);
     return rotateLeft(node);
   }

   return node;
}

void inorder(AVLNode* node) {
   if (node) {
       inorder(node->left);
       cout << "Inorder: " << " ";
       inorder(node->right);
    }
}

void preorder(AVLNode* node) {
   if (node) {
       cout << node->key << " ";
       preorder(node->left);
       preorder(node->right);
    }
}

void postorder(AVLNode* node) {
   if (node) {
       postorder(node->left);
       postorder(node->right);
       cout << node->key << " ";
   }
}

void levelorder(AVLNode* root) {
   if (!root) {
      return;
    }

    queue<AVLNode*> q;
    q.push(root);

    while (!q.empty()) {
        AVLNode* current = q.front();
	q.pop();

	cout << current->key << " ";

	if (current->left) {
	   q.push(current->left);
	}
	if (current->right) {
	   q.push(current->right);
	}
    }
}

bool search(AVLNode* node, int key) {
   if (!node) {
      return false;
   }
   if (key == node->key) {
      return true;
   }
   if (key < node->key) {
      return search(node->left, key);
   }
   return search(node->right, key);
}

void displayInorder(AVLNode* root) {
   cout << "Inorder: ";
   inorder(root);
   cout << endl;
}

void displayPreorder(AVLNode* root) {
   cout << "Preorder: ";
   preorder(root);
   cout << endl;
}

void displayPostorder(AVLNode* root) {
   cout << "Postorder: ";
   postorder(root);
   cout << endl;
}

void displayLevelorder(AVLNode* root) {
   cout << "Level-order: ";
   levelorder(root);
   cout << endl;
}

int main() {
   AVLNode* root = NULL;

   root = insert(root, 10);
   root = insert(root, 20);
   root = insert(root, 30);
   root = insert(root, 40);
   root = insert(root, 50);
   root = insert(root, 25);

   cout << "After insertions: " << endl;
   displayInorder(root);
   displayPreorder(root);
   displayPostorder(root);
   displayLevelorder(root);
   cout << "Height: " << height(root) << endl;

   cout << "\nSearch 25: " << (search(root, 25) ? "Found" : "Not Found") << endl;
   cout << "Search 35: " << (search(root, 35) ? "Found" : "Not Found") << endl;

   root = deleteNode(root, 40);
   cout << "\nAfter deleteing 40: " << endl;
   displayInorder(root);
   displayPreorder(root);
   displayPostorder(root);
   displayLevelorder(root);
   cout << "Height: " << height(root) << endl;

   return 0;
}
