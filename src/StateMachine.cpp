#include "../include/StateMachine.hpp"

void StateMachine::AddState(std::unique_ptr<State> state, bool replace) {
  this->is_add = true;
  this->new_state = std::move(state);
  this->is_replace = replace;
}

void StateMachine::PopCurState() { this->is_remove = true; }

void StateMachine::ProcessStateChange() {

  if (this->is_remove && !this->state_stack.empty()) {
    this->state_stack.pop();

    if (!this->state_stack.empty()) {
      this->state_stack.top()->Start();
    }

    this->is_remove = false;
  }

  if (this->is_add) {

    if (this->is_replace && !this->state_stack.empty()) {
      this->state_stack.pop();
      this->is_replace = false;
    }

    if (!this->state_stack.empty()) {
      this->state_stack.top()->Pause();
    }

    this->state_stack.push(std::move(new_state));
    this->state_stack.top()->Init();
    this->is_add = false;
  }
}

std::unique_ptr<State> &StateMachine::GetCurState() {
  return this->state_stack.top();
}
