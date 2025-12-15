#include "apiclient.h"
#include <unistd.h>

#include <iostream>
#include <cassert>

void dumpvec(const std::vector<char>& vec)
{
  for(const auto& val: vec)
    std::cout << +val << "(" << val << ")" << " ";
  std::cout << std::endl;
}

void api_test()
{
  API::Client client;

  // Setting a param as string
  client.setParamStr("drive", "enable", "false");
  
  // Getting param as float
  float torque = client.getParam<float>("drive", "targetTorque");
  
  // Setting a float param
  client.setParam<float>("drive", "targetTorque", (torque > 0) ? -100 : 100);

  // getting vector<string> of present devices
  auto devices = client.listDevices();

  for (const auto& device: devices)
  {
    std::cout << "@" << device << ": " << std::endl;
    
    // getting vector<string> of device params
    auto params = client.listParams(device);

    for (const auto& param: params)
    {
      // Getting the param as generic string
      std::string valueStr = client.getParamStr(device, param);

      std::cout << " - " << param << " = " << valueStr << std::endl;
    }
      
    std::cout << std::endl;
  }

  // Invoking void(void)
  client.invokeStr("SigGen", "step");
  
  // Invoking void(float) in string form
  client.invokeStr("SigGen", "chirp", "0.1");

  // Invoking bool(uint) in string form
  std::cout << client.invokeStr("drive", "calibrate", "10") << std::endl;

  sleep(1);
  client.setParam<float>("drive", "targetTorque", (torque > 0) ? -100 : 100);

  auto samples = client.getSamples();

  for(const auto& sample: samples)
    dumpvec(sample);
}

void drive_test()
{
  API::Client onb;

  onb.setParam<bool>("drive", "enable", false);
  
  std::cout << "Setting up..." << std::endl;
  assert(onb.getParam<bool>("drive", "enable") == false);
  onb.setParamStr("drive", "mode", "02");
  onb.setParam<bool>("drive", "enable", true);
  std::cout << "Status: " << onb.getParamStr("drive", "status") << std::endl;
  sleep(1);

  std::cout << "Moving forward for 3s..." << std::endl;
  onb.setParam<float>("drive", "targetTorque", 100);
  sleep(3);

  std::cout << "Moving backward for 3s..." << std::endl;
  onb.setParam<float>("drive", "targetTorque", -100);
  sleep(3);

  onb.setParam<float>("drive", "targetTorque", 0);
}

void analyzer_test(float duration)
{
  API::Client onb;

  onb.setParam<bool>("drive", "enable", false);
  
  std::cout << "Setting up..." << std::endl;
  assert(onb.getParam<bool>("drive", "enable") == false);
  onb.setParamStr("drive", "mode", "02");
  onb.setParam<bool>("drive", "enable", true);
  std::cout << "Status: " << onb.getParamStr("drive", "status") << std::endl;
  sleep(1);

  onb.setParam<float>("Analyzer", "freqStart", 10);
  onb.setParam<float>("Analyzer", "freqEnd", 1000);
  onb.setParam<float>("Analyzer", "duration", duration);

  std::cout << onb.invokeStr("Analyzer", "set input", "torque") << std::endl;
  onb.setParam<float>("Analyzer", "targetAmplitude", 200);

  onb.setAGRequest("drive", 100, {"speed", "torque"});
  sleep(1);
  onb.invokeStr("Analyzer", "start/stop");

  sleep(duration);

  auto samples = onb.getSamples();

  for(const auto& sample: samples)
        dumpvec(sample);
}

int main(int argc, char** argv)
{
  size_t ntest;
  if (argc == 1)
    ntest = 0;
  else
    ntest = std::stoull(argv[1]);

  switch (ntest)
  {
  case 0:
    api_test();
    break;
  
  case 1:
    drive_test();
    break;
  
  case 2:
    analyzer_test(5);
    break;

  default:
    break;
  }
  return 0;
}