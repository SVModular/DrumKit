#include "CR78.hpp"

#include <cstring>

CR78Module::CR78Module( ) {
  config(NUM_PARAMS, NUM_INPUTS, NUM_OUTPUTS, NUM_LIGHTS);
  configParam(DRUM_PARAM, 1.0, 7.0, 3.0, "Sample");
  configParam(DRUM_PARAM + 1, 1.0, 7.0, 3.0, "Sample");

  configParam(TUNE_PARAM, 0.2, 1.8, 1, "Playback Speed", "x");
  configParam(TUNE_PARAM + 1, 0.2, 1.8, 1, "Playback Speed", "x");

  numModules = 2;

  setupSamples();
}

uint8_t CR78Module::sampleId(uint8_t which) {
  return (uint8_t) paramValue(DRUM_PARAM + which, DRUM_CV + which, 1, numSamples);
}

void CR78Module::setupSamples() {
  numSamples = 7;
  char name[32];

  for (uint8_t i = 0; i < numSamples; i++) {
    sprintf(name, "cr78-%02d", i + 1);
    samples[i] = sampleManager->selectSample(name);
  }
}
