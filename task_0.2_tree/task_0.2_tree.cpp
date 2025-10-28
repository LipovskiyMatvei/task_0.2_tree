using namespace std;
#include <fstream>
#include <iostream>
#include <string>

struct Node {

	int key;

	Node* left;
	Node* right;

};


Node* create(int value) {

	Node* newNode = new Node;

	newNode->key = value;
	newNode->left = nullptr;
	newNode->right = nullptr;


	return newNode;
}

void insert(Node* root, int value) {
	Node* current = root;

	while (true) {
		if (value < current->key) {

			if (current->left == nullptr) {
				current->left = create(value);
				break;
			}

			else  current = current->left;

		}


		else if (value > current->key) {

			if (current->right == nullptr) {
				current->right = create(value);
				break;
			}
			else  current = current->right;

		}

		else break;


	}


}

void PreOrderTraversal(Node* root, ofstream& out) {

	if (root != nullptr) {
		out << root->key << endl;
		PreOrderTraversal(root->left, out);
		PreOrderTraversal(root->right, out);
	}




}


Node* SearchRecursively(Node* root, int value) {
	if (root == nullptr || root->key == value) return root;
	else if (value < root->key) {

		return SearchRecursively(root->left, value);


	}
	else if (value > root->key) return SearchRecursively(root->right, value);


}

Node* findMin(Node* root) {
	while (root->left != nullptr) {
		root = root->left;
	}
	return root;
}

void deleteNode(Node*& root, int value) {


	if (root == nullptr) return;

	if (value < root->key) return deleteNode(root->left, value);

	else if (value > root->key) return deleteNode(root->right, value);

	else {


		// Case 1
		if (root->left == nullptr && root->right == nullptr) {

			delete root;
			root = nullptr;
		}
		else if (root->right != nullptr && root->left == nullptr) {
			Node* temp = root->right;
			delete root;
			root = temp;
		}
		else if (root->right == nullptr && root->left != nullptr) {
			Node* temp = root->left;
			delete root;
			root = temp;
		}
		// Case3

		else {
			Node* minNode = findMin(root->right);


			root->key = minNode->key;

			deleteNode(root->right, minNode->key);

		}
	}
}




int main() {





	ifstream in;
	ofstream out;

	string line;

	in.open("input.txt");
	out.open("output.txt");

	Node* root = nullptr;

	getline(in, line);
	int keyToDelete = stoi(line);

	getline(in, line);

	cout << endl;

	while (getline(in, line)) {

		int value = stoi(line);

		if (root == nullptr) {

			root = create(value);


		}
		else {
			insert(root, value);

		}







	}


	deleteNode(root, keyToDelete);

	PreOrderTraversal(root, out);


	in.close();
	out.close();
}