#include "SampleManager.hpp"

namespace DrumKit {

  SampleManager* m_instanceSingleton = nullptr;

  SampleManager::SampleManager ( ) { }

  SampleManager *SampleManager::getInstance ( ) {
    return (!m_instanceSingleton) ?
      m_instanceSingleton = new SampleManager() :
      m_instanceSingleton;
  }

  void SampleManager::addSample (Sample *sample) {
    samples.push_back(sample);
  }

  Sample *SampleManager::selectSample (std::string name) {
    for (Sample *sample : samples) {
      if (sample->name == name) {
        return sample;
      }
    }

    return nullptr;
  }

  float SampleManager::step (SampleManagerContext *ctx, float tune, uint32_t sampleRate) {
    if (ctx->sample == nullptr || ctx->currentPosition < 0 || ctx->currentPosition + tune >= ctx->sample->length) {
      return 0.0f;
    }

    double adjust = ((double) ctx->sample->sampleRate / (double) sampleRate) * tune;

    ctx->currentPosition += adjust;

    // the position can move further than tune at low sample rates, or backwards
    // with a negative tune, so check where we ended up before reading.  this is
    // written so that NaN is rejected as well
    if (!(ctx->currentPosition >= 0 && ctx->currentPosition < ctx->sample->length)) {
      return 0.0f;
    }

    uint64_t index = (uint64_t) ctx->currentPosition;
    double mantissa = ctx->currentPosition - index;

    // there is nothing before the first value, fade in from silence
    float f1 = (index == 0) ? 0.0f : ctx->sample->values[index - 1];
    float f2 = ctx->sample->values[index];

    return f1 + ((f2 - f1) * mantissa);
  }

};
