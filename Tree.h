#pragma once
#pragma optimize("", off)
#include <vector>
#include <algorithm>
#include "LexicalAnalizer.h"
#include "ContextFreeGrammar.h"

class Tree
{
public:
	Tree();
	Tree(Token* token);
	Tree(const Tree&) = delete;

	~Tree();


	void insert(std::vector<Token>&, Token oper);

	Token* getValue() const;

	static void printTreeJson(std::ostream& os, const Tree* node, int indent = 0);

	friend std::ostream& operator<<(std::ostream& os, const Tree& tree);

	static size_t nodeCounter(Tree* root);

	static void toVector(Tree* root, std::vector<Tree*>& insert);

protected:
	Token* _value;
	Tree* _left;
	Tree* _right;
};

