#include "Data/TypedVariantMap.inl"

#include "Data/TypedVariantVectorMap.hpp"
#include "Data/VariantContainerTypes.hpp"
#include "GameCore/Events/BuildingEvent/BuildingVisState1.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "au/Data/TypedVariantMap.cpp.h"

namespace Data {

// Linux XP2 RVA 0x27bde50
VariantContainerTypes TypedVariantMap::GetType() const {
    return VariantContainerTypes::TYPED_VARIANT_MAP;
}

// Linux XP2 RVA 0x27754c0
unsigned int TypedVariantMap::GetSize() const { return variants.size(); }

// Linux XP2 RVA 0x27248d0
TypedVariantMap::const_iterator TypedVariantMap::Begin() const { return variants.begin(); }

// Linux XP2 RVA 0x27248f0
TypedVariantMap::const_iterator TypedVariantMap::End() const { return variants.end(); }

// Linux XP2 RVA 0x28e8db0
TypedVariantMap::const_iterator TypedVariantMap::begin() const { return variants.begin(); }

// Linux XP2 RVA 0x28e8dc0
TypedVariantMap::const_iterator TypedVariantMap::end() const { return variants.end(); }

// Linux XP2 RVA 0x270bb50
TypedVariantMap& TypedVariantMap::operator=(const TypedVariantMap& source) {
    Copy(source, nullptr, false);
    return *this;
}

// Linux XP2 RVA 0x2693db0
TypedVariantMap& TypedVariantMap::operator=(TypedVariantMap&& source) {
    MoveFrom(source, nullptr, false);
    return *this;
}

// Linux XP2 RVA 0x2d4b280
TypedVariantMap& TypedVariantMap::operator=(const TypedVariantVectorMap& source) {
    Copy(source, nullptr, false);
    return *this;
}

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
