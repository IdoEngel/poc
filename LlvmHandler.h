#pragma once
#include <iostream>
#include <memory>
#include <cstdlib>


#pragma warning(disable : 4996)
#pragma warning(disable : 4146)
#include <llvm/IR/Module.h>
#include <llvm/IR/LLVMContext.h>
#include <llvm/IR/IRBuilder.h>
#include <llvm/IR/Verifier.h>
#include <llvm/Bitcode/BitcodeWriter.h>
#include <llvm/Support/FileSystem.h>
#include <llvm/Support/raw_ostream.h>

#include "Tree.h"



class LlvmHandler
{
public:
	/**
	* @brief c'tor
	* @brief creates the module, builder, and declare the puts (print) function
	*/
	LlvmHandler();

	/**
	* @brief create a plus function in the module
	*/
	void createPlusFunc();

	/**
	* @brief create a sub function in the module
	*/
	void createSubFunc();

	/**
	* @brief create main function according to the tree vector
	*/
	void createMain(const std::vector<Tree*>& treeRef);

	/**
	* compile the module and run it, all in cpp
	*/
	void createExe();
private:
	std::unique_ptr<llvm::Module> _module;
	llvm::IRBuilder<> _builder;
	static llvm::LLVMContext _context;

	llvm::Function* add;
	llvm::Function* sub;
	llvm::Function* printf;
};

