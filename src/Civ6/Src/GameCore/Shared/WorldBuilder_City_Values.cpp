#include "Civ6/Src/GameCore/Shared/WorldBuilder_City_Values.parts/PopulationHandler.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueEntry.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "au/GameCore/WorldBuilder/City/PopulationHandler.cpp.h"

namespace GameCore::WorldBuilder::City {

// Linux XP2 RVA 0x2d5cc10
bool PopulationHandler::Validate(const GameCore::Player::ComponentID&, uint uiType) { return uiType == 0x4eb5c27u; }

// Linux XP2 RVA 0x2d5cc20
bool PopulationHandler::SetOriginal(const GameCore::Player::ComponentID& kID, ValueEntry& kEntry) {
    if (GameCore::City::CManager::EditCity(kID)) {
        kEntry.SetValue(Data::TypedVariant(GameCore::City::CManager::EditCity(kID)->GetPopulation()));
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d5cc80
bool PopulationHandler::SetTarget(const GameCore::Player::ComponentID& kID, const ValueEntry& kEntry) {
    auto* city = GameCore::City::CManager::EditCity(kID);
    if (city) {
        city->ChangePopulation(static_cast<int>(kEntry.GetValue()) - city->GetPopulation());
        return true;
    }
    return false;
}

} // namespace GameCore::WorldBuilder::City
