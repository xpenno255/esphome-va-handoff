// Lets something other than the on-device wake word engine start a voice run WITH the audio the reSpeaker had
// already buffered (ESPHome "wake word audio"), so Home Assistant can verify the wake word in it and start the
// command where the wake word ends.
//
// ESPHome only sends that buffer when its own micro_wake_word has just fired: voice_assistant keeps the last
// detection in a protected member and request_start() checks it is under a second old. This header writes that
// member from outside. It reaches it through an explicit template instantiation, which the C++ standard lets name
// a non-public member; nothing in ESPHome is copied or patched, so it follows ESPHome updates as long as the
// member keeps its name and type (a rename is a compile error, not a silent change).
//
// Loaded as an ESPHome external component (`va_handoff:`), which puts this header in reach of YAML lambdas.
#pragma once

#include <string>
#include "esphome/components/voice_assistant/voice_assistant.h"
#include "esphome/core/hal.h"

#ifdef USE_VOICE_ASSISTANT_WAKE_WORD_AUDIO
namespace va_handoff {

template<typename Tag, typename Tag::type Member> struct Access {
  friend typename Tag::type get(Tag) { return Member; }
};

struct DetectionTag {
  using type = esphome::voice_assistant::WakeWordDetection esphome::voice_assistant::VoiceAssistant::*;
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wnon-template-friend"
  friend type get(DetectionTag);
#pragma GCC diagnostic pop
};

template struct Access<DetectionTag, &esphome::voice_assistant::VoiceAssistant::detection_>;

// Record a wake word detection "now", as micro_wake_word would have. Call it right before voice_assistant.start.
// late_ms: how long ago the wake word really ended (the trigger's travel time); the command audio since then is
// then kept apart from the wake word audio.
inline void mark_detection(esphome::voice_assistant::VoiceAssistant *va, const std::string &id, uint32_t late_ms = 0) {
  auto &detection = va->*get(DetectionTag());
  detection.id = id;
  detection.probability = 1.0f;
  detection.probability_cutoff = 0.0f;
  uint32_t now = esphome::millis();
  detection.detected_at = (now > late_ms) ? now - late_ms : 1;
}

}  // namespace va_handoff
#endif
