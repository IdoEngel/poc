cmake_minimum_required(VERSION 3.2.0)
set(PROC_NAME "poc")
project(${PROC_NAME})

set(LLVM_DIR "/usr/lib/llvm-20/cmake/llvm")
find_package(LLVM REQUIRED CONFIG)

message(STATUS "Found LLVM ${LLVM_PACKAGE_VERSION}")
message(STATUS "Using LLVMConfig.cmake in: ${LLVM_DIR}")

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

include_directories(${LLVM_INCLUDE_DIRS})
separate_arguments(LLVM_DEFINITIONS_LIST NATIVE_COMMAND ${LLVM_DEFINITIONS})
add_definitions(${LLVM_DEFINITIONS_LIST})

add_executable(poc
    ContextFreeGrammar.cpp
    ContextFreeGrammar.h
    ErrorHandler.cpp
    ErrorHandler.h
    LexicalAnalizer.cpp
    LexicalAnalizer.h
    LlvmHandler.cpp
    LlvmHandler.h
    Source.cpp
    SymbolTable.cpp
    SymbolTable.h
    SyntaxAnalyzer.cpp
    SyntaxAnalyzer.h
    Tree.cpp
    Tree.h
)

# Updated LLVM components - removed deprecated 'profiledat'
llvm_map_components_to_libnames(llvm_libs
    orcjit
    jitlink
    executionengine
    runtimedyld
    codegen
    asmprinter
    selectiondag
    globalisel
    x86codegen
    x86asmparser
    x86desc
    x86disassembler
    x86info
    target
    scalaropts
    instcombine
    aggressiveinstcombine
    transformutils
    analysis
    object
    mcparser
    bitreader
    bitwriter
    irreader
    asmparser
    core
    mc
    binaryformat
    support
    targetparser
    remarks
    bitstreamreader
    demangle
)

target_link_libraries(poc ${llvm_libs})