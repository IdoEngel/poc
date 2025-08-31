#pragma once
#include <vector>
#include <optional>
#include <string>
#include <memory>

#include "LexicalAnalizer.h"
#include "Tree.h"
#include "ContextFreeGrammar.h"

class SyntaxAnalyzer final
{
public:
	/**
	* @brief c'tor
	* @param tokens the vector of tokens from the LexicalAnalyzer
	*/
	SyntaxAnalyzer(std::vector<Token>& tokens);

	/**
	* @brief build the tree and return errors
	* @return all the errors occurred while analyzing
	*/
	std::string buildTree();

	std::shared_ptr<Tree> getFinalTree() const;
private:
	std::vector<Token> _tokens;
	std::shared_ptr<Tree> _tree;
	ContextFreeGrammar _cfg;
};

