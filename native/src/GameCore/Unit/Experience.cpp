#include "FixedPointT.inl"
#include "GameCore/ParentPtr.inl"
#include "Types/Vector.inl"
#include "GameCore/Unit/Experience.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/UnitPromotionCollection.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Reporting/Notification/Instance.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c180e0
Experience::~Experience() = default;

// Linux XP2 RVA 0x213cfe0
const Experience::NameString& Experience::GetVeteranName() const {
    return m_sVeteranName;
}

// Linux XP2 RVA 0x2422fe0
void Experience::ChangePromoteNoFinishMoves(int iModifier) {
    // XP2 increments once regardless of the supplied modifier.
    ++m_iPromoteNoFinishMoves;
}

// Linux XP2 RVA 0x2c18100
void Experience::Initialize(Instance* pUnit) {
    m_pUnit = pUnit;
    Reset();
}

// Linux XP2 RVA 0x2c181c0
bool Experience::CanPromote() const {
    return m_bCanPromote;
}

// Linux XP2 RVA 0x2c18730
int Experience::GetExperiencePoints() const {
    return m_iExperience;
}

// Linux XP2 RVA 0x2c189e0
int Experience::GetLevel() const {
    return m_iLevel;
}

// Linux XP2 RVA 0x2ce4520
void Experience::SetExperienceLocked(bool bExpLocked) {
    m_bExperienceLocked = bExpLocked;
}

// Linux XP2 RVA 0x2c17fe0
Experience::Experience() {
    Reset();
}

// Linux XP2 RVA 0x2c18330
bool Experience::HasPromotion(UnitPromotionTypes ePromotion) const {
    return m_abPromotionsEarned[static_cast<int>(ePromotion)];
}

// Linux XP2 RVA 0x2c18350
::Types::Vector<UnitPromotionTypes, ::Types::LinearAlloc::Default<1, 0> > Experience::GetPromotions() const {
    ::Types::Vector<UnitPromotionTypes, ::Types::LinearAlloc::Default<1, 0>> result;
    for (uint i = 0; i < m_abPromotionsEarned.size(); ++i) {
        const auto promotion = static_cast<UnitPromotionTypes>(i);
        if (m_abPromotionsEarned[i]) result.push_back(promotion);
    }
    return result;
}

// Linux XP2 RVA 0x2c18460
void Experience::GrantPromotion(UnitPromotionTypes ePromotion, bool bIgnoreRandomPromotionCheck) {
    if (!CanEarnPromotion(ePromotion, bIgnoreRandomPromotionCheck)) return;
    EditPlayer().EditUnits().SetPromotionSelected(m_pUnit->GetID(), ePromotion, false);
    SetPromotion(ePromotion);
}

// Linux XP2 RVA 0x2c18d30
void Experience::SetVeteranName(Experience::NameString sName) {
    m_sVeteranName = sName;
    Reporting::Event::Send(Reporting::Event::Type(0xa479f83fu), m_pUnit->GetComponentID());
}

// Linux XP2 RVA 0x2c18d00
void Experience::ChangeAttackingExperienceModifier(int iDelta) {
    m_xAttackingExperienceModifierPercent += FixedPoint(iDelta);
}

// Linux XP2 RVA 0x2c18db0
void Experience::SetLevelAndExperience(int iLevel, int iExperience) {
    m_bCanPromote = false;
    m_bCanPromoteNotifyNeeded = false;
    m_iLevel = iLevel;
    m_bExperienceLocked = false;
    m_iExperience = 0;
    ChangeExperience(iExperience);
}

// Linux XP2 RVA 0x2c186f0
int Experience::GetExperienceForNextLevel() const {
    const int multiplier = Context::Globals::GetParameters()->EXPERIENCE_NEEDED_FOR_NEXT_LEVEL_MULTIPLIER();
    const int square = static_cast<int>(static_cast<double>(m_iLevel) * m_iLevel);
    return 3 * (multiplier * ((square + m_iLevel) / 2));
}

// Linux XP2 RVA 0x2c18d80
int Experience::GetExperienceForLevel(int curLevel) {
    const int multiplier = Context::Globals::GetParameters()->EXPERIENCE_NEEDED_FOR_NEXT_LEVEL_MULTIPLIER();
    const int square = static_cast<int>(static_cast<double>(curLevel) * curLevel);
    return 3 * (multiplier * ((square + curLevel) / 2));
}

// Linux XP2 RVA 0x2c18060
void Experience::Reset() {
    m_bCanPromote = m_bCanPromoteNotifyNeeded = m_bExperienceLocked = false;
    m_iExperience = 0;
    m_iLevel = 1;
    m_iStoredPromotions = m_iPromoteNoFinishMoves = 0;
    m_xGeneralExperienceModifier = 1;
    m_xAttackingExperienceModifierPercent = 0;
    m_sVeteranName.Empty();
    m_abPromotionsEarned.clear();
    m_abPromotionsEarned.resize(Definitions::GetUnitPromotionDefinitions().GetCount(), false);
    m_uiPromotionArraySize = m_abPromotionsEarned.size();
}

// Linux XP2 RVA 0x2c18cc0
void Experience::ChangeGeneralExperienceModifier(int iDelta) {
    m_xGeneralExperienceModifier += FixedPoint(iDelta * 0.01f);
}

// Linux XP2 RVA 0x2c183d0
void Experience::SetPromotion(UnitPromotionTypes ePromotion) {
    m_abPromotionsEarned[static_cast<int>(ePromotion)] = true;
    Context::Globals::GetGame()->GetSignals().OnUnitPromotionEarned.Dispatch(m_pUnit.edit(), ePromotion);
    Reporting::Event::Send(Reporting::Event::Type(0x661109d9u), m_pUnit->GetComponentID(), static_cast<int>(ePromotion));
}

// Linux XP2 RVA 0x2c18be0
FixedPoint Experience::GetExperienceModifier(bool bIsUnitAttacking) const {
    FixedPoint government(0);
    const auto& bonuses = Player::Bonuses::Get(m_pUnit->GetOwner());
    const int bonus = bonuses.GetTotalBonus(static_cast<GovernmentBonusTypes>(0xc819e0a3u));
    government += FixedPoint(bonus * 0.01f);
    FixedPoint attack(0);
    if (bIsUnitAttacking) attack += FixedPoint(m_xAttackingExperienceModifierPercent.AsFloat() * 0.01f);
    return m_xGeneralExperienceModifier + government + attack;
}

} // namespace GameCore::Unit

// Linux XP2 RVA 0x28bcd50
void GameCore::Unit::Experience::ChangeStoredPromotions(int value) { this->m_iStoredPromotions += value; }
