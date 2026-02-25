#pragma once  // 二重定義ガード

// ITempCheckStrategy.h
class ITempCheckStrategy {
public:
    virtual ~ITempCheckStrategy() = default;
    virtual bool isWarning(float temp) = 0;
};

