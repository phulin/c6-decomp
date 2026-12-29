#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustDuplicateInfluenceTokenWhenSameReligion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AllianceEffect.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustDuplicateInfluenceTokenWhenSameReligion.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a4f60
const char * AdjustDuplicateInfluenceTokenWhenSameReligion::GetTypeName() { return "EFFECT_ADJUST_DUPLICATE_INFLUENCE_TOKEN_WHEN_SAME_RELIGION"; }

// Linux XP2 RVA 0x23a4f70
void AdjustDuplicateInfluenceTokenWhenSameReligion::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a4f80
bool AdjustDuplicateInfluenceTokenWhenSameReligion::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23a5000
bool AdjustDuplicateInfluenceTokenWhenSameReligion::Apply(GameEffects::PlayerReference object) {
    object->EditInfluence().ChangeDuplicateTokensWhenSameReligion(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a5020
bool AdjustDuplicateInfluenceTokenWhenSameReligion::Remove(GameEffects::PlayerReference object) {
    object->EditInfluence().ChangeDuplicateTokensWhenSameReligion(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenSameReligion>> autoregAdjustDuplicateInfluenceTokenWhenSameReligion;
}
