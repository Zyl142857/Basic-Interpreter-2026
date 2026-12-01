#include <iostream>
#include <memory>
#include <string>

#include "Lexer.hpp"
#include "Parser.hpp"
#include "Program.hpp"
#include "Token.hpp"
#include "utils/Error.hpp"

int main() {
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
      if(first == nullptr) continue;

      switch(first->type){
        case TokenType::RUN:
          program.run();
          continue;
        case TokenType::LIST:
          program.list();
          continue;
        case TokenType::CLEAR:
          program.clear();
          continue;
        case TokenType::QUIT:
          return 0;
        case TokenType::HELP:
          continue;
        default:
          break;
      }

      ParsedLine result = parser.parseLine(tokens,line);
      std::optional<int> lineNumber = result.getLine();
      Statement* stmt = result.fetchStatement();

      if(lineNumber.has_value()){
        if(*lineNumber <= 0){
          delete stmt;
          throw BasicError("LINE NUMBER ERROR");
        }
        if(stmt == nullptr){
          program.removeStmt(*lineNumber);
        }
        else{
          program.addStmt(*lineNumber,stmt);
        }
      }
      else {
        try {
          program.execute(stmt);
        } catch(...){
          delete stmt;
          throw;
        }
        delete stmt;
      }

    } catch (const BasicError& e) {
      std::cout << e.message() << "\n";
    }
  }
  return 0;
}