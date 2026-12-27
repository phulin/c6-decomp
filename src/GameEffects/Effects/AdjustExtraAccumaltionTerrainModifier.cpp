#include "FixedPointT.inl"
#include "GameCore/City/Resources.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustExtraAccumaltionTerrainModifier.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustExtraAccumaltionTerrainModifier.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d01c0
const char * AdjustExtraAccumaltionTerrainModifier::GetTypeName() { return "EFFECT_ADJUST_EXTRA_ACCUMALATION_TERRAIN"; }

// Linux XP2 RVA 0x23d01d0
void AdjustExtraAccumaltionTerrainModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d01e0
bool AdjustExtraAccumaltionTerrainModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_TerrainType = GameCore::TerrainTypes(
        args.GetDefinitionIndex("TerrainType", GameCore::Definitions::GetTerrainDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23d02a0
bool AdjustExtraAccumaltionTerrainModifier::Apply(GameEffects::CityReference object) {
    object->EditResources().ChangeExtraAccumulationTerrainModifier(m_TerrainType, m_Amount);
    return true;
}

// Linux XP2 RVA 0x23d02c0
bool AdjustExtraAccumaltionTerrainModifier::Remove(GameEffects::CityReference object) {
    object->EditResources().ChangeExtraAccumulationTerrainModifier(m_TerrainType, static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustExtraAccumaltionTerrainModifier.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraAccumaltionTerrainModifier>> autoregAdjustExtraAccumaltionTerrainModifier;
}
