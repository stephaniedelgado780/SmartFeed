#define RGB_PIN 38
#define DISPENSE_TIME 3000UL
#define VERIFY_TIME 2000UL

enum FeederState {
    IDLE,
    DISPENSING,
    VERIFYING,
    ERROR
};

FeederState currentState = IDLE;

unsigned long stateStartTime = 0;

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

void changeState(FeederState newState) {

    currentState = newState;

    stateStartTime = millis();

    updateLED();

    printStatus();
}

void processCommand(String command) {

    if (command == "STATUS") {
        printStatus();
        return;
    }

    if (command == "FEED" && currentState == IDLE) {
        changeState(DISPENSING);
    }

    else if (command == "JAM" &&
            (currentState == DISPENSING ||
             currentState == VERIFYING)) {

        changeState(ERROR);
    }

    else if (command == "RESET") {
        changeState(IDLE);
    }

    else {
        Serial.println("Invalid command or state transition");
        printStatus();
    }
}

void updateFeeder() {

    unsigned long currentTime = millis();

    unsigned long elapsedTime = currentTime - stateStartTime;

    switch (currentState) {

        case IDLE:
            break;

        case DISPENSING:

            if (elapsedTime >= DISPENSE_TIME) {
                changeState(VERIFYING);
            }

            break;

        case VERIFYING:

            if (elapsedTime >= VERIFY_TIME) {
                Serial.println("Simulated feeding completed successfully!");
                changeState(IDLE);
            }

            break;

        case ERROR:
            break;
    }
}

void setup() {
    Serial.begin(115200);
    delay(2000);

    updateLED();
}

void loop() {

    static String command = "";
    static bool overflow = false;

    while (Serial.available() > 0) {

        char input = Serial.read();

        if (input == '\n') {

            if (overflow) {
                Serial.println("Command too long");
            }

            else {
                command.trim();
                command.toUpperCase();

                if (command.length() > 0) {
                    Serial.print("Command received: ");
                    Serial.println(command);

                    processCommand(command);
                }
            }

            command = "";
            overflow = false;
        }

        else if (input != '\r') {

            if (command.length() < 50) {
                command += input;
            }

            else {
                overflow = true;
            }
        }
    }

    updateFeeder();
}