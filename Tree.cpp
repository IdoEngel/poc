#include "Tree.h"
#include <iostream>
#include <string>

#include <iostream>

Tree::Tree() {
	this->_left = nullptr;
	this->_right = nullptr;
	this->_value = nullptr;
}

Tree::Tree(Token* token) {
	this->_left = nullptr;
	this->_right = nullptr;
	this->_value = token;
}

Tree::~Tree() {
	delete _left;
	_left = nullptr;
	delete _right;
	_right = nullptr;
	delete _value;
	_value = nullptr;
}

void Tree::insert(std::vector<Token>& iden, Token oper) {
	auto* lasts = this->_left;
	if (this->_left == nullptr) {
		Token* terminator = new Token();
		terminator->type = TokenType::END;

		auto startToken = new Token();
		startToken->type = TokenType::START;


		this->_value = startToken;
		this->_left = new Tree(new Token(oper));
		this->_left->_left = new Tree(new Token(iden[0]));
		this->_left->_right = new Tree(new Token(iden[1]));
		this->_right = new Tree(terminator);
	}
	else {
		this->_left = new Tree(new Token(oper));
		this->_left->_right = new Tree(new Token(iden[1]));
		this->_left->_left = lasts;
	}
}

Token* Tree::getValue() const {
	return this->_value;
}

void Tree::printTreeJson(std::ostream& os, const Tree* node, int indent) {
	std::string pad(indent * 3, ' '); 

	if (!node) {
		os << "null";
		return;
	}

	os << "{\n";
	os << pad << "   \"token_type\": \"" << tokenTypeName(node->_value->type) << "\",\n";
	os << pad << "   \"pos\": " << node->_value->pos << ",\n";

	os << pad << "   \"left\": ";
	printTreeJson(os, node->_left, indent + 1);
	os << ",\n";

	os << pad << "   \"right\": ";
	printTreeJson(os, node->_right, indent + 1);
	os << "\n";

	os << pad << "}";
}


std::ostream& operator<<(std::ostream& os, const Tree& tree) {
	Tree::printTreeJson(os, &tree, 0);
	return os;
}

size_t Tree::nodeCounter(Tree* root) {
	if (root == nullptr) {
		return 0;
	}

	size_t l = Tree::nodeCounter(root->_left);
	size_t r = Tree::nodeCounter(root->_right);

	return 1 + l + r;
}

void Tree::toVector(Tree* root, std::vector<Tree*>& insert) {
	if (root == nullptr) {
		return;
	}

	Tree::toVector(root->_left, insert);
	insert.push_back(root);
	Tree::toVector(root->_right, insert);
}

