#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/GrantFreeUnitInCity.hpp"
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
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/GrantFreeUnitInCity.cpp.h"

// Linux XP2 RVA 0x236b520
bool GameEffects::Effects::GrantFreeUnitInCity::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236b380
const char * GrantFreeUnitInCity::GetTypeName() { return "EFFECT_GRANT_UNIT_IN_CITY"; }

// Linux XP2 RVA 0x236b390
void GrantFreeUnitInCity::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x236b3a0
bool GrantFreeUnitInCity::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_UnitType = GameCore::UnitTypes(args.GetDefinitionIndex("UnitType", GameCore::Definitions::GetUnitDefinitions(), -1));
    m_AllowUniqueOverride = args.GetBooleanValue("AllowUniqueOverride", true);
    return true;
}

// Linux XP2 RVA 0x236b490
bool GrantFreeUnitInCity::Apply(GameEffects::CityReference object) {
    GameCore::Context::Globals::GetPlayer(object->GetOwner());
    bool success = true;
    for (int i = 0; i < m_Amount; ++i) {
        if (GameCore::City::Manager::CreateUnit(object, m_UnitType, object->GetLocation(),
                GameCore::MilitaryFormationTypes(0), m_AllowUniqueOverride) == nullptr) {
            success = false;
            break;
        }
    }
    return success;
}

// Linux XP2 RVA 0x236b510
bool GrantFreeUnitInCity::Remove(GameEffects::CityReference object) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GrantFreeUnitInCity.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeUnitInCity>> autoregGrantFreeUnitInCity;
}
