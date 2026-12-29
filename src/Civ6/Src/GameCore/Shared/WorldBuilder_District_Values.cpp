#include "Civ6/Src/GameCore/Shared/WorldBuilder_District_Values.parts/PillagedHandler.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueEntry.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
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
