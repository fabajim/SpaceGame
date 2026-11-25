#pragma once

//#include "State.hpp"
#include <memory>
#include <stack>

class State;

class StateMachine {
  private:
    std::stack<std::unique_ptr<State>> state_stack;
    std::unique_ptr<State> new_state;

    bool is_add;
    bool is_replace;
    bool is_remove;
    bool is_changing = false;

  public:
    StateMachine() {}
    virtual ~StateMachine() = default;

    void AddState(std::unique_ptr<State> state, bool replace = true);
    void PopCurState();
    void ProcessStateChange();
    State* GetCurState();
    bool HasPendingChange() const;
};
