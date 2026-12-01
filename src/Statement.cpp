#include "Statement.hpp"

#include <iostream>
#include <limits>
#include <sstream>
#include <utility>

#include "Program.hpp"
#include "VarState.hpp"
#include "utils/Error.hpp"

static bool parseInteger(std::string &text,int &value){
    std::size_t pos = 0;
    try {
        value = std::stoi(text,&pos);
    } catch(const std::exception&){
        return false;
    }
    while(pos < text.size() and std::isspace(static_cast<unsigned char>(text[pos]))) pos++;
    return pos == text.size();
}

Statement::Statement(std::string source) : source_(std::move(source)) {}

const std::string& Statement::text() const noexcept { return source_; }

// TODO: Imply interfaces declared in the Statement.hpp.

LetStatement::LetStatement(std::string source,std::string name,Expression* expr) 
: Statement(std::move(source)),name_(std::move(name)),expr_(expr) {}

LetStatement::~LetStatement(){ delete expr_; }

void LetStatement::execute(VarState& state, Program& program) const {
    state.setValue(name_, expr_->evaluate(state));
}

PrintStatement::PrintStatement(std::string source,Expression* expr)
: Statement(std::move(source)),expr_(expr) {};

PrintStatement::~PrintStatement(){ delete expr_; }

void PrintStatement::execute(VarState& state, Program& program) const {
    std::cout << expr_->evaluate(state) << '\n';
}

InputStatement::InputStatement(std::string source,std::string name)
: Statement(std::move(source)),name_(std::move(name)) {}

void InputStatement::execute(VarState& state, Program& program) const {
    std::string text;
    int value = 0;
    while(true){
        std::cout << " ? ";
        if(!std::getline(std::cin,text)) return;
        if(parseInteger(text,value)){
            state.setValue(name_,value);
            return;
        }
        std::cout << "INVALID NUMBER" << '\n';
    }
}

GotoStatement::GotoStatement(std::string source, int target)
: Statement(std::move(source)), target_(target){}

void GotoStatement::execute(VarState& state, Program& program) const {
    program.changePC(target_);
}

IfStatement::IfStatement(std::string source, Expression* left, char op, Expression* right, int target)
: Statement(std::move(source)),left_(left),right_(right),op_(op),target_(target) {}

IfStatement::~IfStatement(){
    delete left_;
    delete right_;
}

void IfStatement::execute(VarState& state, Program& program) const {
    int lhs = left_->evaluate(state);
    int rhs = right_->evaluate(state);

    bool flag = false;
    switch(op_){
        case '=':
          flag = (lhs == rhs);
          break;
        case '<':
          flag = (lhs < rhs);
          break;
        case '>':
          flag = (lhs > rhs);
    }

    if(flag){
        program.changePC(target_);
    }
}

RemStatement::RemStatement(std::string source)
: Statement(std::move(source)) {}

void RemStatement::execute(VarState& state, Program& program) const {}

EndStatement::EndStatement(std::string source)
: Statement(std::move(source)) {}

void EndStatement::execute(VarState& state, Program& program) const {
    program.programEnd();
}