#include "AppState.h"
#include "App.h"

void IdleState::handleInput(App& app, char key) {

}

void IdleState::update(App& app) {

}

void SortingState::handleInput(App& app, char key) {

}

void SortingState::update(App& app) {
    if (!app.isSortingActive()) {
        app.setState(std::make_unique<IdleState>());
    }
}

void PausedState::handleInput(App& app, char key) {
    
}

void PausedState::update(App& app) {
    if (!app.isSortingPaused()) {
        app.setState(std::make_unique<SortingState>());
    }
}