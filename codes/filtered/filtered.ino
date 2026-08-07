// ================================================
// Y1706 Pulse Sensor - Arduino Uno
// A0 = Raw signal
// A1 = Hardware filtered signal (non-inverting op-amp)
// A2 = Hardware filtered + amplified signal
// BPM detection runs on digitally amplified filtered signal
// Serial Plotter fixed scale: 0 - 2000
// ================================================

const int RAW_PIN      = A0;
const int FILTERED_PIN = A1;
const int AMPFILT_PIN  = A2;

int rawSignal      = 0;
int filteredSignal = 0;
int ampFiltSignal  = 0;

// --------------------------------
// Digital Amplifier
// Amplifies filteredSignal 10x around ADC midpoint (512)
// Clamped to 0-1023 to prevent overflow
// --------------------------------

const int   ADC_MIDPOINT  = 512;
const float DIGITAL_GAIN  = 10.0;
int digitalCodedFiltered  = 0;

int ThresholdHigh = 570;
int ThresholdLow  = 530;

bool rising = false;

int bpm = 0;

unsigned long lastBeatTime = 0;
unsigned long lastBPMPrint = 0;

void setup() {

  Serial.begin(9600);

  Serial.println("=== Pulse Sensor Ready ===");

  delay(1000);
}

void loop() {

  unsigned long now = millis();

  // --------------------------------
  // Read Signals
  // --------------------------------

  rawSignal      = analogRead(RAW_PIN);
  filteredSignal = analogRead(FILTERED_PIN);
  ampFiltSignal  = analogRead(AMPFILT_PIN);

  // --------------------------------
  // Digital Amplifier
  // AC-centered gain: shifts to midpoint, scales, shifts back
  // Clamp prevents wraparound artifact
  // --------------------------------

  int amplified = (int)((filteredSignal - ADC_MIDPOINT) * DIGITAL_GAIN) + ADC_MIDPOINT;
  digitalCodedFiltered     = map(amplified, -4608, 5632, 0, 1023);


  // --------------------------------
  // Serial Plotter Output
  // Fixed Y-axis Scaling Trick
  // --------------------------------

  Serial.print("Min:400");
  Serial.print(",");

  Serial.print("Max:1000");
  Serial.print(",");

  Serial.print("Raw:");
  Serial.print(rawSignal);
  Serial.print(",");

  Serial.print("Filtered:");
  Serial.print(filteredSignal);
  Serial.print(",");

  Serial.print("AmpFiltered:");
  Serial.print(ampFiltSignal);
  Serial.print(",");

  Serial.print("DigitalCoded:");
  Serial.println(digitalCodedFiltered);

  // --------------------------------
  // Beat Detection on DigitalCoded
  // --------------------------------

  if (digitalCodedFiltered > ThresholdHigh && !rising) {

    rising = true;

    unsigned long interval = now - lastBeatTime;

    if (interval > 333 && interval < 1500) {

      bpm = 60000 / interval;
    }

    lastBeatTime = now;
  }

  if (digitalCodedFiltered < ThresholdLow && rising) {

    rising = false;
  }

  // --------------------------------
  // Print BPM Every 1 Second
  // --------------------------------

  if (now - lastBPMPrint >= 1000) {

    lastBPMPrint = now;

    Serial.print(">>> BPM: ");
    Serial.println(bpm);
  }

  delay(10);
}