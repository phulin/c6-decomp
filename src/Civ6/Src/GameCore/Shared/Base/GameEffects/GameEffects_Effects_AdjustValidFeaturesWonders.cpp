#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustValidFeaturesWonders.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustValidFeaturesWonders>> autoregAdjustValidFeaturesWonders;
}
