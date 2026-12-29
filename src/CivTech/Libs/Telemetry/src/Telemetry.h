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
