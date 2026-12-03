#include "VarState.hpp"

#include <algorithm>

#include "utils/Error.hpp"

VarState::VarState() : scopes_(1) {} //默认大小为1

void VarState::setValue(const std::string& name, int value) {
  scopes_.back()[name] = value;
}

int VarState::getValue(const std::string& name) const {
  for (auto scope = scopes_.rbegin(); scope != scopes_.rend(); scope++) {
    auto it = scope->find(name);
    if (it != scope->end()) {
      return it->second;
    }
  }
  throw BasicError("VARIABLE NOT DEFINED");
}

void VarState::clear() {
  scopes_.clear();
  scopes_.emplace_back();
}

void VarState::indent() {
  scopes_.emplace_back();
}

void VarState::dedent() {
  if (scopes_.size() <= 1) {
    throw BasicError("SCOPE UNDERFLOW");
  }
  scopes_.pop_back();
}

void VarState::resetScopes() noexcept {
  if (scopes_.size() > 1) {
    scopes_.resize(1);
  }
}
