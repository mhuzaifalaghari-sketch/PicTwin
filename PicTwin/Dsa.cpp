#include "Dsa.h"
#include <stdint.h>
#include <qDebug>
#include <iostream>


using namespace std;
linkedlist::linkedlist() {
	head = nullptr;
	tail = nullptr;
}
void linkedlist::Insertback(std::string path,std::string modTime) {
	Node* newnode = new Node;
	newnode->path = path;
	newnode->modifiedTime = modTime;
	if (head == nullptr) {
		size++;
		newnode->next = head;
		tail = head = newnode;
		return;
	}
	tail->next = newnode;
	tail = newnode;
	size++;
}
linkedlist::~linkedlist() {
	Node* temp = head;
	Node* next = nullptr;
	while (temp != tail) {
		next = temp->next;
		delete temp;
		temp = next;
	}
	delete tail;
}

void linkedlist:: toarray(std::string arr[],std::string modTime[]) {
	Node* temp = head;
	int i = 0;
	while (temp != nullptr) {
		modTime[i] = temp->modifiedTime;
		arr[i] = temp->path;
		temp = temp->next;
		i++;
	}
}
void linkedlist::forbk(uint64_t array[], HashMap& M) {
	Node* temp = head;
	int i = 0;

	while (temp != nullptr) {
		Node* X = M.find(temp->path, temp->modifiedTime);
		uint64_t value = 0;
		if (X != nullptr) {
				value = (uint64_t)stoull(X->hash, NULL, 2);

		}
		array[i] = value;
		temp = temp->next;
		i++;
	}
}
//void linkedlist::traverseback() {
//	Node* temp = head;
//	while (temp != nullptr) {
//
//	}
//}


queue::queue() {
	front = nullptr;
	rear = nullptr;
}
void queue::enqueue(std::string path,std::string modTime) {
	Node* newnode = new Node;
	newnode->path = path;
	newnode->modifiedTime = modTime;
	if (front == nullptr) {
		newnode->next = front;
		rear = front = newnode;
		return;
	}
	rear->next = newnode;
	rear = newnode;
}
Node queue::dequeue() {
	if (front == nullptr) {
		return {"N","N"};
	}
	Node* temp = front;
	string path = temp->path;
	string modTime = temp->modifiedTime;
	front = front->next;
	
	delete temp;
	
	return {path, modTime};

}
queue::~queue() {
	if (!front) {
		return;
	}
	Node* temp = front;
	Node* next = nullptr;
	while (temp != rear) {
		next = temp->next;
		delete temp;
		temp = next;
	}
	delete rear;
}

static std::string normalizeSlashes(const std::string& path) {
	

	if (path.empty() || path.size() > (1u << 20)) {
		return {};
	}
	std::string out = path;
	for (size_t i = 0; i < out.size(); ++i) {
		if (out[i] == '\\') {
			out[i] = '/';
		}
	}
	return out;
}

int HashMap::hashFunc(const std::string& path) const {
	std::string norm = normalizeSlashes(path);
	unsigned long long h = 5381;
	for (size_t i = 0; i < norm.size(); ++i) {
		h = ((h << 5) + h) + static_cast<unsigned char>(norm[i]);
	}
	return static_cast<int>(h % TABLE_SIZE);
}
HashMap::HashMap() {
	for (int i = 0; i < TABLE_SIZE; ++i) {
		buckets[i] = nullptr;
	}
}

HashMap::~HashMap() {
	for (int i = 0; i < TABLE_SIZE; ++i) {
		Node* curr = buckets[i];
		while (curr != nullptr) {
			Node* nextNode = curr->next;
			delete curr;
			curr = nextNode;
		}
	}
}

void HashMap::insert(const std::string& path, const std::string& modTime, const std::string& hash) {
	std::string normPath = normalizeSlashes(path);
	int idx = hashFunc(normPath);
	Node* curr = buckets[idx];

	while (curr != nullptr) {
		if (normalizeSlashes(curr->path) == normPath) {
			curr->modifiedTime = modTime;
			curr->hash = hash;
			return;
		}
		curr = curr->next;
	}

	Node* node = new Node;
	node->path = normPath;
	node->modifiedTime = modTime;
	node->hash = hash;
	node->next = buckets[idx];
	buckets[idx] = node;
}


Node* HashMap::find(const std::string& path, const std::string& modTime) const {
	std::string normPath = normalizeSlashes(path);
	int idx = hashFunc(normPath);
	Node* curr = buckets[idx];
	while (curr != nullptr) {
		if (normalizeSlashes(curr->path) == normPath && curr->modifiedTime == modTime) {
			return curr;
		}
		curr = curr->next;
	}
	return nullptr;
}




bk_tree::bk_tree() : root(nullptr) {}

bk_tree::~bk_tree() {
	if (!root) return;
	clear(root->firstChild);
	clear(root->nextSibling);
	delete root;
	root = nullptr;
}

void bk_tree::clear(BKNode* node) {
	if (!node) return;
	clear(node->firstChild);
	clear(node->nextSibling);
	delete node;
}

int bk_tree::hammingDistance(uint64_t a, uint64_t b) {
	uint64_t x = a ^ b;
	int dist = 0;
	while (x != 0) {
		x &= (x - 1); 
		++dist;
	}
	return dist;
}



BKNode* bk_tree::findChild(BKNode* node, int dist) const {
	BKNode* child = node->firstChild;
	while (child != nullptr) {
		if (child->edgeDist == dist) {
			return child;
		}
		child = child->nextSibling;
	}
	return nullptr;
}

void bk_tree::insertNode(BKNode*& node, uint64_t hash, const std::string& path) {
	if (node == nullptr) {
		node = new BKNode(hash, path, 0);
		return;
	}

	int dist = hammingDistance(node->hash, hash);

	BKNode* child = findChild(node, dist);
	if (child != nullptr) {
		insertNode(child, hash, path);
	}
	else {
		BKNode* newChild = new BKNode(hash, path, dist);
		newChild->nextSibling = node->firstChild;
		node->firstChild = newChild;
	}
}

void bk_tree::insert(uint64_t hash, const std::string& path) {
	insertNode(root, hash, path);
}


void bk_tree::searchNode(BKNode* node, uint64_t queryHash, int threshold, BKMatch* outMatches, int& outCount, std::string querypath) const {
	if (node == nullptr) return;

	int dist = hammingDistance(node->hash, queryHash);
	if (dist <= threshold) {
		outMatches[outCount++] = { node->hash, querypath, node->path, dist };
	}

	int minDist = dist - threshold;
	int maxDist = dist + threshold;

	BKNode* child = node->firstChild;
	while (child != nullptr) {
		if (child->edgeDist >= minDist && child->edgeDist <= maxDist) {
			searchNode(child, queryHash, threshold, outMatches, outCount, querypath);
		}
		child = child->nextSibling;
	}
}

int bk_tree::search(uint64_t queryHash, int threshold, BKMatch* outMatches, int maxMatches, std::string querypath) const {
	int count = 0;
	searchNode(root, queryHash, threshold, outMatches, count, querypath);
	return count;
}


Stack::Stack() {
	top = -1;
}

void Stack::push(int value) {
	if (isFull()) {
		return;
	}

	top++;
	arr[top] = value;
}

void Stack::pop() {
	if (isEmpty()) {
		return;
	}

	top--;
}


int Stack::peek() {
	if (isEmpty()) {

		return -1;
	}

	return arr[top];
}


bool Stack::isEmpty() {
	return top == -1;
}


bool Stack::isFull() {
	return top == 999;
}

void Stack::display() {
	if (isEmpty()) {
		cout << "Stack is empty!" << endl;
		return;
	}

	for (int i = top; i >= 0; i--) {
		cout << arr[i] << endl;
	}
}

Graph::Graph(int v) {
	vertices = v;
	adj = new vector<int>[vertices];
}


void Graph::addEdge(int u, int v) {

	if (u < 0 || u >= vertices || v < 0 || v >= vertices) {
		cout << "Invalid vertex!" << endl;
		return;
	}

	adj[u].push_back(v);
	adj[v].push_back(u);
}

void Graph::display() {

	for (int i = 0; i < vertices; i++) {

		cout << i << " -> ";

		for (int neighbor : adj[i]) {
			cout << neighbor << " ";
		}

		cout << endl;
	}
}


void Graph::BFS(int start) {

	if (start < 0 || start >= vertices) {
		cout << "Invalid starting vertex!" << endl;
		return;
	}

	vector<bool> visited(vertices, false);
	int* q = new int[vertices];
	int front = 0;
	int rear = -1;

	visited[start] = true;

	rear++;
	q[rear] = start;

	while (front <= rear) {

		int current = q[front];
		front++;

		cout << current << " ";

		for (int neighbor : adj[current]) {

			if (!visited[neighbor]) {

				visited[neighbor] = true;

				rear++;
				q[rear] = neighbor;
			}
		}
	}

	delete[] q;

	cout << endl;
}
void Graph::DFS(int start) {

	if (start < 0 || start >= vertices) {
		cout << "Invalid starting vertex!" << endl;
		return;
	}

	vector<bool> visited(vertices, false);
	vector<int> st;

	st.push_back(start);

	while (!st.empty()) {

		int current = st.back();
		st.pop_back();

		if (visited[current])
			continue;

		visited[current] = true;

		cout << current << " ";

		for (int i = adj[current].size() - 1; i >= 0; i--) {

			int neighbor = adj[current][i];

			if (!visited[neighbor]) {
				st.push_back(neighbor);
			}
		}
	}

	cout << endl;
}


Graph::~Graph() {
	delete[] adj;
}

int Graph::components(int label[]) {
	for (int i = 0; i < vertices; i++) {
		label[i] = -1;
	}

	int* q = new int[vertices > 0 ? vertices : 1];
	int count = 0;

	for (int s = 0; s < vertices; s++) {
		if (label[s] != -1) continue;

		int front = 0;
		int rear = 0;
		q[rear++] = s;
		label[s] = count;

		while (front < rear) {
			int current = q[front++];
			for (int neighbor : adj[current]) {
				if (label[neighbor] == -1) {
					label[neighbor] = count;
					q[rear++] = neighbor;
				}
			}
		}
		count++;
	}

	delete[] q;
	return count;
}


BST::Node::Node(long long k, int i) {
	key = k;
	id = i;
	left = nullptr;
	right = nullptr;
}

BST::BST() {
	root = nullptr;
}

BST::~BST() {
	destroy(root);
	root = nullptr;
}

void BST::destroy(Node* node) {
	if (node == nullptr) return;
	destroy(node->left);
	destroy(node->right);
	delete node;
}

BST::Node* BST::insert(Node* node, long long key, int id) {
	if (node == nullptr) {
		return new Node(key, id);
	}
	if (key < node->key) {
		node->left = insert(node->left, key, id);
	}
	else {
		node->right = insert(node->right, key, id);
	}
	return node;
}

void BST::insert(long long key, int id) {
	root = insert(root, key, id);
}

bool BST::search(Node* node, long long key) {
	if (node == nullptr) return false;
	if (key == node->key) return true;
	if (key < node->key) return search(node->left, key);
	return search(node->right, key);
}

bool BST::search(long long key) {
	return search(root, key);
}

BST::Node* BST::findMin(Node* node) {
	while (node->left != nullptr) {
		node = node->left;
	}
	return node;
}

BST::Node* BST::deleteNode(Node* node, long long key, int id) {
	if (node == nullptr) return nullptr;

	if (key < node->key) {
		node->left = deleteNode(node->left, key, id);
	}
	else if (key > node->key || id != node->id) {
		node->right = deleteNode(node->right, key, id);
	}
	else {
		if (node->left == nullptr) {
			Node* temp = node->right;
			delete node;
			return temp;
		}
		if (node->right == nullptr) {
			Node* temp = node->left;
			delete node;
			return temp;
		}
		Node* m = findMin(node->right);
		node->key = m->key;
		node->id = m->id;
		node->right = deleteNode(node->right, m->key, m->id);
	}
	return node;
}

void BST::remove(long long key, int id) {
	root = deleteNode(root, key, id);
}

void BST::collect(Node* node, int ids[], int& n) {
	if (node == nullptr) return;
	collect(node->left, ids, n);
	ids[n++] = node->id;
	collect(node->right, ids, n);
}

void BST::collectAscending(int ids[], int& n) {
	n = 0;
	collect(root, ids, n);
}

void BST::inorder(Node* node) {
	if (node == nullptr) return;
	inorder(node->left);
	cout << node->key << ":" << node->id << " ";
	inorder(node->right);
}

void BST::inorder() {
	inorder(root);
	cout << endl;
}

void BST::preorder(Node* node) {
	if (node == nullptr) return;
	cout << node->key << ":" << node->id << " ";
	preorder(node->left);
	preorder(node->right);
}

void BST::preorder() {
	preorder(root);
	cout << endl;
}

void BST::postorder(Node* node) {
	if (node == nullptr) return;
	postorder(node->left);
	postorder(node->right);
	cout << node->key << ":" << node->id << " ";
}

void BST::postorder() {
	postorder(root);
	cout << endl;
}