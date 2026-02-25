#pragma once
#include <cmath>
#include "ITempObserver.h"

class TempDataObserver : public ITempObserver {
private:
    float current_temp = 0.0f;
    bool current_warning = false;
    bool has_changed = false; // ★値が変化したかどうかのフラグ

public:
    void onUpdate(float temp, bool is_warning) override {
        // 前回の値と比較（0.01度以上の変化があれば「変化あり」とみなす）
        if (std::fabs(temp - current_temp) > 0.001f || is_warning != current_warning) {
            current_temp = temp;
            current_warning = is_warning;
            has_changed = true; // ★変化があったときだけ立てる
        }
    }

    // mainループ側から「変化あった？」と聞くための関数
    bool checkChanged() {
        if (has_changed) {
            has_changed = false; // ★一度確認したらフラグを下ろす（読み捨て）
            return true;
        }else{
            return false;
        }
    }

    float getTemp() const { return current_temp; }
    bool isWarning() const { return current_warning; }
};