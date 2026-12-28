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



// Linux XP2 RVA 0x27754c0
unsigned int TypedVariantMap::GetSize() const { return variants.size(); }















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
