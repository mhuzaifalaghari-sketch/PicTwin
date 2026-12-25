#ifndef DAS_H
#define DAS_H

#include <string>
#include <filesystem>
#include <vector>



struct Node {
	std::string path = "_";
	std::string modifiedTime = "_";
	std::string hash = " ";
	Node* next = nullptr;
};
class HashMap {
private:
	static const int TABLE_SIZE = 1024;
	Node* buckets[TABLE_SIZE];

	int hashFunc(const std::string& path) const;

public:
	HashMap();
	~HashMap();

	void insert(const std::string& path, const std::string& modTime, const std::string& hash);
	Node* find(const std::string& path, const std::string& modTime) const;
};

class linkedlist {
public:
	int size = 0;
	Node* head;
	Node* tail;
	linkedlist();
	~linkedlist();
	void toarray(std::string arr[],std::string modTime[]);
	void Insertback(std::string path,std::string modTime);
	void traverseback();
	void forbk(uint64_t arr[],HashMap& M);

};





class queue {
public:
	Node* front;
	Node* rear;
	queue();
	~queue();
	void enqueue(std::string path,std::string modTime);
	Node dequeue();
};



struct BKNode {
	uint64_t hash;
	std::string path; 
	BKNode* firstChild;    
	BKNode* nextSibling;   
	int edgeDist;           

	BKNode(uint64_t h, const std::string& p, int dist = 0) {
		hash = h; 
		path = p; 
		firstChild = nullptr; 
		nextSibling = nullptr; 
		edgeDist = dist;
		
	}
};
struct BKMatch {
	uint64_t hash;
	std::string querrypath;
	std::string Path;
	int distance;
};
class bk_tree {

public:

	BKNode* root;

	static int hammingDistance(uint64_t a, uint64_t b);
	static uint64_t parseBinary64(const std::string& bin64);

	void clear(BKNode* node);
	BKNode* findChild(BKNode* node, int dist) const;
	void insertNode(BKNode*& node, uint64_t hash, const std::string& path);
	void searchNode(BKNode* node, uint64_t queryHash, int threshold,
	BKMatch* outMatches, int& outCount, std::string querypath) const;
	bk_tree();
	~bk_tree();

	bk_tree(const bk_tree&) = delete;
	bk_tree& operator=(const bk_tree&) = delete;

	void insert(uint64_t hash, const std::string& path = "");



	int search(uint64_t queryHash, int threshold, BKMatch* outMatches, int maxMatches,std::string querypath) const;
	
};
class Stack {
private:
	int arr[1000];
	int top;

public:
	Stack();

	void push(int value);
	void pop();
	int peek();
	bool isEmpty();
	bool isFull();
	void display();
};

class Graph {
private:
	int vertices;
	std::vector<int>* adj;

public:
	Graph(int v);
	~Graph();
	Graph(const Graph&) = delete;
	Graph& operator=(const Graph&) = delete;

	void addEdge(int u, int v);
	void display();
	void BFS(int start);
	void DFS(int start);
	int components(int label[]);
};


class BST {
private:
	struct Node {
		long long key;
		int id;
		Node* left;
		Node* right;

		Node(long long k, int i);
	};

	Node* root;

	Node* insert(Node* node, long long key, int id);
	bool search(Node* node, long long key);
	Node* deleteNode(Node* node, long long key, int id);
	Node* findMin(Node* node);
	void destroy(Node* node);
	void collect(Node* node, int ids[], int& n);

	void inorder(Node* node);
	void preorder(Node* node);
	void postorder(Node* node);

public:
	BST();
	~BST();
	BST(const BST&) = delete;
	BST& operator=(const BST&) = delete;

	void insert(long long key, int id);
	bool search(long long key);
	void remove(long long key, int id);
	void collectAscending(int ids[], int& n);

	void inorder();
	void preorder();
	void postorder();
};


#endif
