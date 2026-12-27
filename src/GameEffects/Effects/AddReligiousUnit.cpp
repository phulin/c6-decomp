#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AddReligiousUnit.hpp"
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
#include "au/GameEffects/Effects/AddReligiousUnit.cpp.h"

// Linux XP2 RVA 0x23446e0
bool GameEffects::Effects::AddReligiousUnit::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23445f0
const char * AddReligiousUnit::GetTypeName() { return "EFFECT_ADD_RELIGIOUS_UNIT"; }

// Linux XP2 RVA 0x2344600
void AddReligiousUnit::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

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
    if (gameReligion->GetReligion(religion) == nullptr) return false;
    gameReligion->AddUnit(religion, m_Unit);
    return true;
}

// Linux XP2 RVA 0x23446d0
bool AddReligiousUnit::Remove(GameEffects::BeliefReference object) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AddReligiousUnit.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AddReligiousUnit>> autoregAddReligiousUnit;
}
