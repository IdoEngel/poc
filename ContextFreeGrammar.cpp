#include "ContextFreeGrammar.h"

ContextFreeGrammar::ContextFreeGrammar(std::vector<Token>& tokens) {
	this->_tokens = tokens;
	this->_lastError = std::stringstream("");
}

std::pair<std::vector<Token>, Token> ContextFreeGrammar::getChildren(Token curr, int startFromIndex) {
	/**
	* TokenType::OPERATOR => TokenType::IDENTIFIER, TokenType::SIGN, TokenType::IDENTIFIER, TokenType::SIGN
	*/
	std::vector<Token> tokensRet;
	Token ope;

	int lenOfExpression = 0;

	//gets the token types needed
	if (curr.type == TokenType::OP) {
		lenOfExpression = 2;
	}

	this->_tokensFromListCollected = 0;
	int tokensCollected = 0;
	//start the loop, looking from the index param and with start empty - none 
	TokenType typeBefore = TokenType::START;
	int i = 0;
	for (i = startFromIndex;
		 tokensCollected < 2 && i < this->_tokens.size();
		i++) {
		this->_tokensFromListCollected++;

		TokenType currType = this->_tokens.at(i).type;
		switch (typeBefore)
		{
		case TokenType::START:
			if (currType == TokenType::INT) {
				if (currType != curr.type) {
					tokensRet.push_back(this->_tokens.at(i));
					tokensCollected++;
				}

				typeBefore = currType;
			}
			else {
				this->_lastError << "Start of expression must be "
					<< tokenTypeName(TokenType::INT) << std::endl;
				typeBefore = TokenType::INT;
			}

			if (i+1 == this->_tokens.size() && tokensCollected != 2) {
				this->_lastError << "Unexpected end of expression, expected " <<
					tokenTypeName(TokenType::INT) <<
					", got end of expression" << std::endl;
			}
			
			break;
		case TokenType::INT:
			//if the next is operator or 
			if (currType == TokenType::OP) {
				if (currType != curr.type) {
					tokensRet.push_back(this->_tokens.at(i));
					tokensCollected++;
				}
				ope = _tokens.at(i);
				
				typeBefore = currType;
			}
			else {
				this->_lastError << "ON column " << _tokens[i].pos <<
					" - a " << tokenTypeName(TokenType::OP) << " should take place, instead of " <<
					tokenTypeName(currType) << std::endl;
				typeBefore = TokenType::OP;
			}

			//if the next wanted token is not the end AND got to end of expression
			if (i+1 == this->_tokens.size() && tokensCollected != 2) {
				this->_lastError << "Unexpected end of expression, expected " <<
					tokenTypeName(TokenType::INT) << ", got end of expression" << std::endl;
			}

			break;
		case TokenType::OP:
			if (currType == TokenType::INT) {
				if (currType != curr.type) {
					tokensRet.push_back(this->_tokens.at(i));
					tokensCollected++;
				}

				typeBefore = currType;
			}
			else {
				this->_lastError << "On column " << _tokens[i].pos <<
					" - a " << tokenTypeName(TokenType::INT) << " should take place, instead of " <<
					tokenTypeName(currType) << std::endl;
				typeBefore = TokenType::INT;
			}

			if (i + 1 == this->_tokens.size() && tokensCollected != 2) {
				this->_lastError << "Unexpected end of expression, expected " <<
					tokenTypeName(TokenType::INT) <<
					", got end of expression" << std::endl;
			}
			break;
		}
	}

	return { tokensRet, ope };
}

Token* ContextFreeGrammar::getStart() {
	Token* ret = nullptr;

	int i = 0;
	for (i = 0; i < this->_tokens.size(); i++) {
		if (this->_tokens.at(i).type== START &&
			ret == nullptr) {
			ret = &this->_tokens[i];
		}
	}
	return ret;
}

std::string ContextFreeGrammar::getLastError() {
	std::string ret = this->_lastError.str();
	this->_lastError.clear();
	return ret;
}

int ContextFreeGrammar::numOfTokensCollected() const {
	return this->_tokensFromListCollected;
}
