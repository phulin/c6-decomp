#include "Data/ArrayVariant.hpp"

#include "Platform/Memory.hpp"
#include <cstring>
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/PlotCoord.hpp"

namespace Platform { void* memcpy(void*, const void*, std::size_t); }

namespace String {

// Linux XP2 RVA 0x2d4ced0
static std::size_t SafeLength(const char* value) {
    return value ? std::strlen(value) : 0;
}

} // namespace String

namespace Data {

// Linux XP2 RVA 0x206fd50
ArrayVariant::ArrayVariant()
    : m_pBuffer(nullptr), m_uiElementSize(0), m_uiElementCount(0) {}

// Linux XP2 RVA 0x206fd30
bool ArrayVariant::HasFlag(ElementFlags flags) const {
    return (m_uiElementCount & static_cast<uint>(flags)) != 0;
}

// Linux XP2 RVA 0x2d40380
void ArrayVariant::Set(bool value) {
    m_uiElementSize = 0;
    m_uiElementCount = 0;
    m_bValue = value;
}

// Linux XP2 RVA 0x206fd70
void ArrayVariant::Set(int32 value) {
    m_uiElementSize = 0;
    m_uiElementCount = 0;
    m_iValue = value;
}

// Linux XP2 RVA 0x28ec5b0
void ArrayVariant::Set(uint32 value) {
    m_uiElementSize = 0;
    m_uiElementCount = 0;
    m_uiValue = value;
}

// Linux XP2 RVA 0x2b59b70
uint ArrayVariant::GetElementSize() const { return m_uiElementSize; }

// Linux XP2 RVA 0x2702f20
uint ArrayVariant::GetElementCount() const {
    return m_uiElementCount & static_cast<uint>(ElementFlags::ElementMask);
}

// Linux XP2 RVA 0x2d4d020
void ArrayVariant::SetFlags(ElementFlags flags) {
    m_uiElementCount |= static_cast<uint>(flags) & static_cast<uint>(ElementFlags::FlagsMask);
}

// Linux XP2 RVA 0x2d4d000
void ArrayVariant::Set(uint size, uint count, void* buffer, uint flags) {
    m_uiElementSize = size;
    m_uiElementCount = count;
    m_pBuffer = buffer;
    SetFlags(static_cast<ElementFlags>(flags | static_cast<uint>(ElementFlags::ValueIsArray)));
}

// Linux XP2 RVA 0x28ec5c0
void ArrayVariant::Set(float value) {
    m_uiElementSize = 0;
    m_uiElementCount = 0;
    m_fValue = value;
}

// Linux XP2 RVA 0x2d4cf20
void ArrayVariant::Set(int64 value) {
    m_uiElementSize = 0;
    m_uiElementCount = static_cast<uint>(ElementFlags::ValueIsLong);
    m_ilValue = value;
}

// Linux XP2 RVA 0x2d4cf40
void ArrayVariant::Set(uint64 value) {
    m_uiElementSize = 0;
    m_uiElementCount = static_cast<uint>(ElementFlags::ValueIsLong);
    m_uilValue = value;
}

// Linux XP2 RVA 0x2d4cf60
void ArrayVariant::Set(const char* value, uint flags) {
    if (HasFlag(ElementFlags::OwnsMemory) || !value || !*value) return;
    const uint count = static_cast<uint>(String::SafeLength(value)) + 1;
    void* buffer = Platform::Malloc(count, "../../../CivTech/Libs/DataVariant/Data_Variant.h",
                                    392, 1, 0);
    if (!buffer) return;
    Set(sizeof(char), count, buffer, flags | static_cast<uint>(ElementFlags::OwnsMemory));
    Platform::memcpy(m_pBuffer, value, count);
}

// Linux XP2 RVA 0x2724920
ArrayVariant::operator int() const { return m_iValue; }

// Linux XP2 RVA 0x206f160
ArrayVariant::operator unsigned int() const { return m_uiValue; }

// Linux XP2 RVA 0x27249d0
ArrayVariant::operator const char*() const { return m_pchBuffer; }

// Linux XP2 RVA 0x243c600
void ArrayVariant::Clear() {
    m_pBuffer = nullptr;
    m_uiElementSize = 0;
    m_uiElementCount = 0;
}

} // namespace Data

namespace Data {

template<class T>
T* ArrayVariant::GetAs() const { return static_cast<T*>(m_pBuffer); }

// Linux XP2 RVA 0x2724970
template GameCore::PlotCoord* ArrayVariant::GetAs() const;
// Linux XP2 RVA 0x2724980
template GameCore::Player::UnitID* ArrayVariant::GetAs() const;
// Linux XP2 RVA 0x27249a0
template GameCore::Player::CityID* ArrayVariant::GetAs() const;
// Linux XP2 RVA 0x27249b0
template GameCore::Player::DistrictID* ArrayVariant::GetAs() const;
// Linux XP2 RVA 0x27249c0
template GameCore::Player::ComponentID* ArrayVariant::GetAs() const;

} // namespace Data
