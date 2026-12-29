#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/byte.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int64.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace Telemetry {

class TagData {
    class Value;
    enum  { kMaxAttribNameSize = 64, kMaxAttribStringSize = 255, kMaxEventTypeSize = 64, kMaxEventNameSize = 64, kMaxAttribs = 40, kMaxConfigAttribs = 4, };
    enum class Type : byte { Empty = 0, String = 1, Int = 2, UInt = 3, Float = 4, };
    enum TelemetrySendFlags { NO_FLAGS = 0, TELEMETRY_FLAG_LOCAL = 2, TELEMETRY_FLAG_REMOTE = 4, TELEMETRY_FLAG_BUSINESS = 8, TELEMETRY_FLAG_ALL = 15, };
    class Value {
        union VariantValue;
        union VariantValue {
            int64 varInt;
            uint64 varUInt;
            char varString[255];
            float varFloat;
        };
        Telemetry::TagData::Value::VariantValue m_value;
        Telemetry::TagData::Type m_type;
        char m_name[64];
    public:
        // XP2 declaration 0x21e40e0
        Value();
        // XP2 declaration 0x21e4e60
        void SetName(const char * name);
        // XP2 declaration 0x284a520
        void SetData(const char * value);
        void SetData(int);
        void SetData(uint);
        // XP2 declaration 0x21e4ed0
        void SetData(int64 value);
        // XP2 declaration 0x21e4eb0
        void SetData(uint64 value);
        void SetData(float);
        // XP2 declaration 0x21e4ec0
        Telemetry::TagData::Type GetType() const;
        const char * GetName() const;
        int64 GetDataInt() const;
        uint64 GetDataUint() const;
        const char * GetDataString() const;
        float GetDataFloat() const;
    };
    Telemetry::TagData::Value m_configValues[4];
    Telemetry::TagData::Value m_telemetryValues[40];
    char m_telemetryName[64];
    char m_telemetryType[64];
    uint m_telemetrySendFlags;
public:
    // XP2 declaration 0x21e3ce0
    TagData(uint sendFlags);
    uint GetTelemetrySendFlags() const;
    void SetTelemetrySendFlags(uint);
    void AddTelemetrySendFlag(Telemetry::TagData::TelemetrySendFlags);
    void RemoveTelemetrySendFlag(Telemetry::TagData::TelemetrySendFlags);
    // XP2 declaration 0x21e3de0
    void SetTelemetryEventName(const char * name);
    const char * GetTelemetryEventName() const;
    // XP2 declaration 0x21e3d90
    void SetTelemetryEventType(const char * type);
    const char * GetTelemetryEventType() const;
    const int GetNumAttribs() const;
    const int GetNumConfigAttribs() const;
    const Telemetry::TagData::Value * GetValue(uint) const;
    const Telemetry::TagData::Value * GetConfigValue(uint) const;
private:
    // XP2 declaration 0x21e4e10
    Telemetry::TagData::Value * FindEmptyValue();
    // XP2 declaration 0x21e4ee0
    Telemetry::TagData::Value * FindEmptyConfigValue();
public:
    // XP2 declaration 0x21e3e30
    // XP2 declaration 0x21e3e70
    // XP2 declaration 0x2849b70
    template<class MethodT0>
    void Add(const char * name, MethodT0 value);
    // XP2 declaration 0x21e3eb0
    template<class MethodT0>
    void AddConfig(const char * name, MethodT0 value);
};

} // namespace Telemetry

#include "Reconstruction/src/Platform/Memory.hpp"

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
