#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AddReligiousUnit.h"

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

// Linux XP2 RVA 0x23445f0
const char * AddReligiousUnit::GetTypeName() { return "EFFECT_ADD_RELIGIOUS_UNIT"; }

// Linux XP2 RVA 0x2344600
void AddReligiousUnit::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2344610
bool AddReligiousUnit::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Unit = static_cast<GameCore::UnitTypes>(
        args.GetDefinitionIndex("UnitType", GameCore::Definitions::GetUnitDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x2344680
bool AddReligiousUnit::Apply(GameEffects::BeliefReference belief) {
    auto  c6b9 = belief; auto& beliefType = std::get<0>(c6b9); (void)beliefType; auto& source = std::get<1>(c6b9); (void)source;
    auto  c6b10 = source; auto& player = std::get<0>(c6b10); (void)player; auto& religion = std::get<1>(c6b10); (void)religion;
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
    gameReligion->AddUnit(religion, m_Unit);
    return true;
}

// Linux XP2 RVA 0x23446d0
bool AddReligiousUnit::Remove(GameEffects::BeliefReference object) { return false; }

} // namespace GameEffects::Effects

// Linux XP2 RVA 0x23446e0
bool GameEffects::Effects::AddReligiousUnit::SupportsRemove() const {
    return false;
}

namespace {

GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousUnit>> autoregAddReligiousUnit;

} // namespace
