#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustUnitPostCombatYield.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IProposedCombatInterface.hpp"
#include "GameEffects/Effects/AdjustUnitStrengthFromCulturalIdentity.hpp"
#include "GameEffects/Effects/GrantStrengthPerAdjacentUnitType.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitPostCombatYield.cpp.h"

// Linux XP2 RVA 0x23d85e0
void GameEffects::Effects::AdjustUnitPostCombatYield::AttachModifier(int modifierId) {
}

// Linux XP2 RVA 0x23d85f0
void GameEffects::Effects::AdjustUnitPostCombatYield::DetachModifier(int modifierId) {
}

// Linux XP2 RVA 0x23d8610
void GameEffects::Effects::AdjustUnitPostCombatYield::BeforeUpdate(int modifierId) {
}

// Linux XP2 RVA 0x23d8620
void GameEffects::Effects::AdjustUnitPostCombatYield::AfterUpdate(int modifierId) {
}

// Linux XP2 RVA 0x23d8560
bool GameEffects::Effects::AdjustUnitPostCombatYield::Apply(
    const GameEffects::ModifierObjectReference & object, int) {
    auto * owner = m_Owner->QueryInterface<GameEffects::IPlayerInterface>();
    auto * proposedCombat = object->TryQueryInterface<GameEffects::IProposedCombatInterface>();
    if (!owner || !proposedCombat) return false;

    const auto * player = owner->GetPlayer();
    auto * combat = proposedCombat->EditCombat();
    if (!player || !combat) return false;

    combat->AddPostCombatYield(
        player->GetID(), m_eYield, m_iPercentDefeatedStrength,
        m_bOnlyWhenDefeatedEarlierEraUnit, m_bReligiousCombat);
    return false;
}

// Linux XP2 RVA 0x2438650
bool GameEffects::Effects::AdjustUnitPostCombatYield::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d83e0
const char * AdjustUnitPostCombatYield::GetTypeName() {
    return "EFFECT_ADJUST_UNIT_POST_COMBAT_YIELD";
}

// Linux XP2 RVA 0x23d83f0
void AdjustUnitPostCombatYield::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d8400
bool AdjustUnitPostCombatYield::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Owner = parameters.Owner;
    m_eYield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    m_iPercentDefeatedStrength = args.GetNumericValue("PercentDefeatedStrength", 0).AsInt();
    m_bOnlyWhenDefeatedEarlierEraUnit = args.GetBooleanValue("OnlyWhenDefeatedEarlierEraUnit", false);
    m_bReligiousCombat = args.GetBooleanValue("ReligiousCombat", false);
    return true;
}

// Linux XP2 RVA 0x23d8600
bool AdjustUnitPostCombatYield::Remove(const GameEffects::ModifierObjectReference & object, int modifierId) { return false; }

// Linux XP2 RVA 0x23d8640
bool AdjustUnitPostCombatYield::GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const { return false; }

// Linux XP2 RVA 0x23d8650
bool AdjustUnitPostCombatYield::GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::string & value) const { return false; }


// Linux XP2 RVA 0x23d8630
void AdjustUnitPostCombatYield::PushTextArguments(LocalizedString&, int, ModifierObjectReference) const {}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitPostCombatYield.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostCombatYield>> autoregAdjustUnitPostCombatYield;
}
