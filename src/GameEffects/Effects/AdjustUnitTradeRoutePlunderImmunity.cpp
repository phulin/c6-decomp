#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/Unit/Trade.hpp"
#include "GameEffects/Effects/AdjustUnitTradeRoutePlunderImmunity.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitTradeRoutePlunderImmunity.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235bd10
const char * AdjustUnitTradeRoutePlunderImmunity::GetTypeName() { return "EFFECT_ADJUST_UNIT_TRADE_ROUTE_PLUNDER_IMMUNITY"; }

// Linux XP2 RVA 0x235bd20
void AdjustUnitTradeRoutePlunderImmunity::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x235bde0
bool AdjustUnitTradeRoutePlunderImmunity::Apply(GameEffects::UnitReference object) {
    object->EditTrade().IncrementPlunderImmunity(m_DomainType);
    return true;
}

// Linux XP2 RVA 0x235be00
bool AdjustUnitTradeRoutePlunderImmunity::Remove(GameEffects::UnitReference object) {
    object->EditTrade().DecrementPlunderImmunity(m_DomainType);
    return true;
}

// Linux XP2 RVA 0x235bd30
bool AdjustUnitTradeRoutePlunderImmunity::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    const auto name = args.GetStringValue("DomainType", "");
    m_DomainType = GameCore::Definition::Utility::NameToDomainType(GameCore::Utilities::MakeHash(name.c_str()));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitTradeRoutePlunderImmunity.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitTradeRoutePlunderImmunity>> autoregAdjustUnitTradeRoutePlunderImmunity;
}
