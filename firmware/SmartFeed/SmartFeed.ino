#define RGB_PIN 38

enum FeederState {
    IDLE,
    DISPENSING,
    VERIFYING,
    ERROR
};

FeederState currentState = IDLE;

void setColor(int red, int green, int blue) {
    rgbLedWrite(RGB_PIN, green, red, blue);
}

void updateLED() {

    switch (currentState) {

        case IDLE:
            setColor(0, 30, 0);
            break;

        case DISPENSING:
            setColor(30, 30, 0);
            break;

        case VERIFYING:
            setColor(0, 0, 30);
            break;

        case ERROR:
            setColor(30, 0, 0);
            break;
    }
}

void printStatus() {

    switch (currentState) {

        case IDLE:
            Serial.println("Current state: IDLE");
            break;

        case DISPENSING:
            Serial.println("Current state: DISPENSING");
            break;

        case VERIFYING:
            Serial.println("Current state: VERIFYING");
            break;

        case ERROR:
            Serial.println("Current state: ERROR");
            break;
    }
}

void processCommand(String command) {

    if (command == "STATUS") {
        printStatus();
        return;
    }

    if (command == "FEED" && currentState == IDLE) {
        currentState = DISPENSING;
    }

    else if (command == "VERIFY" && currentState != ERROR) {
        currentState = VERIFYING;
    }

    else if (command == "SUCCESS" && currentState == VERIFYING) {
        currentState = IDLE;
    }

    else if (command == "JAM" &&
            (currentState == DISPENSING || currentState == VERIFYING)) {
        currentState = ERROR;
    }

    else if (command == "RESET") {
        currentState = IDLE;
    }

    else {
        Serial.println("Invalid command or state transition");
        printStatus();
        return;
    }

    updateLED();
    printStatus();
}

void setup() {
    Serial.begin(115200);
    delay(2000);

    updateLED();
}

void loop() {

    if (Serial.available() > 0) {

        String command = Serial.readStringUntil('\n');

        command.trim();
        command.toUpperCase();

        Serial.print("Command received: ");
        Serial.println(command);

        processCommand(command);
    }
}