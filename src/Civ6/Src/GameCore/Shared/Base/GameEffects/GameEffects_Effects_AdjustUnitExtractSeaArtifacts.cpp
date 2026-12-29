#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitExtractSeaArtifacts.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitExtractSeaArtifacts>> autoregAdjustUnitExtractSeaArtifacts;
}
