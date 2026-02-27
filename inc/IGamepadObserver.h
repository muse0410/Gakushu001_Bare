#ifndef IGAMEPAD_OBSERVER_H
#define IGAMEPAD_OBSERVER_H

#include "GBButton.h"

/**
 * @brief ゲームパッドの状態変化を監視するためのインターフェース
 * * 入力（InputManager）と処理（画面描画やゲームロジック）を切り離すために使用します。
 * このクラスを継承して onButtonChange を実装することで、特定のボタンイベントに反応できます。
 */
class IGamepadObserver {
public:
    // 仮想デストラクタ：継承先が正しく破棄されるために必須
    virtual ~IGamepadObserver() {}

    /**
     * @brief ボタンの状態が変化した際に呼び出される通知関数
     * * @param button 変化したボタンの種類（A, B, SELECT, START, UP, DOWN, LEFT, RIGHT など）
     * @param isPressed 押された場合は true、離された場合は false
     */
    virtual void onButtonChange(GBButton button, bool isPressed) = 0;
};

#endif // IGAMEPAD_OBSERVER_H