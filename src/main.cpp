#include "mbed.h"
#include "state_comms.h"

CAN can1(PA_11, PA_12);
CAN can2(PB_12, PB_13);

BufferedSerial pc(USBTX, USBRX, 115200);
StateComms comms(PA_9, PA_10, 2, 9600); // tx, rx, 送信するデータ数, ボーレート

bool can_status[2] = {false}; // can死んでるか, 1: can1, 2: can2, false: 生きてる, true: 死んでる
int can_error_count[2] = {0};
int send_counter = 0;

int main() {
    mbed::HighResClock::time_point now_time = HighResClock::now ();
    mbed::HighResClock::time_point curr_time = HighResClock::now ();

    printf("start\n");

    while (true) {
        now_time = HighResClock::now ();
        // canの状態を更新
        CANMessage msg1;
        CANMessage msg2;
        if (now_time - curr_time >= 1ms) { // 1000Hz
            curr_time = now_time;
            if (can1.write(msg1)) {
                can_error_count[0] = 0;
            } else {
                can_error_count[0]++;
            }
            if (can2.write(msg2)) {
                can_error_count[1] = 0;
            } else {
                can_error_count[1]++;
            }
            can_status[0] = (can_error_count[0] > 300);
            can_status[1] = (can_error_count[1] > 300);

            // 送信
            send_counter++;
        }
        if (send_counter >= 100) { // 10Hz
            send_counter = 0;
            comms.send(can_status);
            printf("sended\n");
        }
            // comms.send(can_status);
        // // 受信
        // bool received_status[2];
        // bool can_ok[2] = {false}; // false: can生きてる, true: can死んでる
        // if (comms.read(received_status)) {
        //     can_ok[0] = received_status[0];
        //     can_ok[1] = received_status[1];
        // }
    }
}