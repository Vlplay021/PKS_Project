#pragma once

#include <memory>

class App;

class AppState {
public:
    virtual ~AppState() = default;
    virtual void handleInput(App& app, char key) = 0;
    virtual void update(App& app) = 0;
    virtual const char* name() const = 0;
};

class IdleState : public AppState {
public:
    void handleInput(App& app, char key) override;
    void update(App& app) override;
    const char* name() const override { return "Idle"; }
};

class SortingState : public AppState {
public:
    void handleInput(App& app, char key) override;
    void update(App& app) override;
    const char* name() const override { return "Sorting"; }
};

class PausedState : public AppState {
public:
    void handleInput(App& app, char key) override;
    void update(App& app) override;
    const char* name() const override { return "Paused"; }
};