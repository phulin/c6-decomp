#pragma once

#include "Platform/Memory.hpp"
#include "Telemetry/TagData.hpp"

namespace Platform {
char* strcpy(char* destination, const char* source);
}

namespace Telemetry {

// Linux XP2 RVA 0x21e40e0
inline TagData::Value::Value() : m_type(Type::Empty) {
    Platform::memset(&m_value, 0, sizeof(m_value));
    Platform::memset(m_name, 0, sizeof(m_name));
}

// Linux XP2 RVA 0x21e3ce0
inline TagData::TagData(uint sendFlags) : m_telemetrySendFlags(sendFlags) {
    Platform::memset(m_telemetryName, 0, sizeof(m_telemetryName));
    Platform::strcpy(m_telemetryType, "Event");
}

} // namespace Telemetry
