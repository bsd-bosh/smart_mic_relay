#include <Arduino.h>

/* Pin Defines */
#define RELAY_A_OUT    7
#define RELAY_B_OUT    8
#define BTN_IN         4
#define SENSOR_IN      2

#define DEBOUNCE_COUNT 4

/* Forward Declarations */
static uint8_t _debounceCounter = 0;
static bool _relayState = false; 
static bool checkInputs();
static void setRelayState(const bool state);

void setup() 
{
  // Set output for debugging purposes
  Serial.begin(9600);
  
  // Set up inputs
  pinMode(SENSOR_IN, INPUT_PULLUP);
  pinMode(BTN_IN, INPUT_PULLUP);
  pinMode(RELAY_A_OUT, OUTPUT);
  pinMode(RELAY_B_OUT, OUTPUT);

  // Trigger initial relay state
  _relayState = true;
  setRelayState(false);
}

void loop() 
{
  // Loop and pass sensor inputs to relay state
  setRelayState(checkInputs());
  delay(50);
}

/* Private function defines */
/** 
 * @brief This function checks the incoming sensor state or button 
 *        and spits out a relay on/off signal 
 */
inline static bool checkInputs() 
{
  return (digitalRead(BTN_IN) == LOW || digitalRead(SENSOR_IN) == LOW);
}

/**
 * @brief This function sets the relay state and the static local mirror value
 */
static void setRelayState(const bool state)
{
  // Only trigger on transitions
  if (!state && _relayState) { // Turn off
    digitalWrite(RELAY_A_OUT, HIGH);
    digitalWrite(RELAY_B_OUT, HIGH); 
    Serial.println("Relay off signal");
    _debounceCounter = 0; 
    _relayState = false;
  } else if (state && !_relayState) { // Turn on
    if (_debounceCounter >= DEBOUNCE_COUNT) {
      digitalWrite(RELAY_A_OUT, LOW);
      digitalWrite(RELAY_B_OUT, LOW); 
      Serial.println("Relay on signal");
      _relayState = true;
    } else {
      _debounceCounter++; // Don't want this to overflow 
    }
  }
}

