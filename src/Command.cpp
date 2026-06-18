#include "Command.h"

#include "App.h"

class StartPauseCommand : public ICommand {
    App& app_;
public:
    explicit StartPauseCommand(App& app) : app_(app) {}
    void execute() override { app_.onStartPause(); }
};

class StepCommand : public ICommand {
    App& app_;
public:
    explicit StepCommand(App& app) : app_(app) {}
    void execute() override { app_.onStep(); }
};

class ResetCommand : public ICommand {
    App& app_;
public:
    explicit ResetCommand(App& app) : app_(app) {}
    void execute() override { app_.onReset(); }
};

class IncreaseSpeedCommand : public ICommand {
    App& app_;
public:
    explicit IncreaseSpeedCommand(App& app) : app_(app) {}
    void execute() override { app_.onIncreaseSpeed(); }
};

class DecreaseSpeedCommand : public ICommand {
    App& app_;
public:
    explicit DecreaseSpeedCommand(App& app) : app_(app) {}
    void execute() override { app_.onDecreaseSpeed(); }
};

class IncreaseSizeCommand : public ICommand {
    App& app_;
public:
    explicit IncreaseSizeCommand(App& app) : app_(app) {}
    void execute() override { app_.onIncreaseSize(); }
};

class DecreaseSizeCommand : public ICommand {
    App& app_;
public:
    explicit DecreaseSizeCommand(App& app) : app_(app) {}
    void execute() override { app_.onDecreaseSize(); }
};

class RegenerateCommand : public ICommand {
    App& app_;
public:
    explicit RegenerateCommand(App& app) : app_(app) {}
    void execute() override { app_.onRegenerate(); }
};

class ChangeAlgorithmCommand : public ICommand {
    App& app_;
    int algoNum_;
public:
    ChangeAlgorithmCommand(App& app, int algoNum) : app_(app), algoNum_(algoNum) {}
    void execute() override { app_.onChangeAlgorithm(algoNum_); }
};

class SortCommand : public ICommand {
    App& app_;
public:
    explicit SortCommand(App& app) : app_(app) {}
    void execute() override { app_.onSort(); }
};

class ExitCommand : public ICommand {
    App& app_;
public:
    explicit ExitCommand(App& app) : app_(app) {}
    void execute() override { app_.onExit(); }
};

// InputHandler implementation
InputHandler::InputHandler() {
    // Commands will be set later after App is constructed.
    // We'll provide a method to set them.
}

void InputHandler::setCommand(char key, CommandPtr cmd) {
    commands_[key] = std::move(cmd);
}

void InputHandler::handleKey(char key) {
    auto it = commands_.find(key);
    if (it != commands_.end() && it->second) {
        it->second->execute();
    }
}