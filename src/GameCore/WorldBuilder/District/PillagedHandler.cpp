#include "GameCore/WorldBuilder/District/PillagedHandler.inl"
#include "GameCore/WorldBuilder/ValueEntry.inl"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "au/GameCore/WorldBuilder/District/PillagedHandler.cpp.h"

namespace GameCore::WorldBuilder::District {

// Linux XP2 RVA 0x2d5deb0
bool PillagedHandler::Validate(const ::GameCore::Player::ComponentID&, uint uiType) { return uiType == 0x6e76f86bu; }

// Linux XP2 RVA 0x2d5dec0
bool PillagedHandler::SetOriginal(const ::GameCore::Player::ComponentID& kID, ValueEntry& kEntry) {
    const auto* district = GameCore::City::CManager::EditDistrict(kID);
    if (!district) return false;
    kEntry.SetValue(Data::TypedVariant(district->IsPillaged()));
    return true;
}

// Linux XP2 RVA 0x2d5df30
bool PillagedHandler::SetTarget(const ::GameCore::Player::ComponentID& kID, const ValueEntry& kEntry) {
    auto* district = GameCore::City::CManager::EditDistrict(kID);
    if (!district) return false;
    const bool pillaged = static_cast<bool>(kEntry.GetValue());
    if (auto* city = district->EditCity())
        city->EditDistricts().SetPillaged(district, pillaged, static_cast<PlayerTypes>(-1), static_cast<CityTransferTypes>(-1));
    return true;
}

} // namespace GameCore::WorldBuilder::District
