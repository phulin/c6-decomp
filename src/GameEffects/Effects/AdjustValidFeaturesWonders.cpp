#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameEffects/Effects/AdjustValidFeaturesWonders.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustValidFeaturesWonders.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235c370
const char * AdjustValidFeaturesWonders::GetTypeName() { return "EFFECT_ADJUST_VALID_FEATURES_WONDERS"; }

// Linux XP2 RVA 0x235c380
void AdjustValidFeaturesWonders::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x235c400
bool AdjustValidFeaturesWonders::Apply(GameEffects::CityReference object) {
    object->EditBuildQueue().SetModifierValidFeatureWonders(m_Feature, true);
    return true;
}

// Linux XP2 RVA 0x235c420
bool AdjustValidFeaturesWonders::Remove(GameEffects::CityReference object) {
    object->EditBuildQueue().SetModifierValidFeatureWonders(m_Feature, false);
    return true;
}

// Linux XP2 RVA 0x235c390
bool AdjustValidFeaturesWonders::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Feature = GameCore::FeatureTypes(
        args.GetDefinitionIndex("FeatureType", GameCore::Definitions::GetFeatureDefinitions(), -1));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustValidFeaturesWonders.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustValidFeaturesWonders>> autoregAdjustValidFeaturesWonders;
}
