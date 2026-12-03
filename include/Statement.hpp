#pragma once

#include <memory>
#include <string>

#include "Expression.hpp"

class Program;
class VarState;

class Statement {
 public:
  explicit Statement(std::string source);
  virtual ~Statement() = default;

  virtual void execute(VarState& state, Program& program) const = 0;

  const std::string& text() const noexcept;

 private:
  std::string source_;
};

// TODO: Other statement types derived from Statement, e.g., GOTOStatement,
// LetStatement, etc.

// LET <var> = <expr>
class LetStatement : public Statement{
  private:
    std::string varName_;
    std::unique_ptr<Expression> expr_;
  public:
    LetStatement(std::string source, std::string varName, std::unique_ptr<Expression> expr);
    void execute(VarState & state, Program& program) const override;
};


//REM <comment>
class RemStatement : public Statement{
  private:
    std::string comment_;
  public:
    RemStatement(std::string source, std::string comment);
    void execute(VarState & state, Program& program) const override;
};

//PRINT <expr>
class PrintStatement : public Statement {
  private:
    std::unique_ptr<Expression> expr_;
  public:
    PrintStatement(std::string source, std::unique_ptr<Expression> expr);
    void execute(VarState& state, Program& program) const override;
};

//INPUT <var>
class InputStatement : public Statement {
  private:
    std::string varName_;
  public:
    InputStatement(std::string source, std::string varName_);
    void execute(VarState& state, Program& program) const override;
};

// GOTO <line>
class GotoStatement : public Statement {
  private:
    int targetNum_;
  public:
    GotoStatement(std::string source, int targetNum);
    void execute(VarState& state, Program& program) const override;
};

//IF <expr1> <op> <expr2> THEN <line>
class IfStatement : public Statement {
  private:
    std::unique_ptr<Expression> left_;
    std::unique_ptr<Expression> right_;
    char op_;
    int targetNum_;

  public:
    IfStatement(std::string source, std::unique_ptr<Expression> left, char op, std::unique_ptr<Expression> right, int targetNum);
    void execute(VarState& state, Program& program) const override;
};

class EndStatement : public Statement {
  public:
    explicit EndStatement(std::string source);
    void execute(VarState& state, Program& program) const override;
};

class IndentStatement : public Statement {
  public:
    explicit IndentStatement(std::string source);
    void execute(VarState& state, Program& program) const override;
};

class DedentStatement : public Statement {
  public:
    explicit DedentStatement(std::string source);
    void execute(VarState& state, Program& program) const override;
};
