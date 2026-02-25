#pragma once  // 二重定義ガード
// TempSubject.h
#include <vector>
#include <algorithm>
#include "ITempObserver.h"
#include "ITempCheckStrategy.h"

class TempSubject {
private:
    std::vector<ITempObserver*> observers;
    ITempCheckStrategy* strategy;

public:
    explicit TempSubject(ITempCheckStrategy* s) : strategy(s) {}

    void attach(ITempObserver* o) {
        observers.push_back(o);
    }

    // センサーから値を受け取ったと仮定して実行するメソッド
    void updateTemperature(float new_temp) {
        bool warning = strategy->isWarning(new_temp);
        for (auto observer : observers) {
            observer->onUpdate(new_temp, warning);
        }
    }

    // ゲームボーイ開発に向けた「スイッチ機能」用：戦略の動的入れ替え
    void setStrategy(ITempCheckStrategy* new_s) {
        strategy = new_s;
    }
};