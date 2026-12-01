// TODO: Imply interfaces declared in the Program.hpp.
#include "Program.hpp"

#include "Statement.hpp"
#include "utils/Error.hpp"

Program::Program() : programCounter_(0), programEnd_(false) {}

void Program::addStmt(int line, Statement* stmt) {recorder_.add(line,stmt);}

void Program::removeStmt(int line){recorder_.remove(line);}

void Program::run(){
    programCounter_ = recorder_.nextLine(-1);
    programEnd_ = false;
    if(programCounter_ == -1){
        resetAfterRun();
        return;
    }

    while(!programEnd_){
        const Statement* stmt = recorder_.get(programCounter_);
        if(stmt == nullptr) break;
        int current = programCounter_;
        execute(const_cast<Statement*>(stmt));
        if(programEnd_) break;
        if(programCounter_ != current) continue;
        programCounter_ = recorder_.nextLine(current);
        if(programCounter_ == -1) break;
    }

    resetAfterRun();
}

void Program::list() const{recorder_.printLines();}

void Program::clear(){
    recorder_.clear();
    vars_.clear();
}

void Program::execute(Statement* stmt){
    if(stmt == nullptr) return;
    stmt->execute(vars_,*this);
}

int Program::getPC() const noexcept{
    return programCounter_;
}

void Program::changePC(int line){
    if(!recorder_.hasLine(line)){
        throw BasicError("LINE NUMBER ERROR");
    }
    programCounter_ = line;
}

void Program::programEnd(){programEnd_ = true;}

void Program::resetAfterRun() noexcept{
    programEnd_ = false;
    programCounter_ = 0;
}