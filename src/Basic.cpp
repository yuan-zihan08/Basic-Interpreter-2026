#include <iostream>
#include <memory>
#include <string>

#include "Lexer.hpp"
#include "Parser.hpp"
#include "Program.hpp"
#include "Token.hpp"
#include "utils/Error.hpp"

int main() {
  constexpr const char kHelpText[] = R"HELP(支持的命令:
  RUN - 开始执行程序
  LIST - 列出当前所有的程序行
  CLEAR - 清除当前所有的程序行
  QUIT - 退出解释器
  HELP - 打印帮助信息

程序指令:
  [行号] REM <注释> - 注释行
  [行号] LET <变量> = <表达式> - 赋值语句
  [行号] PRINT <表达式> - 打印表达式值
  [行号] INPUT <变量> - 输入变量值
  [行号] END - 结束程序
  [行号] GOTO <行号> - 跳转到指定行
  [行号] IF <表达式1> <操作符> <表达式2> THEN <行号> - 条件跳转
  [行号] INDENT - 进入新的作用域块
  [行号] DEDENT - 退出当前作用域块

立即执行指令 (不带行号):
  LET <变量> = <表达式>
  PRINT <表达式>
  INPUT <变量>
  INDENT
  DEDENT
)HELP";
  Lexer lexer;
  Parser parser;
  Program program;

  std::string line;
  while (std::getline(std::cin, line)) {
    if (line.empty()) {
      continue;
    }
    try {
      // TODO: The main function.
      TokenStream tokens = lexer.tokenize(line);
      const Token* first = tokens.peek();
      if (first == nullptr) {
        throw BasicError("SYNTAX ERROR");
      }
      switch (first->type) {
        case TokenType::RUN:
          program.run();
          break;
        case TokenType::LIST:
          program.list();
          break;
        case TokenType::CLEAR:
          program.clear();
          break;
        case TokenType::QUIT:
          return 0;
        case TokenType::HELP:
          std::cout << kHelpText;
          break;
        default: {
          ParsedLine parsed = parser.parseLine(tokens, line);
          const auto lineNumber = parsed.getLine();
          if (lineNumber.has_value()) {
            if (parsed.getStatement() != nullptr) {
              program.addStmt(*lineNumber, parsed.fetchStatement());
            } else {
              program.removeStmt(*lineNumber); //只有行号删除
            }
          } else {
            program.execute(parsed.getStatement());
          }
          break;
        }
      }
    } catch (const BasicError& e) {
      std::cout << e.message() << "\n";
    }
  }
  return 0;
}