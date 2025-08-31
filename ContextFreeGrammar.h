#pragma once
#include <string>
#include <sstream>
#include <vector>
#include <algorithm>
#include <array>
#include <set>
#include "LexicalAnalizer.h"

class ContextFreeGrammar
{
public:
	/**
	* @brief c'tor
	* @param tokens all the tokens from lexical analyzer
	*/
	ContextFreeGrammar(std::vector<Token>& tokens);

	/**
	* @brief returns the start token of the  grammar
	* @returns IToken ptr
	*/
	Token* getStart();

	/**
	* gets the children of the curr token
	* @param curr the curr token to search for its children
	* @param startFromIndex the start index for the searching
	* @returns vector of ITokens, can be more then one child token
	*/
	std::pair<std::vector<Token>, Token> getChildren(Token curr, int startFromIndex);

	/**
	* @brief gets the last error occurred on the context-free machine
	* @returns string of the error
	*/
	std::string getLastError();

	/**
	* @brief gets the last number of tokens collected by 'getChildren()' func
	* @returns the number of tokens collected
	*/
	int numOfTokensCollected() const;
private:

	std::vector<Token> _tokens;
	const TokenType START = TokenType::OP;
	std::stringstream _lastError;
	int _tokensFromListCollected = 0;
};

