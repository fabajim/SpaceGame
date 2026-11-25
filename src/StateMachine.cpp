#include "../include/StateMachine.hpp"
#include "../include/State.hpp"

void StateMachine::AddState(std::unique_ptr<State> state, bool replace) {
  is_add = true;
  new_state = std::move(state);
  is_replace = replace;
  is_changing = true;
}

void StateMachine::PopCurState() { 
  is_remove = true; 
  is_changing = true;
}

void StateMachine::ProcessStateChange() {
  
  if (!is_changing)
    return;

  if (is_remove && !state_stack.empty()) {
    state_stack.pop();

    if (!state_stack.empty()) {
      state_stack.top()->Start();
    }

    is_remove = false;
  }

  if (is_add) {

    if (is_replace && !state_stack.empty()) {
      state_stack.pop();
      is_replace = false;
    }

    if (!state_stack.empty()) {
      state_stack.top()->Pause();
    }

    state_stack.push(std::move(new_state));
    state_stack.top()->Init();
    is_add = false;
  }

  is_changing = false;
}

State* StateMachine::GetCurState() {
  
  if (state_stack.empty())
    return nullptr;

  return state_stack.top().get();
}

bool StateMachine::HasPendingChange() const {
  return is_changing;
}
