#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/ImprovementAdjacency.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/ImprovementAdjacency.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236f690
const char * ImprovementAdjacency::GetTypeName() { return "EFFECT_IMPROVEMENT_ADJACENCY"; }

// Linux XP2 RVA 0x236f6a0
void ImprovementAdjacency::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x236f6b0
bool ImprovementAdjacency::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_TilesRequired = args.GetNumericValue("TilesRequired", 1).AsInt();
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_Description = args.GetStringValue("Description", "").c_str();
    m_Improvement = GameCore::ImprovementTypes(
        args.GetDefinitionIndex("ImprovementType", GameCore::Definitions::GetImprovementDefinitions(), UINT32_MAX));
    m_District = GameCore::DistrictTypes(
        args.GetDefinitionIndex("DistrictType", GameCore::Definitions::GetDistrictDefinitions(), UINT32_MAX));
    m_Yield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x236f8a0
bool ImprovementAdjacency::Apply(GameEffects::CityReference object) {
    object->AddImprovementAdjacencyBonus(m_District, m_Improvement, m_Yield, m_TilesRequired, m_Amount, m_Description);
    return true;
}

// Linux XP2 RVA 0x236f920
bool ImprovementAdjacency::Remove(GameEffects::CityReference object) {
    object->RemoveImprovementAdjacencyBonus(m_District, m_Improvement, m_Yield);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/ImprovementAdjacency.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::ImprovementAdjacency>> autoregImprovementAdjacency;
}
