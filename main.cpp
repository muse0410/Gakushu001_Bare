#include <stdio.h>
#include <vector>
#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include "hardware/uart.h"
#include "TextRenderer/TextRenderer.h" // 文字表示にはこれが必要
#include "SensorBase_Temp.h"
#include "PicoI2C.h"
#include "pico/cyw43_arch.h" // 無線チップ制御用ライブラリ

#include "InputManager.h"   //スイッチ監視用
#include "IGamepadObserver.h"

#include "ssd1306.h" // LEDライブラリ
#include "sht31.h"  // 温度センサ

#include "HighTempStrategy.h"
#include "TempSubject.h"
#include "TempDataObserver.h"

// I2C defines
// This example will use I2C0 on GPIO8 (SDA) and GPIO9 (SCL) running at 400KHz.
// Pins can be changed, see the GPIO function select table in the datasheet for information on GPIO assignments
#define I2C_PORT i2c0
#define I2C_SDA 8
#define I2C_SCL 9

// OLED設定
#define OLED_ADDR 0x3C
#define OLED_WIDTH 128
#define OLED_HEIGHT 64

// UART defines
// By default the stdout UART is `uart0`, so we will use the second one
#define UART_ID uart1
#define BAUD_RATE 115200

// Use pins 4 and 5 for UART1
// Pins can be changed, see the GPIO function select table in the datasheet for information on GPIO assignments
#define UART_TX_PIN 4
#define UART_RX_PIN 5

// LEDピン設定
// const uint LED_PIN = PICO_DEFAULT_LED_PIN;

// 周期タイマー用のコールバック関数
bool repeating_timer_callback(struct repeating_timer *t) {
    static bool led_state = false;
    led_state = !led_state;

    if(led_state == true){
        cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, 1);
    }else{
        cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, 0);
    }
    // TeraTermへの送信
    printf("Timer Tick: LED is %s\n", led_state ? "ON" : "OFF");
    return true; 
}
#if 1

class DebugInputHandler : public IGamepadObserver {
public:
    void onButtonChange(GBButton button, bool isPressed) override {
        // 押された瞬間（isPressed == true）だけ表示する
        if (isPressed) {
            const char* name = "";
            switch(button) {
                case GBButton::Button_A:      name = "A"; break;
                case GBButton::Button_B:      name = "B"; break;
                case GBButton::Button_UP:     name = "UP"; break;
                case GBButton::Button_DOWN:   name = "DOWN"; break;
                case GBButton::Button_LEFT:   name = "LEFT"; break;
                case GBButton::Button_RIGHT:  name = "RIGHT"; break;
                case GBButton::Button_START:  name = "START"; break;
                case GBButton::Button_SELECT: name = "SELECT"; break;
            }
            printf("Button %s is Pressed!\n", name);
        }
    }
};
#else
// 画面制御を担当するクラス (Observerの実装)
class ScreenController : public IGamepadObserver {
private:
    pico_ssd1306::SSD1306* _display;
public:
    ScreenController(pico_ssd1306::SSD1306* display) : _display(display) {}

    // ボタンの状態が変わった時に自動で呼ばれる
    void onButtonChange(GBButton button, bool isPressed) override {
        _display->clear();
        
        if (isPressed) {
            // 押されたボタンに応じて表示を変える
            // GBButtonの定義に合わせて適宜修正してください
            char buf[32];
            snprintf(buf, sizeof(buf), "PUSH: %d", static_cast<int>(button));
            drawText(_display, font_8x8, buf, 0, 0);
        } else {
            drawText(_display, font_8x8, "READY...", 0, 0);
        }
        
        _display->sendBuffer();
    }
};
#endif
// ... (前略：includeやdefineはそのまま) ...

int main()
{
    stdio_init_all();

 // 無線チップ（とLED）の初期化
    if (cyw43_arch_init()) {
        printf("Wi-Fi init failed\n");
        return -1;
    }

    // 温度監視オブザーバーパターンの組み立て
    HighTempStrategy strategy;
    TempSubject subject(&strategy);
    TempDataObserver dataObs; // データを預かる役

    subject.attach(&dataObs); // オブザーバー登録

    // I2C Initialisation. Using it at 400Khz.
    i2c_init(I2C_PORT, 400*1000);
    
    gpio_set_function(I2C_SDA, GPIO_FUNC_I2C);
    gpio_set_function(I2C_SCL, GPIO_FUNC_I2C);
    gpio_pull_up(I2C_SDA);
    gpio_pull_up(I2C_SCL);

    // --- 【追加・変更箇所】 ---
        
    // 周期タイマーの設定（500msごと）
    struct repeating_timer timer;
    add_repeating_timer_ms(1000, repeating_timer_callback, NULL, &timer);

    // 1. 本物のI2C操作クラスを作る（TDD版で定義したもの）
    PicoI2C real_i2c(I2C_PORT);

    // 2. SHT31に、この「本物のI2C」の住所を渡す
    SensorBase_Temp* mySensor = new SHT31(&real_i2c, 0x44);
        // Set up our UART
    uart_init(UART_ID, BAUD_RATE);
    // Set the TX and RX pins by using the function select on the GPIO
    // Set datasheet for more information on function select
    gpio_set_function(UART_TX_PIN, GPIO_FUNC_UART);
    gpio_set_function(UART_RX_PIN, GPIO_FUNC_UART);

    // Use some the various UART functions to send out data
    // In a default system, printf will also output via the default UART

    // Send out a string, with CR/LF conversions
    uart_puts(UART_ID, " Hello, UART!\n");
    
    // For more examples of UART use see https://github.com/raspberrypi/pico-examples/tree/master/uart

    // OLEDの初期化
    // ライブラリの仕様に合わせてインスタンスを作成
    pico_ssd1306::SSD1306 display(I2C_PORT, OLED_ADDR, pico_ssd1306::Size::W128xH64);

    // 入力管理クラスを作成
    InputManager inputManager;
#if 1
    // デバッグ用ハンドラを登録
    DebugInputHandler debugHandler;
    inputManager.addObserver(&debugHandler);
#else
    ScreenController controller(&display);
    // ★ ここでオブザーバー登録！
    // input（InputManager）の中にある observers リストに 
    // controller（ScreenController）の住所（ポインタ）を渡します。
    inputManager.addObserver(&controller);
#endif

    // OLED表示の初期化
    display.clear();
    drawText(&display, font_8x8, "PICO 2 MONITOR", 0, 0);

    while (true) {
#if 1
        // 入力状態の監視と通知の実行
        inputManager.update();

        // 10ms待機 (約100fpsのレスポンス)
        sleep_ms(10);
#else
        ///////////////// 温度センサの処理 /////////////////
        // 2. 使うときは SensorBase_Temp 型として扱う
        // もしセンサーをBME280に変えても、この下の行は1文字も変えなくてOK！
        SensorData result = mySensor->read();
        
        if (result.success) {
            // ★通知を送る
            // これにより、内部でStrategy判定が行われ、dataObsに値が入ります
            subject.updateTemperature(result.temperature);
            printf("Temp: %.1f\n", result.temperature);


            // ★変化があった時だけ、重い処理（画面更新）を行う
            if (dataObs.checkChanged()) {
                printf("表示を更新します: %.2f C\n", dataObs.getTemp());
                // dataObs から最新の状態を取り出して使う
                float temp = dataObs.getTemp();
                bool warning = dataObs.isWarning();
                // 文字列を作ってOLEDに表示
                char temp_str[16];
                
                display.clear();
                drawText(&display, font_8x8, "PICO 2 MONITOR", 0, 0);
                sprintf(temp_str, "Temp: %.1f C", temp);
                drawText(&display, font_8x8, temp_str, 0, 16);

                // --- 警告 ---
                // TDDで検証済みのフラグをそのまま使う！
                if (warning) {
                    sprintf(temp_str, "!!! WARNING !!!");
                    drawText(&display, font_8x8, temp_str, 0, 32);
                }
            }
        } else {
            drawText(&display, font_8x8, "Temp: ERROR", 0, 32);
        }

        display.sendBuffer();
        sleep_ms(1000);
#endif
    }
}