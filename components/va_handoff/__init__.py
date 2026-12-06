"""va_handoff: start an ESPHome voice assistant run from an outside trigger, with the buffered wake word audio.

The component has no configuration and generates no code of its own. Loading it makes va_handoff.h available to
lambdas: va_handoff::mark_detection(id(<voice_assistant id>), "<wake word id>", <late_ms>).
"""
import esphome.config_validation as cv

CODEOWNERS = ["@xpenno255"]
DEPENDENCIES = ["voice_assistant"]

CONFIG_SCHEMA = cv.Schema({})


async def to_code(config):
    pass
