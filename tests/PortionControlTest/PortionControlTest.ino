#define TARGET_WEIGHT 20.0
#define PORTION_WEIGHT 5.0
#define MAX_ATTEMPTS 6

float bowlWeight = 5.0;
float startingWeight = 0.0;
float dispensedWeight = 0.0;

int attempts = 0;

float readWeight() {
    return bowlWeight;
}

void rotateMotor() {
    bowlWeight += PORTION_WEIGHT;
    attempts++;
}

void dispenseFood() {

    startingWeight = readWeight();
    dispensedWeight = 0.0;
    attempts = 0;

    while (dispensedWeight < TARGET_WEIGHT &&
           attempts < MAX_ATTEMPTS) {

        rotateMotor();

        dispensedWeight = readWeight() - startingWeight;

        Serial.print("Dispensed: ");
        Serial.print(dispensedWeight);
        Serial.println(" g");
    }

    if(dispensedWeight >= TARGET_WEIGHT) {
        Serial.println("Feeding successful!");
    }

    else {
        Serial.println("ERROR: Maximum attempts reached.");
    }

}

void setup() {
    Serial.begin(115200);
    delay(2000);

    dispenseFood();
}

void loop() {

}