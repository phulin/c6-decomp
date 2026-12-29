#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustDuplicateInfluenceTokenWhenRivalGovernment.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AllianceEffect.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustDuplicateInfluenceTokenWhenRivalGovernment.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234b320
const char * AdjustDuplicateInfluenceTokenWhenRivalGovernment::GetTypeName() { return "EFFECT_ADJUST_DUPLICATE_INFLUENCE_TOKEN_WHEN_RIVAL_GOVERNMENT"; }

// Linux XP2 RVA 0x234b330
void AdjustDuplicateInfluenceTokenWhenRivalGovernment::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234b340
bool AdjustDuplicateInfluenceTokenWhenRivalGovernment::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x234b3c0
bool AdjustDuplicateInfluenceTokenWhenRivalGovernment::Apply(GameEffects::PlayerReference object) {
    object->EditInfluence().ChangeDuplicateTokensWhenRivalGovernment(m_Amount);
    return true;
}

// Linux XP2 RVA 0x234b3e0
bool AdjustDuplicateInfluenceTokenWhenRivalGovernment::Remove(GameEffects::PlayerReference object) {
    object->EditInfluence().ChangeDuplicateTokensWhenRivalGovernment(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenRivalGovernment>> autoregAdjustDuplicateInfluenceTokenWhenRivalGovernment;
}
