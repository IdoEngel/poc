#include "LlvmHandler.h"

llvm::LLVMContext LlvmHandler::_context = llvm::LLVMContext();

LlvmHandler::LlvmHandler()
	: _builder(_context),
	_module(std::make_unique<llvm::Module>("calculator", _context))
{
	llvm::FunctionType* printfType = llvm::FunctionType::get(
		llvm::Type::getInt32Ty(_context), //return value
		{ llvm::PointerType::get(llvm::Type::getInt8Ty(_context), 0) }, //params
		true //gets extra params as needed
	);

	llvm::Function* printfFunc = llvm::Function::Create(
		printfType,
		llvm::Function::ExternalLinkage,
		"printf",                                        
		*_module
	);

	this->printf = printfFunc;
}

void LlvmHandler::createPlusFunc() {

	llvm::Type* int32Ty = llvm::Type::getInt32Ty(_context);

	//get function signature
	llvm::FunctionType* plusType = llvm::FunctionType::get(
		int32Ty, //return type
		{int32Ty, int32Ty}, //two args - each int32
		false //fixed number of elements
	);

	//create function signature and name
	llvm::Function* plusFunc = llvm::Function::Create(
		plusType, //function signature
		llvm::Function::ExternalLinkage, //linkage type
		"plus", //function name
		*_module // module of the function
	); 
	this->add = plusFunc; //save func ptr
		
	//define function body
	llvm::BasicBlock* plusFuncBody = llvm::BasicBlock::Create(
		_context, 
		"entry", //name of block - start of function
		plusFunc //block placement (parent)
	);

	//all the next instructions will be part of this block:
	_builder.SetInsertPoint(plusFuncBody); //block to be part of

	llvm::Function::arg_iterator argsIt = plusFunc->arg_begin(); //get params of function
	//params as separate vars:
	llvm::Value* a = argsIt++;
	llvm::Value* b = argsIt;


	/*
	* sum = a+b
	*/
	//make calculation
	llvm::Value* sum = _builder.CreateAdd(a, b, //the args to the add operator
		"sum"); // name of the var that gets the result in the IR
	_builder.CreateRet(sum); //return value of func
}

void LlvmHandler::createSubFunc() {
	llvm::Type* int32Ty = llvm::Type::getInt32Ty(_context);

	//get function signature
	llvm::FunctionType* subType = llvm::FunctionType::get(
		int32Ty, //return type
		{ int32Ty, int32Ty }, //two args - each int32
		false //fixed number of elements
	);

	//create function signature and name
	llvm::Function* subFunc = llvm::Function::Create(
		subType, // function signature
		llvm::Function::ExternalLinkage, // linkage type
		"sub", // function name
		*_module // module of the function
	);
	this->sub = subFunc; //save the function ptr

	//define function body
	llvm::BasicBlock* subFuncBody = llvm::BasicBlock::Create(
		_context, 
		"entry", //name of block - start of function
		subFunc //block placement (parent)
	);

	//all the next instructions will be part of this block:
	_builder.SetInsertPoint(subFuncBody); //block to be part of

	llvm::Function::arg_iterator argsIt = subFunc->arg_begin();
	//params as separate vars:
	llvm::Value* a = argsIt++;
	llvm::Value* b = argsIt;

	//make calculation
	llvm::Value* sub = _builder.CreateSub(a, b, //the args of the sub operator
		"sub"); // name of the var that gets the result in the IR
	_builder.CreateRet(sub); //return value of func
}

void LlvmHandler::createMain(const std::vector<Tree*>& treeRef) {
	llvm::FunctionType* mainType = llvm::FunctionType::get(
		llvm::Type::getInt32Ty(_context), //ret value of main function
		false //fixed number of elements
	);

	llvm::Function* mainFunc = llvm::Function::Create(
		mainType, //function signature
		llvm::Function::ExternalLinkage, //linkage type
		"main", //function name
		*_module //module of the function
	);

	//now, code will be under main function
	llvm::BasicBlock* entry = llvm::BasicBlock::Create(_context, "entry", mainFunc);
	_builder.SetInsertPoint(entry);

	//create the var to collect all values - create the variable
	llvm::AllocaInst* totalAlloc = _builder.CreateAlloca(
		llvm::Type::getInt32Ty(_context), //type of the var
		nullptr, //non-array var
		"total" //var name in the IR
	); //returns - place on the stack to manipulate

	int i = 0;
	for (i = 0; i < treeRef.size()-2; i+=2) {
		int first = treeRef.at(i)->getValue()->val;
		int second = treeRef.at(i + 2)->getValue()->val;
		char op = treeRef.at(i + 1)->getValue()->op;

		llvm::Function* func = (op == '+' ? this->add : this->sub);

		llvm::Value* firstLlvm = nullptr;

		//get the values into llvm values:
		if (i == 0) {
			
			firstLlvm = llvm::ConstantInt::get(
				llvm::Type::getInt32Ty(_context),
				first
			);
		}
		else {
			firstLlvm = _builder.CreateLoad(
				llvm::Type::getInt32Ty(_context),
				totalAlloc
			);
		}
		

		llvm::Value* secondLlvm = llvm::ConstantInt::get(
			llvm::Type::getInt32Ty(_context),
			second
		);

		llvm::Value* result = _builder.CreateCall(func,
			{ firstLlvm, secondLlvm });

		_builder.CreateStore(result/*src*/, totalAlloc/*dest*/);
	}

	//got the total answer in the var total:

	//load the value of total:
	llvm::Value* totalVal = _builder.CreateLoad(
		llvm::Type::getInt32Ty(_context), //type
		totalAlloc, //var to load
		"total_val" //name in llvm
	);

	llvm::Value* fmtStr = _builder.CreateGlobalStringPtr("%d" //string itself
		, "fmt"); //name of string global var

	_builder.CreateCall(this->printf, //function to call
		{ fmtStr, totalVal }); // params

	//return value from main
	_builder.CreateRet(llvm::ConstantInt::get(
		llvm::Type::getInt32Ty(_context), //type
		0, //value to load
		true //is sighed?
	));
}

void LlvmHandler::createExe() {
	std::string exeName = "/app/calcRun";

	std::error_code EC;
	std::string irFile = "calc.ll";
	llvm::raw_fd_ostream dest(irFile, EC, llvm::sys::fs::OF_None);

	if (EC) {
		std::cerr << "Could not open file: " << EC.message() << std::endl;
		return;
	}

	_module->print(dest, nullptr);
	dest.flush();

	std::string llcPath = "clang";
	std::string cmd = llcPath + " " + irFile + " -o " + exeName;
	int retCode = system(cmd.c_str());

	if (retCode != 0) {
		std::cerr << "clang failed with code " << retCode << std::endl;
		return;
	}

	std::string chmodCmd = "chmod +x " + exeName;
    system(chmodCmd.c_str());

	std::cout << "Successfully created: " << exeName << std::endl;
}