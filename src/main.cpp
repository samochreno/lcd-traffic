#include <Arduino.h>

#include "Application.hpp"

void setup() 
{
  Serial.begin(9600);
  Traffic::Application::Start();
}

void loop() 
{
  Traffic::Application::Update();
}
