#pragma once

#include <functional>
#include <memory>
#include <unordered_map>

class App;

class ICommand {
public:
    virtual ~ICommand() = default;
    virtual void execute() = 0;
};

class StartPauseCommand : public ICommand {
    App& app_;
public:
    explicit StartPauseCommand(App& app);
    void execute() override;
};

class StepCommand : public ICommand {
    App& app_;
public:
    explicit StepCommand(App& app);
    void execute() override;
};

class ResetCommand : public ICommand {
    App& app_;
public:
    explicit ResetCommand(App& app);
    void execute() override;
};

class IncreaseSpeedCommand : public ICommand {
    App& app_;
public:
    explicit IncreaseSpeedCommand(App& app);
    void execute() override;
};

class DecreaseSpeedCommand : public ICommand {
    App& app_;
public:
    explicit DecreaseSpeedCommand(App& app);
    void execute() override;
};

class IncreaseSizeCommand : public ICommand {
    App& app_;
public:
    explicit IncreaseSizeCommand(App& app);
    void execute() override;
};

class DecreaseSizeCommand : public ICommand {
    App& app_;
public:
    explicit DecreaseSizeCommand(App& app);
    void execute() override;
};

class RegenerateCommand : public ICommand {
    App& app_;
public:
    explicit RegenerateCommand(App& app);
    void execute() override;
};

class ChangeAlgorithmCommand : public ICommand {
    App& app_;
    int algoNum_;
public:
    ChangeAlgorithmCommand(App& app, int algoNum);
    void execute() override;
};

class SortCommand : public ICommand {
    App& app_;
public:
    explicit SortCommand(App& app);
    void execute() override;
};

class ExitCommand : public ICommand {
    App& app_;
public:
    explicit ExitCommand(App& app);
    void execute() override;
};

class InputHandler {
public:
    using CommandPtr = std::unique_ptr<ICommand>;

    InputHandler() = default;
    void handleKey(char key);
    void setCommand(char key, CommandPtr cmd);

private:
    std::unordered_map<char, CommandPtr> commands_;
};