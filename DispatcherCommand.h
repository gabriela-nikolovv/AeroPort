#pragma once

// DEFENSE NOTE: Command pattern. Every dispatcher action that needs to be undoable
// (assign-runway, free-runway) is wrapped in a DispatcherCommand object that knows
// how to execute() itself AND undo() itself. AeroportSystem just keeps a stack of
// these and calls undo() on whatever is on top -- it doesn't need to know the
// details of what assign/free actually did.
class DispatcherCommand {
public:
    virtual ~DispatcherCommand() = default;
    virtual void undo() = 0;
    virtual const char* name() const = 0;
};
