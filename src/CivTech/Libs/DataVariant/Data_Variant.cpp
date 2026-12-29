#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantContainerTypes.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/DistrictID.auto.inl"
#include "Reconstruction/auto/Data/TypedVariantMap.inl"

#ifdef _MSC_VER
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValueType.hpp"
#include "Reconstruction/src/Platform/StringLength.inl"
#endif

namespace Data {

// Linux XP2 RVA 0x27754c0
unsigned int TypedVariantMap::GetSize() const { return variants.size(); }

#ifdef _MSC_VER
// Both map types forward counted arrays to the same virtual overload.
// Pass the count through unchanged, including for character buffers.
#define C6_VARIANT_ARRAY(T, tag) \
    TypedVariant* TypedVariantMap::SetVariant(unsigned key, const T* data, unsigned count) { \
        return SetVariant(key, VariantValueType::tag, data, sizeof(T), count, 0x01000000); \
    } \
    TypedVariant* TypedVariantVectorMap::SetVariant(unsigned key, const T* data, unsigned count) { \
        return SetVariant(key, VariantValueType::tag, data, sizeof(T), count, 0x01000000); \
    }

C6_VARIANT_ARRAY(bool, dvt_Bool)
C6_VARIANT_ARRAY(int, dvt_Int32)
C6_VARIANT_ARRAY(unsigned, dvt_UInt32)
C6_VARIANT_ARRAY(std::int64_t, dvt_Int64)
C6_VARIANT_ARRAY(std::uint64_t, dvt_UInt64)
C6_VARIANT_ARRAY(float, dvt_Float)
C6_VARIANT_ARRAY(char, dvt_char8)
C6_VARIANT_ARRAY(unsigned char, dvt_char8)
C6_VARIANT_ARRAY(char16_t, dvt_char16)
#undef C6_VARIANT_ARRAY

// The string overloads include the terminator and store empty strings as null.
TypedVariant* TypedVariantMap::SetVariant(unsigned key, const char* text) {
    if (text && *text)
        return SetVariant(key, VariantValueType::dvt_char8, text, 1,
                          static_cast<unsigned>(Platform::strlen(text)) + 1, 0x01000000);
    return SetVariant(key, VariantValueType::dvt_char8, nullptr, 1, 0, 0x01000000);
}

TypedVariant* TypedVariantVectorMap::SetVariant(unsigned key, const char* text) {
    if (text && *text)
        return SetVariant(key, VariantValueType::dvt_char8, text, 1,
                          static_cast<unsigned>(Platform::strlen(text)) + 1, 0x01000000);
    return SetVariant(key, VariantValueType::dvt_char8, nullptr, 1, 0, 0x01000000);
}

TypedVariant* TypedVariantMap::SetVariant(unsigned key, const char16_t* text) {
    if (text && *text)
        return SetVariant(key, VariantValueType::dvt_char16, text, 2,
                          static_cast<unsigned>(Platform::strlen(text)) + 1, 0x01000000);
    return SetVariant(key, VariantValueType::dvt_char16, nullptr, 2, 0, 0x01000000);
}

TypedVariant* TypedVariantVectorMap::SetVariant(unsigned key, const char16_t* text) {
    if (text && *text)
        return SetVariant(key, VariantValueType::dvt_char16, text, 2,
                          static_cast<unsigned>(Platform::strlen(text)) + 1, 0x01000000);
    return SetVariant(key, VariantValueType::dvt_char16, nullptr, 2, 0, 0x01000000);
}
#endif

template TypedVariant* TypedVariantMap::SetVariant(
    unsigned, const int&, VariantValueType, unsigned);
template TypedVariant* TypedVariantMap::SetVariant(
    unsigned, const float&, VariantValueType, unsigned);
template TypedVariant* TypedVariantMap::SetVariant(
    unsigned, const GameCore::Player::DistrictID&, VariantValueType, unsigned);
template TypedVariant* TypedVariantMap::SetVariant(
    unsigned, const GameCore::Player::CityID&, VariantValueType, unsigned);
template TypedVariant* TypedVariantMap::SetVariant(
    unsigned, const GameCore::Player::ComponentID&, VariantValueType, unsigned);
template TypedVariant* TypedVariantMap::SetVariant(
    unsigned, const GameCore::PlotCoord&, VariantValueType, unsigned);
template TypedVariant* TypedVariantMap::SetVariant(
    unsigned, const GameCore::Player::ComponentID*, unsigned, VariantValueType, unsigned);
template TypedVariant* TypedVariantMap::SetVariant(
    unsigned, const GameCore::Events::BuildingEvent::BuildingVisState1*, unsigned,
    VariantValueType, unsigned);

} // namespace Data

#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.hpp"

#include "Reconstruction/src/Platform/Memory.hpp"
#include <cstring>
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"

namespace Platform { void* memcpy(void*, const void*, std::size_t); }

#include "Reconstruction/src/String/Buffer.inl"

namespace Data {

// Linux XP2 RVA 0x2d4cf60
void ArrayVariant::Set(const char* value, uint flags) {
    if (HasFlag(ElementFlags::OwnsMemory) || !value || !*value) return;
    const uint count = static_cast<uint>(String::SafeLength(value)) + 1;
    void* buffer = Platform::Malloc(count, C6_SRC_DATA_VARIANT("Data_Variant.h"),
                                    392, 1, 0);
    if (!buffer) return;
    Set(sizeof(char), count, buffer, flags | static_cast<uint>(ElementFlags::OwnsMemory));
    Platform::memcpy(m_pBuffer, value, count);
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
