#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustDistrictTourismAdjacencyYieldModifier.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/GreatWorkSlotType.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustDistrictTourismAdjacencyYieldModifier.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234abd0
const char * AdjustDistrictTourismAdjacencyYieldModifier::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_TOURISM_ADJACENCY_YIELD_MOFIFIER"; }

// Linux XP2 RVA 0x234abe0
void AdjustDistrictTourismAdjacencyYieldModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234abf0
bool AdjustDistrictTourismAdjacencyYieldModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_YieldType = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x234acb0
bool AdjustDistrictTourismAdjacencyYieldModifier::Apply(GameEffects::DistrictReference object) {
    object->ChangeTourismAdjacencyYieldModifier(m_YieldType, m_Amount);
    return true;
}

// Linux XP2 RVA 0x234acd0
bool AdjustDistrictTourismAdjacencyYieldModifier::Remove(GameEffects::DistrictReference object) {
    object->ChangeTourismAdjacencyYieldModifier(m_YieldType, static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustDistrictTourismAdjacencyYieldModifier.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictTourismAdjacencyYieldModifier>> autoregAdjustDistrictTourismAdjacencyYieldModifier;
}
