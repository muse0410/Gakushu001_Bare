// ITempObserver.h
#pragma once

class ITempObserver {
public:
    virtual ~ITempObserver() = default;
    // 温度と警告状態が更新されたときに呼ばれる
    virtual void onUpdate(float temperature, bool is_warning) = 0;
};
