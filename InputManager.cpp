#include "InputManager.h"
#include "pico/stdlib.h"

// コンストラクタ：初期設定を行う
InputManager::InputManager() {
    // ボタンとGPIOピンの割り当て
    pinMap[2/*GP2*/] = GBButton::Button_A;
    pinMap[3/*GP3*/] = GBButton::Button_B;
    pinMap[4/*GP4*/] = GBButton::Button_UP;
    pinMap[5/*GP5*/] = GBButton::Button_DOWN;
    pinMap[6/*GP6*/] = GBButton::Button_LEFT;
    pinMap[7/*GP7*/] = GBButton::Button_RIGHT;
    pinMap[10/*GP10*/] = GBButton::Button_START;
    pinMap[11/*GP11*/] = GBButton::Button_SELECT;

    // 登録されたすべてのピンを初期化
    for (auto const& [pin, button] : pinMap) {
        gpio_init(pin);     // GPIOとして使うよ！の初期化
        gpio_set_dir(pin, GPIO_IN);  // 入力モードに設定
        gpio_pull_up(pin);           // プルアップ設定（ボタンを押すとLOWになる）
    }
}

// 毎フレーム呼ばれる監視関数
void InputManager::update() {
    for (auto const& [pin, button] : pinMap) {
        // gpio_get は 0(LOW) か 1(HIGH) を返す
        // プルアップなので、ボタンを押すと 0 になる
        bool isPressed = (gpio_get(pin) == 0);

        // TODO: ここで「前回と状態が変わったか」をチェックするとより良くなります
        // 今はシンプルに、現在の状態を通知し続けます
        notify(button, isPressed);
    }
}

// 登録されている全員に電話をかける（通知）
void InputManager::notify(GBButton button, bool isPressed) {
    for (auto* obs : observers) {
        if (obs != nullptr) {
            obs->onButtonChange(button, isPressed);
        }
    }
}

// 登録用：リストにObserverを追加する
void InputManager::addObserver(IGamepadObserver* observer) {
    observers.push_back(observer);
}

