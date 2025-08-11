#define pot A1

#define enc1 2
#define enc2 3

#define en 11
#define mot1 4
#define mot2 5

#define PPR 1000

int theta = PPR/2;

int state1 = 0;
int state2 = 0;

int rot = 0; // 1 => CW

volatile int cnt1 = 0;
volatile int cnt2 = 0;

int error, prev;
float inte, diff, prev_inte;
//float kp = 0.0028, ki = 0.00056, kd = 0;
float kp = 0.014, ki = 0.0028, kd = 0;

float output;

float delta = 1.5;
float curr;

int found = 0;

float potval;
float angle;

float prevangle;

float PID() {
  inte = prev_inte +  ((error + prev) * delta * 0.5);
  diff = (error - prev) / delta;

  return kp * error + ki * inte + kd * diff;
}

void encoder1_int() {
  state1 = digitalRead(enc1);

  if (state1 == HIGH) {
    if (state2 == LOW) {
      rot = 2;
      cnt1--;
    } else {
      rot = 1;
      cnt1++;
    }
  } else {
    if (state2 == LOW) {
      rot = 1;
      cnt1++;
    } else {
      rot = 2;
      cnt1--;
    }
  }
}

void encoder2_int() {
  state2 = digitalRead(enc2);

  if (state2 == HIGH) {
    if (state1 == HIGH) {
      rot = 2;
      cnt2--;
    } else {
      rot = 1;
      cnt2++;
    }
  } else {
    if (state1 == LOW) {
      rot = 2;
      cnt2--;
    } else {
      rot = 1;
      cnt2++;
    }
  }
}

void setup() {
  pinMode(pot, INPUT);

  pinMode(mot1, OUTPUT);
  pinMode(mot2, OUTPUT);

  pinMode(enc1, INPUT);
  pinMode(enc2, INPUT);
  attachInterrupt(digitalPinToInterrupt(enc1), encoder1_int, CHANGE);
  attachInterrupt(digitalPinToInterrupt(enc2), encoder2_int, CHANGE);

  pinMode(en, OUTPUT);

  Serial.begin(9600);
}

void loop() {
  potval = analogRead(pot);
  angle = map(potval, 0, 705, 0, 360);

  theta = (int)(angle * PPR / 360.0);

  Serial.print("theta: ");
  Serial.println(theta);
  Serial.print("angle: ");
  Serial.println(angle);

  if (abs(angle - prevangle) > 5) {
    prevangle = angle;

    error = 0;
    prev = 0;
    inte = 0;
    diff = 0; 
    prev_inte = 0;
  }

  if (cnt1 >= PPR) {
    cnt1 -= PPR;
  }
  if (cnt1 <= -PPR) {
    cnt1 += PPR;
  }
  Serial.print("count: ");
  Serial.println(cnt1);
  //curr = (cnt1 * 360)/PPR;

  prev = error;
  error = theta - cnt1;

  Serial.print("error: ");
  Serial.println(error);
  if (abs(error) <= 5){
    analogWrite(en, 0);
    Serial.println("found!!");
    return;
  }

  output = PID();
  // Serial.print("OUTPUT: ");
  // Serial.println(output);
  
  if (output > 6) {
    output = 6;
    inte = prev_inte;
  }
  if (output <= -6) {
    output = -6;
    inte = prev_inte;
  }
  prev_inte = inte;


  float val = abs(output) * 255 / 6;
  // Serial.print("val: ");
  // Serial.println(val);
  val = constrain(val, 0, 255);

  if (output > 0) {
    digitalWrite(mot1, HIGH);
    digitalWrite(mot2, LOW);
  } else if (output < 0) {
    digitalWrite(mot1, LOW);
    digitalWrite(mot2, HIGH);
  } else {
    digitalWrite(mot1, LOW);
    digitalWrite(mot2, LOW);
  }
  analogWrite(en, val);

  delay(150);
}

