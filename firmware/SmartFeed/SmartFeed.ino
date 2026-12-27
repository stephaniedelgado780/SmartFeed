#define RGB_PIN 38
#define DISPENSE_TIME 3000UL
#define VERIFY_TIME 2000UL

#define TARGET_WEIGHT 20.0
#define PORTION_WEIGHT 5.0
#define MAX_ATTEMPTS 6

enum FeederState {
    IDLE,
    DISPENSING,
    VERIFYING,
    ERROR
};

FeederState currentState = IDLE;

unsigned long stateStartTime = 0;

float bowlWeight = 5.0;
float startingWeight = 0.0;
float dispensedWeight = 0.0;

int attempts = 0;

float readWeight() {
    return bowlWeight;
}

void rotateMotor() {
    bowlWeight += PORTION_WEIGHT;
}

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

        startingWeight = readWeight();
        dispensedWeight = 0.0;
        attempts = 0;

        Serial.print("Starting weight: ");
        Serial.println(startingWeight);

        Serial.print("Target portion: ");
        Serial.println(TARGET_WEIGHT);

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

                rotateMotor();
                attempts++;

                Serial.print("Attempt: ");
                Serial.println(attempts);

                changeState(VERIFYING);
            }

            break;

        case VERIFYING:

            if (elapsedTime >= VERIFY_TIME) {

                dispensedWeight = readWeight() - startingWeight;

                Serial.print("Dispensed: ");
                Serial.print(dispensedWeight);
                Serial.println(" g");

                if (dispensedWeight >= TARGET_WEIGHT) {
                    Serial.println("Successful feeding!");
                    changeState(IDLE);
                }

                else if (attempts >= MAX_ATTEMPTS) {
                    Serial.println("ERROR: Maximum attempts reached.");
                    changeState(ERROR);
                }

                else {
                    changeState(DISPENSING);
                }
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