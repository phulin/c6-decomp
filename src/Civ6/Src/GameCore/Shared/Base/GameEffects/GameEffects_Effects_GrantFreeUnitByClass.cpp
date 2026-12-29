#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_GrantFreeUnitByClass.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Goody_Hut.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/GrantFreeUnitByClass.cpp.h"

// Linux XP2 RVA 0x236b0f0
bool GameEffects::Effects::GrantFreeUnitByClass::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236aff0
const char * GrantFreeUnitByClass::GetTypeName() { return "EFFECT_GRANT_UNIT_BY_CLASS"; }

// Linux XP2 RVA 0x236b000
void GrantFreeUnitByClass::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236b010
bool GrantFreeUnitByClass::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_eClass = GameCore::UnitPromotionClassTypes(
        args.GetDefinitionIndex("UnitPromotionClassType", GameCore::Definitions::GetUnitPromotionClassDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x236b080
bool GrantFreeUnitByClass::Apply(GameEffects::CityReference object) {
    GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(object->GetOwner());
    const GameCore::UnitTypes eBestUnit = kPlayer.GetStats().GetBestUnitOfPromotionClass(m_eClass);
    if (eBestUnit != GameCore::UnitTypes(-1)) {
        GameCore::Unit::Instance * pUnit = GameCore::City::Manager::CreateUnit(
            object, eBestUnit, object->GetLocation(), GameCore::MilitaryFormationTypes(0), false);
        if (!pUnit) return false;
    }
    return true;
}

// Linux XP2 RVA 0x236b0e0
bool GrantFreeUnitByClass::Remove(GameEffects::CityReference object) { return false; }

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitByClass>> autoregGrantFreeUnitByClass;
}
