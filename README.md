# esphome-va-handoff

Start an ESPHome voice assistant run from an **outside trigger**, and still hand Home Assistant the audio the
device had already buffered.

## Why

With `wake_word_audio` configured, an ESPHome voice satellite keeps the last second and a half of microphone audio.
When its own `micro_wake_word` fires, it sends that audio with the run, so Home Assistant (2026.12, "Next-generation
voice") can verify the wake word and start the command exactly where the wake word ends.

A run started any other way (`voice_assistant.start` from an API action, a button) sends none of it: the command
starts wherever the trigger happened to arrive, and a request spoken straight after the wake word loses its first
word.

This component lets another device be the ears for the wake word. In the setup it was written for, an Echo Dot
detects "Alexa" and a reSpeaker XVF3800 next to it supplies the audio: Home Assistant calls an action on the
reSpeaker, which starts a run that includes its buffered audio.

## How

`voice_assistant` keeps the latest detection in a protected member and only sends the buffer when that detection
is under a second old. `va_handoff::mark_detection()` writes that member. It reaches it through an explicit
template instantiation, which C++ allows to name a non-public member, so nothing in ESPHome is copied or patched.
If ESPHome renames the member, the build fails with a compile error.

## Use

Add the package to a device that already has `voice_assistant` with `wake_word_audio`:

```yaml
packages:
  va_handoff:
    url: https://github.com/xpenno255/esphome-va-handoff
    ref: v1.0.0
    files:
      - packages/external-wake.yaml
```

It adds the component and an API action, `external_wake`, with two arguments:

| Argument | Meaning |
| --- | --- |
| `wake_word` | The phrase reported for the run. Home Assistant verifies this phrase. |
| `late_ms` | How long ago the wake word ended, in milliseconds. Audio since then is treated as the command. |

The action does nothing while the microphone mute switch is on or a run is in progress.

The package assumes the ids used by the formatBCE reSpeaker firmware (`va`, `mic_mute_switch`). Override the
substitutions at the top of `packages/external-wake.yaml` for another device.

To use only the component:

```yaml
external_components:
  - source: github://xpenno255/esphome-va-handoff@v1.0.0
    components: [va_handoff]

va_handoff:
```

and call `va_handoff::mark_detection(id(va), "alexa", 0);` in a lambda right before `voice_assistant.start`.

## Status

Compiles with ESPHome 2026.11.2 on an ESP32-S3. Experimental: written for one household's setup.
