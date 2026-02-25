#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "TempSubject.h"
#include "HighTempStrategy.h"

// 偽物のObserver（通知が来たか監視する）
class MockObserver : public ITempObserver {
public:
    MOCK_METHOD(void, onUpdate, (float temperature, bool is_warning), (override));
};

TEST(ObserverPatternTest, BoundaryWarningCheck) {
    HighTempStrategy strategy;      //ストラテジーはとりあえず30度超えの警告
    TempSubject subject(&strategy); //サブジェクト（通知側）に30度越えのストラテジーを登録
    MockObserver oled;

    subject.attach(&oled);          // 監視員を登録

    // 1. 29.99度：警告なし(false)で通知が1回飛ぶはず
    EXPECT_CALL(oled, onUpdate(29.99f, false)).Times(1);
    subject.updateTemperature(29.99f);

    // 2. 30.01度：警告あり(true)で通知が1回飛ぶはず
    EXPECT_CALL(oled, onUpdate(30.01f, true)).Times(1);
    subject.updateTemperature(30.01f);
}