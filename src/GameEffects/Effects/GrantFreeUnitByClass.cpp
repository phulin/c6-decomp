#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/GrantFreeUnitByClass.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/Goody_Hut.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GrantFreeUnitByClass.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitByClass>> autoregGrantFreeUnitByClass;
}
