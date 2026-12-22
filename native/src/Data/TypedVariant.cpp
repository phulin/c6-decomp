#include "Data/TypedVariant.inl"
#include "GameCore/CivicTypes.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/TechTypes.hpp"

#include <cstring>

namespace Data {

// Linux XP2 RVA 0x2429580
TypedVariant::TypedVariant() = default;

// Linux XP2 RVA 0x2d40340
TypedVariant::TypedVariant(bool value) {
    Set(value);
}

// Linux XP2 RVA 0x2d40370
void TypedVariant::Set(bool value) {
    m_type.m_type = VariantValueType::dvt_Bool;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Set(value);
}

// Linux XP2 RVA 0x206f170
TypedVariant::TypedVariant(int32 value) {
    Set(value);
}

// Linux XP2 RVA 0x206fd60
void TypedVariant::Set(int32 value) {
    m_type.m_type = VariantValueType::dvt_Int32;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Set(value);
}

// Linux XP2 RVA 0x2c6dac0
TypedVariant::TypedVariant(uint32 value) {
    Set(value);
}

// Linux XP2 RVA 0x28ec590
void TypedVariant::Set(uint32 value) {
    m_type.m_type = VariantValueType::dvt_UInt32;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Set(value);
}

// Linux XP2 RVA 0x2724950
VariantValueType TypedVariant::GetType() const { return m_type.GetType(); }

// Linux XP2 RVA 0x206f150
const ArrayVariant& TypedVariant::GetValue() const { return m_value; }

// Linux XP2 RVA 0x2702d30
uint TypedVariant::GetElementCount() const { return m_value.GetElementCount(); }

// Linux XP2 RVA 0x2b59620
uint TypedVariant::GetElementSize() const { return m_value.GetElementSize(); }

// Linux XP2 RVA 0x24295b0
void TypedVariant::Clear() {
    m_type.m_type = VariantValueType::dvt_None;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Clear();
}

// Linux XP2 RVA 0x28ec5a0
void TypedVariant::Set(float value) {
    m_type.m_type = VariantValueType::dvt_Float;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Set(value);
}

// Linux XP2 RVA 0x2d4cee0
void TypedVariant::Set(int64 value) {
    m_type.m_type = VariantValueType::dvt_Int64;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Set(value);
}

// Linux XP2 RVA 0x2d4cef0
void TypedVariant::Set(uint64 value) {
    m_type.m_type = VariantValueType::dvt_UInt64;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Set(value);
}

// Linux XP2 RVA 0x2d4cf00
void TypedVariant::Set(const char* value) {
    m_type.m_type = VariantValueType::dvt_char8;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Set(value, 0);
}

// Linux XP2 RVA 0x28e5dd0
TypedVariant::operator const TypedVariantVector*() const {
    return m_type.GetType() == VariantValueType::dvt_TypedVariantVector
        ? m_value.m_pkTypedVariantVector : nullptr;
}

// Linux XP2 RVA 0x206fd10
bool TypedVariant::IsArray() const {
    return m_value.HasFlag(ArrayVariant::ElementFlags::ValueIsArray);
}

// Linux XP2 RVA 0x206f0d0
TypedVariant::operator int() const {
    int32 value = 0;
    if (!IsArray()) {
        if (m_type.GetType() == VariantValueType::dvt_Bool
            || m_type.GetType() == VariantValueType::dvt_char8
            || m_type.GetType() == VariantValueType::dvt_UInt32
            || m_type.GetType() == VariantValueType::dvt_Int32
            || m_type.GetType() == VariantValueType::dvt_UInt64
            || m_type.GetType() == VariantValueType::dvt_Int64) {
            std::memcpy(&value, &m_value, sizeof(value));
        }
    }
    return value;
}

// Linux XP2 RVA 0x206f270
TypedVariant::operator unsigned int() const {
    uint32 value = 0;
    if (!IsArray()) {
        if (m_type.GetType() == VariantValueType::dvt_Bool
            || m_type.GetType() == VariantValueType::dvt_char8
            || m_type.GetType() == VariantValueType::dvt_UInt32
            || m_type.GetType() == VariantValueType::dvt_Int32
            || m_type.GetType() == VariantValueType::dvt_UInt64
            || m_type.GetType() == VariantValueType::dvt_Int64) {
            std::memcpy(&value, &m_value, sizeof(value));
        }
    }
    return value;
}

// Linux XP2 RVA 0x263d350
TypedVariant::operator bool() const {
    if (IsArray()) {
        return false;
    }
    if (m_type.GetType() == VariantValueType::dvt_Bool
        || m_type.GetType() == VariantValueType::dvt_char8) {
        unsigned char value = 0;
        std::memcpy(&value, &m_value, sizeof(value));
        return value != 0;
    }
    if (m_type.GetType() == VariantValueType::dvt_UInt32
        || m_type.GetType() == VariantValueType::dvt_Int32) {
        int32 value = 0;
        std::memcpy(&value, &m_value, sizeof(value));
        return value != 0;
    }
    if (m_type.GetType() == VariantValueType::dvt_UInt64
        || m_type.GetType() == VariantValueType::dvt_Int64) {
        uint64 value = 0;
        std::memcpy(&value, &m_value, sizeof(value));
        return value != 0;
    }
    return false;
}

// Linux XP2 RVA 0x265b060
TypedVariant::operator float() const {
    float value = 0.0f;
    if (IsArray()) {
        return value;
    }
    if (m_type.GetType() == VariantValueType::dvt_Float) {
        return m_value.m_fValue;
    }
    if (m_type.GetType() == VariantValueType::dvt_Bool
        || m_type.GetType() == VariantValueType::dvt_char8
        || m_type.GetType() == VariantValueType::dvt_UInt32) {
        uint32 integer = 0;
        std::memcpy(&integer, &m_value, sizeof(integer));
        return static_cast<float>(integer);
    }
    if (m_type.GetType() == VariantValueType::dvt_Int32) {
        int32 integer = 0;
        std::memcpy(&integer, &m_value, sizeof(integer));
        return static_cast<float>(integer);
    }
    if (m_type.GetType() == VariantValueType::dvt_UInt64) {
        uint64 integer = 0;
        std::memcpy(&integer, &m_value, sizeof(integer));
        return static_cast<float>(integer);
    }
    if (m_type.GetType() == VariantValueType::dvt_Int64) {
        int64 integer = 0;
        std::memcpy(&integer, &m_value, sizeof(integer));
        return static_cast<float>(integer);
    }
    return value;
}

// Linux XP2 RVA 0x26adbe0
TypedVariant::operator const char*() const {
    if (IsArray() && m_type.GetType() == VariantValueType::dvt_char8) {
        return m_value.m_pchBuffer;
    }
    return nullptr;
}

// Linux XP2 RVA 0x28e3e40
TypedVariant::operator const TypedVariantMap*() const {
    return m_type.GetType() == VariantValueType::dvt_TypedVariantMap
        ? m_value.m_pkTypedVariantMap : nullptr;
}

// Linux XP2 RVA 0x28e5d10
TypedVariant::operator TypedVariantMap*() {
    return m_type.GetType() == VariantValueType::dvt_TypedVariantMap
        ? m_value.m_pkTypedVariantMap : nullptr;
}

// Linux XP2 RVA 0x28eab10
TypedVariant::operator const char16*() const {
    if (IsArray() && m_type.GetType() == VariantValueType::dvt_char16) {
        return m_value.m_pch16Buffer;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2911040
TypedVariant::operator TypedVariantVectorMap*() {
    return m_type.GetType() == VariantValueType::dvt_TypedVariantVectorMap
        ? m_value.m_pkTypedVariantVectorMap : nullptr;
}

// Linux XP2 RVA 0x2911060
TypedVariant::operator const TypedVariantVectorMap*() const {
    return m_type.GetType() == VariantValueType::dvt_TypedVariantVectorMap
        ? m_value.m_pkTypedVariantVectorMap : nullptr;
}

// Linux XP2 RVA 0x2bd0c90
TypedVariant::operator uint64() const {
    uint64 value = 0;
    if (!IsArray()) {
        if (m_type.GetType() == VariantValueType::dvt_UInt64
            || m_type.GetType() == VariantValueType::dvt_Int64) {
            std::memcpy(&value, &m_value, sizeof(value));
            return value;
        }
        if (m_type.GetType() == VariantValueType::dvt_Bool
            || m_type.GetType() == VariantValueType::dvt_char8
            || m_type.GetType() == VariantValueType::dvt_UInt32
            || m_type.GetType() == VariantValueType::dvt_Int32) {
            uint32 integer = 0;
            std::memcpy(&integer, &m_value, sizeof(integer));
            return integer;
        }
    }
    return value;
}

// Linux XP2 RVA 0x2c4f1c0
TypedVariant::operator TypedVariantVector*() {
    return m_type.GetType() == VariantValueType::dvt_TypedVariantVector
        ? m_value.m_pkTypedVariantVector : nullptr;
}

// Linux XP2 RVA 0x2d67060
TypedVariant::operator int64() const {
    int64 value = 0;
    if (!IsArray()) {
        if (m_type.GetType() == VariantValueType::dvt_UInt64
            || m_type.GetType() == VariantValueType::dvt_Int64) {
            std::memcpy(&value, &m_value, sizeof(value));
            return value;
        }
        if (m_type.GetType() == VariantValueType::dvt_Bool
            || m_type.GetType() == VariantValueType::dvt_char8
            || m_type.GetType() == VariantValueType::dvt_UInt32
            || m_type.GetType() == VariantValueType::dvt_Int32) {
            int32 integer = 0;
            std::memcpy(&integer, &m_value, sizeof(integer));
            return integer;
        }
    }
    return value;
}

template const int* TypedVariant::GetAs<int>() const;
template const GameCore::Player::ComponentID* TypedVariant::GetAs<GameCore::Player::ComponentID>() const;
template const char* TypedVariant::GetAs<const char>() const;
template const GameCore::PlotCoord* TypedVariant::GetAs<GameCore::PlotCoord>() const;
template const char* TypedVariant::GetAs<char>() const;
template const GameCore::TechTypes* TypedVariant::GetAs<GameCore::TechTypes>() const;
template const GameCore::CivicTypes* TypedVariant::GetAs<GameCore::CivicTypes>() const;
template const void* TypedVariant::GetAs<void>() const;

} // namespace Data
