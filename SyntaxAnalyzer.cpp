#include "SyntaxAnalyzer.h"
#include <iostream>

SyntaxAnalyzer::SyntaxAnalyzer(std::vector<Token>& tokens) 
: _cfg(tokens) {
	//this->_tree = Tree((_cfg.getStart()));
	this->_tokens = tokens;
}


std::shared_ptr<Tree> SyntaxAnalyzer::getFinalTree() const {
	return this->_tree;
}

std::string SyntaxAnalyzer::buildTree() {
	Token* start = this->_cfg.getStart();
	this->_tree = std::make_shared<Tree>(start);

	std::string err = "";

	if (start == nullptr) {
		return "Unable to start operation, no starting symbol exists (" + std::string(tokenTypeName(TokenType::OP)) + ")";
	}
	int totalLen = 0;
	for (totalLen = 0; totalLen < this->_tokens.size()-1; totalLen += 2) {
		std::pair<std::vector<Token>, Token> res = this->_cfg.getChildren(*start, totalLen);
		
		err = this->_cfg.getLastError();

		if (err != "") {
			return err;
		}
		_tree->insert(res.first, res.second);
	}
	return "";
}
