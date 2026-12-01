// TODO: Imply interfaces declared in the Recorder.hpp.
#include "Recorder.hpp"

#include <iostream>

Recorder::~Recorder() {clear();}
void Recorder::add(int line, Statement* stmt){
    auto it = lines_.find(line);
    if(it != lines_.end()){
        delete it->second;
        it->second = stmt;
        return;
    }
    lines_[line] = stmt;
}

void Recorder::remove(int line){
    auto it = lines_.find(line);
    if(it == lines_.end()){
        return;
    }
    delete it->second;
    lines_.erase(it);
}

const Statement* Recorder::get(int line) const noexcept{
    auto it = lines_.find(line);
    if(it == lines_.end()){
        return nullptr;
    }
    return it->second;
}

bool Recorder::hasLine(int line) const noexcept{
    return lines_.find(line) != lines_.end();
}

void Recorder::clear() noexcept{
    for(auto& entry : lines_){
        delete entry.second;
    }
    lines_.clear();
}

void Recorder::printLines() const{
    for(auto& entry : lines_){
        std::cout << entry.second->text() << '\n';
    }
}

int Recorder::nextLine(int line) const noexcept{
    auto it = lines_.upper_bound(line);
    if(it == lines_.end()) return -1;
    return it->first;
}