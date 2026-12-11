#include "User.h"

void user_wait(){
    Serial.println("[enter] to continue ");
    while (Serial.read() != '\n') {
        while (Serial.available() == 0) {}
    }
}
