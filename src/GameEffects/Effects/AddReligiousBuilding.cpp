#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AddReligiousBuilding.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AddReligiousBuilding.cpp.h"

// Linux XP2 RVA 0x2344480
bool GameEffects::Effects::AddReligiousBuilding::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2344390
const char * AddReligiousBuilding::GetTypeName() { return "EFFECT_ADD_RELIGIOUS_BUILDING"; }

// Linux XP2 RVA 0x23443a0
void AddReligiousBuilding::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23443b0
bool AddReligiousBuilding::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Building = static_cast<GameCore::BuildingTypes>(
        args.GetDefinitionIndex("BuildingType", GameCore::Definitions::GetBuildingDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x2344420
bool AddReligiousBuilding::Apply(GameEffects::BeliefReference object) {
    auto  c6b7 = object; auto& beliefType = std::get<0>(c6b7); (void)beliefType; auto& source = std::get<1>(c6b7); (void)source;
    auto  c6b8 = source; auto& player = std::get<0>(c6b8); (void)player; auto& religion = std::get<1>(c6b8); (void)religion;
    (void)beliefType;
    (void)player;
    GameCore::Game::Religion * gameReligion = &GameCore::Game::Religion::Edit();
    if (gameReligion->GetReligion(religion) == nullptr) return false;
    gameReligion->AddBuilding(religion, m_Building);
    return true;
}

// Linux XP2 RVA 0x2344470
bool AddReligiousBuilding::Remove(GameEffects::BeliefReference object) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AddReligiousBuilding.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBuilding>> autoregAddReligiousBuilding;
}
