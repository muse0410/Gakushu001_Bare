#include "ITempCheckStrategy.h"


// HighTempStrategy.h
class HighTempStrategy : public ITempCheckStrategy {
public:
    // 30.0度「より大きい」場合に警告とする仕様
    bool isWarning(float temp) override {
        return temp > 30.0f;
    }
};