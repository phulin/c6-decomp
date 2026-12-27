#include "GameEffects/Effects/AdjustDistrictYieldBasedOnAdjacencyBonus.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustDistrictYieldBasedOnAdjacencyBonus.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234aeb0
const char * AdjustDistrictYieldBasedOnAdjacencyBonus::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_YIELD_BASED_ON_ADJACENCY_BONUS"; }

// Linux XP2 RVA 0x234aec0
void AdjustDistrictYieldBasedOnAdjacencyBonus::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234aed0
bool AdjustDistrictYieldBasedOnAdjacencyBonus::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_YieldToMirror = GameCore::YieldTypes(args.GetDefinitionIndex("YieldTypeToMirror",
        GameCore::Definitions::GetYieldDefinitions(), -1));
    m_YieldToGrant = GameCore::YieldTypes(args.GetDefinitionIndex("YieldTypeToGrant",
        GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x234af80
bool AdjustDistrictYieldBasedOnAdjacencyBonus::Apply(GameEffects::DistrictReference object) {
    object->AddYieldAdjacencyBonusMirror(m_YieldToMirror, m_YieldToGrant);
    return true;
}

// Linux XP2 RVA 0x234afa0
bool AdjustDistrictYieldBasedOnAdjacencyBonus::Remove(GameEffects::DistrictReference object) {
    object->RemoveYieldAdjacencyBonusMirror(m_YieldToMirror, m_YieldToGrant);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustDistrictYieldBasedOnAdjacencyBonus.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldBasedOnAdjacencyBonus>> autoregAdjustDistrictYieldBasedOnAdjacencyBonus;
}
