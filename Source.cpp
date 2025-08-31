#include <iostream>
#include <iomanip>
#include <string>
#include <memory>
#pragma optimize("", off)


#include "SyntaxAnalyzer.h"
#include "LexicalAnalizer.h"
#include "LlvmHandler.h"


static void printTokens(const std::vector<Token>& toks) {
    using std::left;
    using std::setw;
   
    std::cout << "Found " << toks.size() << " token(s):\n";
    std::cout << left
        << setw(5) << "#"
        << setw(12) << "TYPE"
        << setw(14) << "LEXEME"
        << setw(8) << "POS"
        << "DATA\n";
    std::cout << std::string(5 + 12 + 14 + 8 + 20, '-') << "\n";

    for (std::size_t i = 0; i < toks.size(); ++i) {
        const auto& t = toks[i];

        std::cout << left
            << setw(5) << i
            << setw(12) << tokenTypeName(t.type)
            << setw(14) << ("'" + t.lexeme + "'")
            << setw(8) << t.pos;

        switch (t.type) {
        case TokenType::INT:
            std::cout << "value = " << t.val;
            break;
        case TokenType::OP:
            std::cout << "op = '" << t.op << "'";
            break;
        case TokenType::END:
            std::cout << "terminator";
            break;
        }
        std::cout << "\n";
    }
}

void initLLVM() {
   /* LLVMInitializeX86TargetInfo();
    LLVMInitializeX86Target();
    LLVMInitializeX86TargetMC();
    LLVMInitializeX86AsmParser();
    LLVMInitializeX86AsmPrinter();*/

}


int main(int argc, char** argv) {
    initLLVM();
    std::cout << "Enter math operation" << std::endl << "<<< ";
	std::string input;
	std::getline(std::cin, input);

    std::shared_ptr<Tree> finalTree;
    LlvmHandler handler;
    std::vector<Tree*> treeVecRef;

    bool hasError = true;

    try {
        std::vector<Token> ans = (Lexer()).analyze(input);
        std::cout << "Tokens List: " << std::endl;
        printTokens(ans);
        std::cout << std::endl << std::endl;


        SyntaxAnalyzer sa(ans);
        std::string res = sa.buildTree();
        std::cout << res << std::endl;
        if (res.length() == 0) { // no errors
            hasError = false;
            std::cout << "Tree representation:" << std::endl;
            std::cout << *sa.getFinalTree() << std::endl;
        }
        finalTree = sa.getFinalTree();
    }
    catch (LexerError& e) {
        std::cout << e.what() << std::endl;
    }

    if (!hasError) {
        Tree::toVector(finalTree.get(), treeVecRef);

        handler.createPlusFunc();
        handler.createSubFunc();
        handler.createMain(treeVecRef);
        handler.createExe();

        std::system("/app/calcRun");
    }
    else {
        std::cout << "Error while trying to analyze the input, no exe file can be created" << std::endl;
    }
   
	return 0;
}