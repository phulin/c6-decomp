#include "GameCore/Unit/Archaeology.hpp"
#include "GameEffects/Effects/AdjustUnitExtractSeaArtifacts.hpp"
#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitExtractSeaArtifacts.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2357680
const char * AdjustUnitExtractSeaArtifacts::GetTypeName() { return "EFFECT_ADJUST_UNIT_EXTRACT_SEA_ARTIFACTS"; }

// Linux XP2 RVA 0x2357690
void AdjustUnitExtractSeaArtifacts::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23576a0
bool AdjustUnitExtractSeaArtifacts::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Extract = args.GetBooleanValue("Extract", false);
    return true;
}

// Linux XP2 RVA 0x2357700
bool AdjustUnitExtractSeaArtifacts::Apply(GameEffects::UnitReference object) {
    object->EditArchaeology().SetCanExtractSeaArtifacts(m_Extract);
    return true;
}

// Linux XP2 RVA 0x2357720
bool AdjustUnitExtractSeaArtifacts::Remove(GameEffects::UnitReference object) {
    object->EditArchaeology().SetCanExtractSeaArtifacts(!m_Extract);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitExtractSeaArtifacts.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExtractSeaArtifacts>> autoregAdjustUnitExtractSeaArtifacts;
}
