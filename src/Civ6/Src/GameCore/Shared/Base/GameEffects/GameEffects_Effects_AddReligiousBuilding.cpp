#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AddReligiousBuilding.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"

#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"

#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2344390
const char * AddReligiousBuilding::GetTypeName() { return "EFFECT_ADD_RELIGIOUS_BUILDING"; }

// Linux XP2 RVA 0x23443a0
void AddReligiousBuilding::GetTypeInfo(GameEffects::TypeInfo &) {}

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
#if defined(_WIN32)
    // Windows queries avoid marking synced religion data dirty.
    const GameCore::Game::Religion& queryReligion = *gameReligion;
    if (queryReligion.GetReligion(religion) == nullptr) return false;
#else
    if (gameReligion->GetReligion(religion) == nullptr) return false;
#endif
    gameReligion->AddBuilding(religion, m_Building);
    return true;
}

// Linux XP2 RVA 0x2344470
bool AddReligiousBuilding::Remove(GameEffects::BeliefReference object) { return false; }

} // namespace GameEffects::Effects

// Linux XP2 RVA 0x2344480
bool GameEffects::Effects::AddReligiousBuilding::SupportsRemove() const {
    return false;
}

namespace {

GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousBuilding>> autoregAddReligiousBuilding;

} // namespace
