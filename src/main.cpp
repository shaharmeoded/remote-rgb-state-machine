#include <Arduino.h>
#include <IRremote.hpp>

#define BLUE 4
#define GREEN 5
#define RED 6
#define ON 8
#define IR_RECEIVE_PIN 11

int redValue = 0;
int greenValue = 0;
int blueValue = 0;
int colorChoice = -1;
bool onValue = false;

void onInput();
void translateIR();

void setup()
{
  pinMode(RED, OUTPUT);
  pinMode(GREEN, OUTPUT);
  pinMode(BLUE, OUTPUT);
  pinMode(ON, OUTPUT);
  digitalWrite(RED, LOW);
  digitalWrite(GREEN, LOW);
  digitalWrite(BLUE, LOW);
  digitalWrite(ON, LOW);

  Serial.begin(9600);
  Serial.println("IR Receiver Ready (IRremote v4)");
  IrReceiver.begin(IR_RECEIVE_PIN);
}

void loop()
{
  if (IrReceiver.decode())
  {
    if (!(IrReceiver.decodedIRData.flags & IRDATA_FLAGS_IS_REPEAT))
    {
      translateIR();
    }
    IrReceiver.resume();
  }
}

void onInput()
{
  if (!onValue)
  {
    Serial.println("POWER ON");
    digitalWrite(ON, HIGH);
    analogWrite(RED, redValue);
    analogWrite(GREEN, greenValue);
    analogWrite(BLUE, blueValue);
    onValue = true;
  }
  else
  {
    Serial.println("POWER OFF");
    digitalWrite(ON, LOW);
    analogWrite(RED, 0);
    analogWrite(GREEN, 0);
    analogWrite(BLUE, 0);
    onValue = false;
  }
}

void translateIR()
{
  uint16_t cmd = IrReceiver.decodedIRData.command;

  // חסימת כל הפקודות מלבד POWER כשהמערכת כבויה
  if (!onValue && cmd != 0x45)
  {
    return;
  }

  switch (cmd)
  {
    case 0x45: // POWER
      onInput();
      break;

    case 0x47: // FUNC/STOP
      Serial.println("FUNC/STOP");
      break;

    case 0x46: // Color Value+
      switch (colorChoice)
      {
        case BLUE:
          if (blueValue < 255)
          {
            blueValue += 51;
            Serial.print("blue at: ");
            Serial.println(blueValue / 51);
            analogWrite(BLUE, blueValue);
          }
          else
          {
            Serial.println("blue at max");
          }      
          break;
        case GREEN:
          if (greenValue < 255)
          {
            greenValue += 51;
            Serial.print("green is: ");
            Serial.println(greenValue / 51);
            analogWrite(GREEN, greenValue);
          }
          else
          {
            Serial.println("green at max");
          }
          break;
        case RED:
          if (redValue < 255)
          {
            redValue += 51;
            Serial.print("red is: ");
            Serial.println(redValue / 51);
            analogWrite(RED, redValue);
          }
          else
          {
            Serial.println("red at max");
          }
          break;
        default:
          Serial.println("Please pick color");
      }
      break;

    case 0x44: // FAST BACK
      Serial.println("FAST BACK");
      break;

    case 0x40: // PAUSE
      Serial.println("PAUSE");
      break;

    case 0x43: // FAST FORWARD
      Serial.println("FAST FORWARD");
      break;

    case 0x07: // DOWN
      Serial.println("DOWN");
      break;

    case 0x15: // Color Value-
      switch (colorChoice)
      {
        case BLUE:
          if (blueValue > 0)
          {
            blueValue -= 51;
            Serial.print("blue at: ");
            Serial.println(blueValue / 51);
            analogWrite(BLUE, blueValue);
          }
          else
          {
            Serial.println("blue at min");
          }      
          break;
        case GREEN:
          if (greenValue > 0)
          {
            greenValue -= 51;
            Serial.print("green is: ");
            Serial.println(greenValue / 51);
            analogWrite(GREEN, greenValue);
          }
          else
          {
            Serial.println("green at min");
          }
          break;
        case RED:
          if (redValue > 0)
          {
            redValue -= 51;
            Serial.print("red is: ");
            Serial.println(redValue / 51);
            analogWrite(RED, redValue);
          }
          else
          {
            Serial.println("red at min");
          }
          break;
        default:
          Serial.println("Please pick color");
      }
      break;

    case 0x09: // UP
      Serial.println("UP");
      break;

    case 0x19: // EQ
      Serial.println("EQ");
      break;

    case 0x0D: // ST/REPT
      Serial.println("ST/REPT");
      break;

    case 0x16: // 0 - No Choice
      colorChoice = -1;
      Serial.println("No Color Selected");
      break;

    case 0x0C: // 1 - Blue
      colorChoice = BLUE;
      Serial.println("Chose Blue");
      break;

    case 0x18: // 2 - Green
      colorChoice = GREEN;
      Serial.println("Chose Green");
      break;

    case 0x5E: // 3 - Red
      colorChoice = RED;
      Serial.println("Chose Red");
      break;

    case 0x08: // 4
      Serial.println("4");
      break;

    case 0x1C: // 5
      Serial.println("5");
      break;

    case 0x5A: // 6
      Serial.println("6");
      break;

    case 0x42: // 7
      Serial.println("7");
      break;

    case 0x52: // 8
      Serial.println("8");
      break;

    case 0x4A: // 9
      Serial.println("9");
      break;

    default:
      Serial.print("Other button: 0x");
      Serial.println(cmd, HEX);
      break;
  }

  delay(200);
}