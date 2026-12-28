#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/RiverAdjacency.hpp"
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
#include "au/GameEffects/Effects/RiverAdjacency.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23aef40
const char * RiverAdjacency::GetTypeName() { return "EFFECT_RIVER_ADJACENCY"; }

// Linux XP2 RVA 0x23aef50
void RiverAdjacency::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
    info.Argument("Description")
        .ArgumentType(::GameEffects::ArgumentTypes::TEXT)
        .IsRequired();
    info.Argument("DistrictType")
        .ArgumentType(::GameEffects::ArgumentTypes::DATABASE)
        .DatabaseKind("KIND_DISTRICT")
        .IsRequired();
    info.Argument("YieldType")
        .ArgumentType(::GameEffects::ArgumentTypes::DATABASE)
        .DatabaseKind("KIND_YIELD")
        .IsRequired();
}

// Linux XP2 RVA 0x23af010
bool RiverAdjacency::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_Description = args.GetStringValue("Description", "").c_str();
    m_District = GameCore::DistrictTypes(
        args.GetDefinitionIndex("DistrictType", GameCore::Definitions::GetDistrictDefinitions(), UINT32_MAX));
    m_Yield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23af170
bool RiverAdjacency::Apply(GameEffects::CityReference object) {
    object->AddDynamicAdjacencyBonus(m_District, GameCore::TerrainTypes(-1), GameCore::FeatureTypes(-1), true, -1,
                                     false, m_Yield, 1, m_Amount, m_Description);
    return true;
}

// Linux XP2 RVA 0x23af200
bool RiverAdjacency::Remove(GameEffects::CityReference object) {
    object->RemoveDynamicAdjacencyBonus(m_District, GameCore::TerrainTypes(-1), GameCore::FeatureTypes(-1), true, -1,
                                        false, m_Yield);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/RiverAdjacency.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::RiverAdjacency>> autoregRiverAdjacency;
}
