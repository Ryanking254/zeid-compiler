#include "lexer.h"
#include "parser.h"
#include "semantic.h"
#include "ir.h"
#include "optimizer.h"
#include "codegen.h"

#include <fstream>
#include <iostream>
#include <sstream>

using namespace zeid;

static std::string read_file(const std::string& path) {
    std::ifstream f(path);
    if (!f.is_open()) {
        std::cerr << "Error: cannot open file " << path << "\n";
        std::exit(1);
    }
    return std::string((std::istreambuf_iterator<char>(f)),
                       std::istreambuf_iterator<char>());
}

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Usage: zeid <source.zeid> [output.cpp]\n";
        return 1;
    }
    std::string source = read_file(argv[1]);

    // Phase 1: Lexical analysis
    Lexer lexer(source);
    auto tokens = lexer.tokenize();

    // Phase 2: Syntax analysis
    Parser parser(std::move(tokens));
    auto program = parser.parse();

    // Phase 3: Semantic analysis
    SemanticAnalyzer sema(std::cerr);
    try {
        sema.analyze(program.get());
    } catch (const std::exception& e) {
        std::cerr << "Semantic analysis failed\n";
        return 1;
    }

    // Phase 4: Intermediate code generation
    IRBuilder irb(std::cout);
    irb.build(program.get());
    auto instrs = irb.instrs();
    std::cerr << "RAW IR instrs: " << instrs.size() << "\n";

    // Phase 5: Code optimisation
    Optimizer opt(std::move(instrs));
    auto optimized = opt.optimize();
    std::cerr << "OPTIMIZED IR instrs: " << optimized.size() << "\n";

    // Phase 6: Code generation
    CodeGen cg(optimized);
    std::string cpp = cg.generate_cpp();

    std::string out_path = (argc > 2) ? argv[2] : "/tmp/zeid_out.cpp";
    std::ofstream out(out_path);
    out << cpp;
    out.close();

    std::cout << "Generated C++ code to " << out_path << "\n";

    // Compile and run
    std::string exe = "/tmp/zeid_out";
    std::string cmd = "g++ -std=c++17 -O2 -o " + exe + " " + out_path;
    int rc = std::system(cmd.c_str());
    if (rc != 0) {
        std::cerr << "Compilation failed\n";
        return 1;
    }
    rc = std::system(exe.c_str());
    return rc;
}
