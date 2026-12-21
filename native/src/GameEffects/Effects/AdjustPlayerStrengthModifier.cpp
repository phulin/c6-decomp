#include "FixedPointT.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/IModifierDefinition.hpp"
#include "GameEffects/Effects/AdjustPlayerStrengthModifier.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/AdjustUnitStrengthFromCulturalIdentity.hpp"
#include "GameEffects/Effects/GrantStrengthPerAdjacentUnitType.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x23505b0
void GameEffects::Effects::AdjustPlayerStrengthModifier::AttachModifier(int modifierId) {
}

// Linux XP2 RVA 0x23505c0
void GameEffects::Effects::AdjustPlayerStrengthModifier::DetachModifier(int modifierId) {
}

// Linux XP2 RVA 0x23505d0
void GameEffects::Effects::AdjustPlayerStrengthModifier::BeforeUpdate(int modifierId) {
}

// Linux XP2 RVA 0x23505e0
void GameEffects::Effects::AdjustPlayerStrengthModifier::AfterUpdate(int modifierId) {
}

// Linux XP2 RVA 0x2432390
bool GameEffects::Effects::AdjustPlayerStrengthModifier::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2350280
const char * AdjustPlayerStrengthModifier::GetTypeName() {
    return "EFFECT_ADJUST_PLAYER_STRENGTH_MODIFIER";
}

// Linux XP2 RVA 0x2350290
void AdjustPlayerStrengthModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23502a0
bool AdjustPlayerStrengthModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    m_Owner = parameters.Owner;
    ArgumentProcessor args(parameters);
    m_pGameEffects = &parameters.GameEffects;
    m_ModifierId = parameters.Definition->GetId();
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_StackPercent = args.GetNumericValue("StackPercent", 100).AsInt();
    m_Key = GameCore::Utilities::MakeHash(args.GetStringValue("Key", "").c_str());
    m_Scalar = args.GetNumericValue("Scalar", 1);
    m_Max = args.GetNumericValue("Max", -1).AsInt();
    m_bInversePlayerScaling = args.GetBooleanValue("InversePlayerScaling", false);
    if (m_Max == -1) m_Max = INT32_MAX;
    m_AmountApplied = 0;
    m_AdvanceStartMultiplier = args.GetNumericValue("AdvancedStartMultiplier", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2350970
bool AdjustPlayerStrengthModifier::GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const { return false; }

// Linux XP2 RVA 0x2350980
bool AdjustPlayerStrengthModifier::GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::string & value) const { return false; }

} // namespace GameEffects::Effects
