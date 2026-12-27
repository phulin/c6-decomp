#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/GrantYieldPerGreatWorkInCity.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/GreatWorkSlotType.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/GrantYieldPerGreatWorkInCity.cpp.h"

// Linux XP2 RVA 0x236f4b0
bool GameEffects::Effects::GrantYieldPerGreatWorkInCity::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236f300
bool GrantYieldPerGreatWorkInCity::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_GreatWorkObjectType = GameCore::GreatWorkObjectTypes(GameCore::Definition::Utility::NameToGreatWorkObjectType(
        GameCore::Utilities::MakeHash(args.GetStringValue("GreatWorkObjectType", nullptr).c_str())));
    m_Yield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x236f430
bool GrantYieldPerGreatWorkInCity::Apply(GameEffects::CityReference object) {
    const int amount = m_Amount * object->GetBuildings().GetNumGreatWorks(m_GreatWorkObjectType);
    GameCore::Player::Instance & player = GameCore::Context::Globals::EditPlayer(object->GetOwner());
    player.GrantYield(m_Yield, FixedPointT<8u>(amount));
    return false;
}

// Linux XP2 RVA 0x236f2e0
const char * GrantYieldPerGreatWorkInCity::GetTypeName() { return "EFFECT_GRANT_YIELD_PER_GREAT_WORK_IN_CITY"; }

// Linux XP2 RVA 0x236f2f0
void GrantYieldPerGreatWorkInCity::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x236f4a0
bool GrantYieldPerGreatWorkInCity::Remove(GameEffects::CityReference object) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GrantYieldPerGreatWorkInCity.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerGreatWorkInCity>> autoregGrantYieldPerGreatWorkInCity;
}
