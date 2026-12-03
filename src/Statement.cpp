#include "Statement.hpp"

#include <iostream>
#include <limits>
#include <sstream>
#include <utility>
#include <memory>

#include "Program.hpp"
#include "VarState.hpp"
#include "utils/Error.hpp"

Statement::Statement(std::string source) : source_(std::move(source)) {}

const std::string& Statement::text() const noexcept { return source_; }

// TODO: Imply interfaces declared in the Statement.hpp.
LetStatement::LetStatement(std::string source, std::string varName,
    std::unique_ptr<Expression> expr)
    : Statement(std::move(source)),
      varName_(std::move(varName)),
      expr_(std::move(expr)) {}

void LetStatement::execute(VarState & state, Program& program) const{
    state.setValue(varName_, expr_->evaluate(state));
}

PrintStatement::PrintStatement(std::string source,
    std::unique_ptr<Expression> expr)
    : Statement(std::move(source)), expr_(std::move(expr)) {}

void PrintStatement::execute(VarState& state, Program&) const {
    std::cout << expr_->evaluate(state) << '\n';
}


InputStatement::InputStatement(std::string source, std::string varName)
    : Statement(std::move(source)), varName_(std::move(varName)) {}

void InputStatement::execute(VarState& state, Program&) const {
    int value = 0;
    bool isNegative;
    std::string line;
    while(true){
        value = 0;
        bool flag = true;
        isNegative = false;
        std::cout << " ? ";
        if (!std::getline(std::cin, line)) {
            return;  // EOF
        }
        int begin = line.find_first_not_of(" \t\r\n");
        if (begin == std::string::npos) {  // 空行
            std::cout << "INVALID NUMBER\n";
            continue;
        }
        int end = line.find_last_not_of(" \t\r\n");
        std::string num = line.substr(begin, end - begin + 1);
        int i=0;
        if(num[i] == '+' || num[i] == '-'){
            isNegative = (num[i] == '-') ? true : false;
            i++;
        }
        if(i == num.size()){
            std::cout << "INVALID NUMBER\n";
            continue;
        }
        long long tmp = 0;
        for(; i < num.size(); i++){
            if(num[i] >= '0' && num[i] <= '9'){
                tmp = tmp * 10 + (num[i] - '0');
            }else{
                flag = false;
                break;
            }
            if(tmp > 2147483648LL){
                flag = false;
                break;
            }
        }
        const long long limit = isNegative ? 2147483648LL : 2147483647LL;
        if(!flag || tmp > limit){
            std::cout << "INVALID NUMBER\n";
            continue;
        }
        value = static_cast<int>(isNegative ? -tmp : tmp);
        break;
    }
    state.setValue(varName_, value);
}

GotoStatement::GotoStatement(std::string source, int targetNum)
    : Statement(std::move(source)), targetNum_(targetNum) {}

void GotoStatement::execute(VarState&, Program& program) const {
    program.changePC(targetNum_);  //定义在program里面
}

IfStatement::IfStatement(std::string source, std::unique_ptr<Expression> left,
    char op, std::unique_ptr<Expression> right,
    int targetNum)
    : Statement(std::move(source)),
      left_(std::move(left)),
      right_(std::move(right)),
      op_(op),
      targetNum_(targetNum) {}

void IfStatement::execute(VarState& state, Program& program) const {
    int lhs = left_->evaluate(state);
    int rhs = right_->evaluate(state);

    bool flag = false;
    switch (op_) {
        case '=':
        flag = lhs == rhs;
        break;
        case '<':
        flag = lhs < rhs;
        break;
        case '>':
        flag = lhs > rhs;
        break;
        default:
        throw BasicError("SYNTAX ERROR");
    }

    if (flag) {
        program.changePC(targetNum_);
    }
}

RemStatement::RemStatement(std::string source, std::string comment)
    : Statement(std::move(source)), comment_(std::move(comment)) {}

void RemStatement::execute(VarState&, Program&) const {}

EndStatement::EndStatement(std::string source) : Statement(std::move(source)) {}

void EndStatement::execute(VarState&, Program& program) const {
    program.programEnd();
}

IndentStatement::IndentStatement(std::string source) : Statement(std::move(source)) {}

void IndentStatement::execute(VarState& state, Program&) const {
    state.indent();
}

DedentStatement::DedentStatement(std::string source) : Statement(std::move(source)) {}

void DedentStatement::execute(VarState& state, Program&) const {
    state.dedent();
}
