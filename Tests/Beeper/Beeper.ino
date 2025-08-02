/*

*/
#include "pitches.h"

int pin_beeper = 33;

// notes in the melody:
int melody[] = {
  NOTE_C5, NOTE_G4, NOTE_G4, NOTE_A4, NOTE_G4, 0, NOTE_B4, NOTE_C5
};

// note durations: 4 = quarter note, 8 = eighth note, etc.:
int noteDurations[] = {
  4, 8, 8, 4, 4, 4, 4, 4
};

void setup()
{
  Serial.begin(115200);
  delay(150);
  Serial.println("SparkFun beeper");

//  pinMode(pin_beeper, OUTPUT);
//  analogWrite(pin_beeper, 0);
}

void loop()
{
  if (Serial.available())
  {
    byte incoming = Serial.read();
    if (incoming == 'r')
    {
      ESP.restart();
    }
    else if (incoming == 'a')
    {
      // iterate over the notes of the melody:
      for (int thisNote = 0; thisNote < 8; thisNote++) {

        // to calculate the note duration, take one second divided by the note type.
        //e.g. quarter note = 1000 / 4, eighth note = 1000/8, etc.
        int noteDuration = 1000 / noteDurations[thisNote];
        tone(pin_beeper, melody[thisNote], noteDuration);

        // to distinguish the notes, set a minimum time between them.
        // the note's duration + 30% seems to work well:
        int pauseBetweenNotes = noteDuration * 1.30;
        delay(pauseBetweenNotes);
        // stop the tone playing:
        noTone(pin_beeper);
      }
    }
    else if (incoming == 'b')
    {
      analogWrite(pin_beeper, 100);
    }
    else if (incoming == 'z')
    {
      analogWrite(pin_beeper, 0);
    }

  }
}
