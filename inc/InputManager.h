#ifndef INPUT_MANAGER_H
#define INPUT_MANAGER_H

#include <vector>
#include <map>
#include "pico/stdlib.h"
#include "GBButton.h"
#include "IGamepadObserver.h"

class InputManager {
private:
    std::vector<IGamepadObserver*> observers;
    std::map<uint, GBButton> pinMap;

public:
    // 宣言だけを並べる（中身の { ... } は書かない）
    InputManager();
    void update();
    void addObserver(IGamepadObserver* obs);
    void notify(GBButton button, bool isPressed);
};

#endif