#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustUnitPostCombatYield.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustUnitStrengthFromCulturalIdentity.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_GrantStrengthPerAdjacentUnitType.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPostCombatYield>> autoregAdjustUnitPostCombatYield;
}
