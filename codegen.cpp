#include "codegen.h"
#include <regex>
#include <set>

namespace zeid {

static bool is_temp(const std::string& s) {
    return !s.empty() && s[0] == 't' && std::all_of(s.begin() + 1, s.end(),
                                                    [](char c) { return std::isdigit(c); });
}

static bool is_identifier(const std::string& s) {
    return !s.empty() && (std::isalpha((unsigned char)s[0]) || s[0] == '_') &&
           std::all_of(s.begin() + 1, s.end(), [](char c) {
               return std::isalnum((unsigned char)c) || c == '_';
           });
}

std::string CodeGen::generate_cpp() {
    std::string src;
    src += "#include <iostream>\n";
    src += "#include <string>\n";
    src += "#include <map>\n";
    src += "using namespace std;\n\n";
    src += "int main() {\n";
    src += "    map<string, long long> vars;\n";

    // declare temps
    std::set<std::string> temps;
    for (const auto& ins : instrs_) {
        if (!ins.result.empty() && is_temp(ins.result)) temps.insert(ins.result);
        if (!ins.arg1.empty() && is_temp(ins.arg1)) temps.insert(ins.arg1);
        if (!ins.arg2.empty() && is_temp(ins.arg2)) temps.insert(ins.arg2);
    }
    if (!temps.empty()) {
        src += "    long long ";
        bool first = true;
        for (const auto& t : temps) {
            if (!first) src += ", ";
            first = false;
            src += t;
        }
        src += ";\n";
    }

    for (const auto& ins : instrs_) {
        switch (ins.op) {
            case Opcode::LOAD: {
                if (is_identifier(ins.arg1)) {
                    src += "    " + ins.result + " = vars[\"" + ins.arg1 + "\"];\n";
                } else {
                    src += "    " + ins.result + " = " + ins.arg1 + ";\n";
                }
                break;
            }
            case Opcode::STORE:
                src += "    vars[\"" + ins.result + "\"] = " + ins.arg1 + ";\n";
                break;
            case Opcode::ADD:
                src += "    " + ins.result + " = " + ins.arg1 + " + " + ins.arg2 + ";\n";
                break;
            case Opcode::SUB:
                src += "    " + ins.result + " = " + ins.arg1 + " - " + ins.arg2 + ";\n";
                break;
            case Opcode::MUL:
                src += "    " + ins.result + " = " + ins.arg1 + " * " + ins.arg2 + ";\n";
                break;
            case Opcode::DIV:
                src += "    " + ins.result + " = " + ins.arg1 + " / " + ins.arg2 + ";\n";
                break;
            case Opcode::MOD:
                src += "    " + ins.result + " = " + ins.arg1 + " % " + ins.arg2 + ";\n";
                break;
            case Opcode::EQ:
                src += "    " + ins.result + " = (" + ins.arg1 + " == " + ins.arg2 + ");\n";
                break;
            case Opcode::NE:
                src += "    " + ins.result + " = (" + ins.arg1 + " != " + ins.arg2 + ");\n";
                break;
            case Opcode::LT:
                src += "    " + ins.result + " = (" + ins.arg1 + " < " + ins.arg2 + ");\n";
                break;
            case Opcode::GT:
                src += "    " + ins.result + " = (" + ins.arg1 + " > " + ins.arg2 + ");\n";
                break;
            case Opcode::LE:
                src += "    " + ins.result + " = (" + ins.arg1 + " <= " + ins.arg2 + ");\n";
                break;
            case Opcode::GE:
                src += "    " + ins.result + " = (" + ins.arg1 + " >= " + ins.arg2 + ");\n";
                break;
            case Opcode::AND:
                src += "    " + ins.result + " = (" + ins.arg1 + " && " + ins.arg2 + ");\n";
                break;
            case Opcode::OR:
                src += "    " + ins.result + " = (" + ins.arg1 + " || " + ins.arg2 + ");\n";
                break;
            case Opcode::NOT:
                src += "    " + ins.result + " = !(" + ins.arg1 + ");\n";
                break;
            case Opcode::NEG:
                src += "    " + ins.result + " = -(" + ins.arg1 + ");\n";
                break;
            case Opcode::PRINT:
                src += "    cout << " + ins.arg1 + " << endl;\n";
                break;
            case Opcode::JMP:
                src += "    goto " + ins.arg1 + ";\n";
                break;
            case Opcode::JMPF:
                src += "    if (!(" + ins.arg1 + ")) goto " + ins.arg2 + ";\n";
                break;
            case Opcode::LABEL:
                src += ins.arg1 + ":\n";
                break;
            case Opcode::HALT:
                break;
        }
    }

    src += "    return 0;\n";
    src += "}\n";
    return src;
}

} // namespace zeid
