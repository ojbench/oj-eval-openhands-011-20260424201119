#ifndef SJTU_PRIORITY_QUEUE_HPP
#define SJTU_PRIORITY_QUEUE_HPP

#include <cstddef>
#include <functional>
#include "exceptions.hpp"

namespace sjtu {
/**
 * @brief a container like std::priority_queue which is a heap internal.
 * **Exception Safety**: The `Compare` operation might throw exceptions for certain data.
 * In such cases, any ongoing operation should be terminated, and the priority queue should be restored to its original state before the operation began.
 */
template<typename T, class Compare = std::less<T>>
class priority_queue {
private:
	struct Node {
		T value;
		Node *left;
		Node *right;
		int npl;
		
		Node(const T &val) : value(val), left(nullptr), right(nullptr), npl(0) {}
	};
	
	Node *root;
	size_t count;
	Compare cmp;
	
	Node* copy_tree(Node *node) {
		if (!node) return nullptr;
		Node *new_node = new Node(node->value);
		new_node->npl = node->npl;
		try {
			new_node->left = copy_tree(node->left);
			try {
				new_node->right = copy_tree(node->right);
			} catch (...) {
				delete_tree(new_node->left);
				throw;
			}
		} catch (...) {
			delete new_node;
			throw;
		}
		return new_node;
	}
	
	void delete_tree(Node *node) {
		if (!node) return;
		delete_tree(node->left);
		delete_tree(node->right);
		delete node;
	}
	
	Node* merge_nodes(Node *h1, Node *h2) {
		if (!h1) return h2;
		if (!h2) return h1;
		
		if (cmp(h1->value, h2->value)) {
			Node *temp = h1;
			h1 = h2;
			h2 = temp;
		}
		
		h1->right = merge_nodes(h1->right, h2);
		
		if (!h1->left || (h1->right && h1->left->npl < h1->right->npl)) {
			Node *temp = h1->left;
			h1->left = h1->right;
			h1->right = temp;
		}
		
		h1->npl = (h1->right ? h1->right->npl + 1 : 0);
		return h1;
	}

public:
	/**
	 * @brief default constructor
	 */
	priority_queue() : root(nullptr), count(0) {}

	/**
	 * @brief copy constructor
	 * @param other the priority_queue to be copied
	 */
	priority_queue(const priority_queue &other) : root(nullptr), count(other.count), cmp(other.cmp) {
		if (other.root) {
			root = copy_tree(other.root);
		}
	}

	/**
	 * @brief deconstructor
	 */
	~priority_queue() {
		delete_tree(root);
	}

	/**
	 * @brief Assignment operator
	 * @param other the priority_queue to be assigned from
	 * @return a reference to this priority_queue after assignment
	 */
	priority_queue &operator=(const priority_queue &other) {
		if (this == &other) return *this;
		
		Node *new_root = nullptr;
		if (other.root) {
			new_root = copy_tree(other.root);
		}
		
		delete_tree(root);
		root = new_root;
		count = other.count;
		cmp = other.cmp;
		
		return *this;
	}

	/**
	 * @brief get the top element of the priority queue.
	 * @return a reference of the top element.
	 * @throws container_is_empty if empty() returns true
	 */
	const T & top() const {
		if (!root) throw container_is_empty();
		return root->value;
	}

	/**
	 * @brief push new element to the priority queue.
	 * @param e the element to be pushed
	 */
	void push(const T &e) {
		Node *new_node = new Node(e);
		
		try {
			root = merge_nodes(root, new_node);
			count++;
		} catch (...) {
			delete new_node;
			throw runtime_error();
		}
	}

	/**
	 * @brief delete the top element from the priority queue.
	 * @throws container_is_empty if empty() returns true
	 */
	void pop() {
		if (!root) throw container_is_empty();
		
		Node *old_root = root;
		Node *left_child = root->left;
		Node *right_child = root->right;
		
		try {
			root = merge_nodes(left_child, right_child);
			delete old_root;
			count--;
		} catch (...) {
			root = old_root;
			throw runtime_error();
		}
	}

	/**
	 * @brief return the number of elements in the priority queue.
	 * @return the number of elements.
	 */
	size_t size() const {
		return count;
	}

	/**
	 * @brief check if the container is empty.
	 * @return true if it is empty, false otherwise.
	 */
	bool empty() const {
		return count == 0;
	}

	/**
	 * @brief merge another priority_queue into this one.
	 * The other priority_queue will be cleared after merging.
	 * The complexity is at most O(logn).
	 * @param other the priority_queue to be merged.
	 */
	void merge(priority_queue &other) {
		if (this == &other) return;
		
		Node *old_root = root;
		Node *old_other_root = other.root;
		size_t old_count = count;
		size_t old_other_count = other.count;
		
		try {
			root = merge_nodes(root, other.root);
			other.root = nullptr;
			count += other.count;
			other.count = 0;
		} catch (...) {
			root = old_root;
			other.root = old_other_root;
			count = old_count;
			other.count = old_other_count;
			throw runtime_error();
		}
	}
};

}

#endif