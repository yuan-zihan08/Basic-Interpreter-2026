// TODO: Imply interfaces declared in the Recorder.hpp.
#include "Recorder.hpp"

#include <iostream>
#include <utility>

Recorder::~Recorder() = default;

void Recorder::add(int line, std::unique_ptr<Statement> stmt) {
  lines_[line] = std::move(stmt);
}

void Recorder::remove(int line) { 
    lines_.erase(line); 
}

const Statement* Recorder::get(int line) const noexcept {
    auto it = lines_.find(line);
    if(it != lines_.end()){
        return it->second.get();
    }else return nullptr;
}

bool Recorder::hasLine(int line) const noexcept {
    return lines_.find(line) != lines_.end();
}

void Recorder::clear() noexcept { 
    lines_.clear(); 
}

void Recorder::printLines() const {
  for (const auto& line : lines_) {
    std::cout << line.second->text() << '\n';  //输出source原始文本
  }
}

int Recorder::nextLine(int line) const noexcept {
    auto it = lines_.upper_bound(line);
    if(it != lines_.end()) return it->first;
    else return -1;
}
