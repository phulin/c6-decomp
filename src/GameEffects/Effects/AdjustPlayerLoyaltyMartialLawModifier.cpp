#include "FixedPointT.inl"
#include "GameCore/Player/CulturalIdentity.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/AdjustPlayerLoyaltyMartialLawModifier.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerLoyaltyMartialLawModifier.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a79b0
const char * AdjustPlayerLoyaltyMartialLawModifier::GetTypeName() { return "EFFECT_ADJUST_PLAYER_LOYALTY_MARTIAL_LAW_MODIFIER"; }

// Linux XP2 RVA 0x23a79c0
void AdjustPlayerLoyaltyMartialLawModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a79d0
bool AdjustPlayerLoyaltyMartialLawModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iDelta = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23a7a50
bool AdjustPlayerLoyaltyMartialLawModifier::Apply(GameEffects::PlayerReference object) {
    object->EditCulturalIdentity().ChangeMartialLawModifier(m_iDelta);
    return true;
}

// Linux XP2 RVA 0x23a7a70
bool AdjustPlayerLoyaltyMartialLawModifier::Remove(GameEffects::PlayerReference object) {
    object->EditCulturalIdentity().ChangeMartialLawModifier(static_cast<int>(0u - m_iDelta));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerLoyaltyMartialLawModifier.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLoyaltyMartialLawModifier>> autoregAdjustPlayerLoyaltyMartialLawModifier;
}
