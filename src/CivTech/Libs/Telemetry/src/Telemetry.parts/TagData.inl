#pragma once

#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Telemetry/src/Telemetry.h"

#include <algorithm>
#include <cstring>

namespace Platform {
char* strcpy(char* destination, const char* source);
int strncpy_s(char* destination, size_t size, const char* source, size_t count);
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

// Linux XP2 RVA 0x21e4e60
inline void TagData::Value::SetName(const char* name) {
    if (name) {
        const size_t length = std::strlen(name);
        Platform::strncpy_s(m_name, sizeof(m_name), name, std::min<size_t>(length, sizeof(m_name) - 1));
        m_name[sizeof(m_name) - 1] = '\0';
    }
}

// Linux XP2 RVA 0x284a520
inline void TagData::Value::SetData(const char* value) {
    if (value) {
        const size_t length = std::strlen(value);
        Platform::strncpy_s(m_value.varString, sizeof(m_value.varString), value, std::min<size_t>(length, sizeof(m_value.varString) - 1));
        m_value.varString[sizeof(m_value.varString) - 1] = '\0';
        m_type = Type::String;
    }
}

// Linux XP2 RVA 0x21e4ed0
inline void TagData::Value::SetData(int64 value) {
    m_type = Type::Int;
    m_value.varInt = value;
}

// Linux XP2 RVA 0x21e4eb0
inline void TagData::Value::SetData(uint64 value) {
    m_type = Type::UInt;
    m_value.varUInt = value;
}

// Linux XP2 RVA 0x21e4ec0
inline TagData::Type TagData::Value::GetType() const { return m_type; }

// Linux XP2 RVA 0x21e3de0
inline void TagData::SetTelemetryEventName(const char* name) {
    if (name && *name) {
        const size_t length = std::strlen(name);
        Platform::strncpy_s(m_telemetryName, sizeof(m_telemetryName), name, std::min<size_t>(length, sizeof(m_telemetryName) - 1));
        m_telemetryName[sizeof(m_telemetryName) - 1] = '\0';
    }
}

// Linux XP2 RVA 0x21e3d90
inline void TagData::SetTelemetryEventType(const char* type) {
    if (type && *type) {
        const size_t length = std::strlen(type);
        Platform::strncpy_s(m_telemetryType, sizeof(m_telemetryType), type, std::min<size_t>(length, sizeof(m_telemetryType) - 1));
        m_telemetryType[sizeof(m_telemetryType) - 1] = '\0';
    }
}

// Linux XP2 RVA 0x21e4e10
inline TagData::Value* TagData::FindEmptyValue() {
    for (uint i = 0; i < kMaxAttribs; ++i) {
        if (m_telemetryValues[i].GetType() == Type::Empty) return &m_telemetryValues[i];
    }
    return nullptr;
}

// Linux XP2 RVA 0x21e4ee0
inline TagData::Value* TagData::FindEmptyConfigValue() {
    for (uint i = 0; i < kMaxConfigAttribs; ++i) {
        if (m_configValues[i].GetType() == Type::Empty) return &m_configValues[i];
    }
    return nullptr;
}

// Linux XP2 RVA 0x21e3e30
// Linux XP2 RVA 0x21e3e70
// Linux XP2 RVA 0x2849b70
template<class T>
void TagData::Add(const char* name, T value) {
    if (Value* const slot = FindEmptyValue()) {
        slot->SetName(name);
        slot->SetData(value);
    }
}

// Linux XP2 RVA 0x21e3eb0
template<class T>
void TagData::AddConfig(const char* name, T value) {
    if (Value* const slot = FindEmptyConfigValue()) {
        slot->SetName(name);
        slot->SetData(value);
    }
}

} // namespace Telemetry
