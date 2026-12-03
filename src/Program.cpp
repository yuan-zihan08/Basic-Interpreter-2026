// TODO: Imply interfaces declared in the Program.hpp.
#include "Program.hpp"
#include "Statement.hpp"
#include "utils/Error.hpp"

Program::Program() : programCounter_(-1), programEnd_(false) {}

void Program::addStmt(int line, std::unique_ptr<Statement> stmt){
    recorder_.add(line, std::move(stmt));
}

void Program::removeStmt(int line){
    recorder_.remove(line);
}


void Program::list() const { 
    recorder_.printLines();
}
void Program::clear(){
    recorder_.clear();
    vars_.clear();
    programCounter_ = -1;
    programEnd_ = false;
}

void Program::execute(Statement* stmt){
    if (stmt != nullptr) {
        stmt->execute(vars_, *this);
    }
}

int Program::getPC() const noexcept{
    return programCounter_;
}
void Program::changePC(int line){
    if(!recorder_.hasLine(line)) {
        throw BasicError("LINE NUMBER ERROR");
    }
    programCounter_ = line;
}

void Program::programEnd(){
    programEnd_ = true; 
}

void Program::run(){
    vars_.resetScopes();
    programEnd_ = false;
    programCounter_ = recorder_.nextLine(0); 

  while (programCounter_ != -1 && !programEnd_) {
    const int current = programCounter_;
    const Statement* state = recorder_.get(current);
    programCounter_ = recorder_.nextLine(current);

    try {   //get返回的是const Statement* 
        execute(const_cast<Statement*>(state));
    } catch (...) {
      resetAfterRun();
      throw;
    }
  }
  resetAfterRun();
}

void Program::resetAfterRun() noexcept {
    programCounter_ = -1;
    programEnd_ = false;
}

