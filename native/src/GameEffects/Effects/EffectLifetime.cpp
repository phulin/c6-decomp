#include "Types/Vector.inl"
#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustAlliancePlayerStrengthModifier.hpp"
#include "GameEffects/Effects/AdjustAttackerStrengthModifier.hpp"
#include "GameEffects/Effects/AdjustCivicBoost.hpp"
#include "GameEffects/Effects/AdjustDefenderStrengthModifier.hpp"
#include "GameEffects/Effects/AdjustExtraUnitCopy.hpp"
#include "GameEffects/Effects/AdjustExtraUnitCopyTag.hpp"
#include "GameEffects/Effects/AdjustPlayerStrengthModifier.hpp"
#include "GameEffects/Effects/AdjustPlotYield.hpp"
#include "GameEffects/Effects/AdjustTechnologyBoost.hpp"
#include "GameEffects/Effects/AdjustUnitCombatUnitCapture.hpp"
#include "GameEffects/Effects/AdjustUnitPostCombatYield.hpp"
#include "GameEffects/Effects/AdjustUnitProduction.hpp"
#include "GameEffects/Effects/AdjustUnitStrengthFromCulturalIdentity.hpp"
#include "GameEffects/Effects/AllianceEffect.hpp"
#include "GameEffects/Effects/AlliancePlayersShareSuzerain.hpp"
#include "GameEffects/Effects/AttachModifierEffect.hpp"
#include "GameEffects/Effects/AttachModifierPlotUnitsEffect.hpp"
#include "GameEffects/Effects/AttachModifierToAdjacentPlotUnits.hpp"
#include "GameEffects/Effects/AttachModifierToMinorCivBonusType.hpp"
#include "GameEffects/Effects/AttachModifierToPlayerType.hpp"
#include "GameEffects/Effects/AttachUnitModifier.hpp"
#include "GameEffects/Effects/DiplomacyBaseEffect.hpp"
#include "GameEffects/Effects/DiplomacySimpleEffect.hpp"
#include "GameEffects/Effects/GrantRouteInRadius.hpp"
#include "GameEffects/Effects/GrantStrengthPerAdjacentUnitType.hpp"
#include "GameEffects/Effects/MapRemoveCliffsInDirection.hpp"
#include "GameEffects/Effects/TooltippedTrackedValue.hpp"
#include "GameEffects/Effects/UnitTeleport.hpp"
#include "GameEffects/ArgumentDefinition.hpp"
#include "GameEffects/Memory/Allocator.inl"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2574c30
AdjustAlliancePlayerStrengthModifier::AdjustAlliancePlayerStrengthModifier() = default;

// Linux XP2 RVA 0x2435870
// Linux XP2 RVA 0x24358a0
AdjustAlliancePlayerStrengthModifier::~AdjustAlliancePlayerStrengthModifier() = default;

// Linux XP2 RVA 0x25751a0
AdjustAttackerStrengthModifier::AdjustAttackerStrengthModifier() = default;

// Linux XP2 RVA 0x24358c0
// Linux XP2 RVA 0x24358f0
AdjustAttackerStrengthModifier::~AdjustAttackerStrengthModifier() = default;

// Linux XP2 RVA 0x247f840
AdjustCivicBoost::AdjustCivicBoost() = default;

// Linux XP2 RVA 0x2431790
// Linux XP2 RVA 0x24317b0
AdjustCivicBoost::~AdjustCivicBoost() = default;

// Linux XP2 RVA 0x25803a0
AdjustDefenderStrengthModifier::AdjustDefenderStrengthModifier() = default;

// Linux XP2 RVA 0x2435d10
// Linux XP2 RVA 0x2435d40
AdjustDefenderStrengthModifier::~AdjustDefenderStrengthModifier() = default;

// Linux XP2 RVA 0x2431b50
// Linux XP2 RVA 0x2431b60
AdjustExtraUnitCopy::~AdjustExtraUnitCopy() = default;

// Linux XP2 RVA 0x2431bb0
// Linux XP2 RVA 0x2431bd0
AdjustExtraUnitCopyTag::~AdjustExtraUnitCopyTag() = default;

// Linux XP2 RVA 0x249cfe0
AdjustPlayerStrengthModifier::AdjustPlayerStrengthModifier() = default;

// Linux XP2 RVA 0x24323a0
// Linux XP2 RVA 0x24323d0
AdjustPlayerStrengthModifier::~AdjustPlayerStrengthModifier() = default;

// Linux XP2 RVA 0x24a7110
AdjustPlotYield::AdjustPlotYield() = default;

// Linux XP2 RVA 0x24327a0
// Linux XP2 RVA 0x24327d0
AdjustPlotYield::~AdjustPlotYield() = default;

// Linux XP2 RVA 0x24acf60
AdjustTechnologyBoost::AdjustTechnologyBoost() = default;

// Linux XP2 RVA 0x2432a30
// Linux XP2 RVA 0x2432a50
AdjustTechnologyBoost::~AdjustTechnologyBoost() = default;

// Linux XP2 RVA 0x2593db0
AdjustUnitCombatUnitCapture::AdjustUnitCombatUnitCapture() = default;

// Linux XP2 RVA 0x24364b0
// Linux XP2 RVA 0x24364e0
AdjustUnitCombatUnitCapture::~AdjustUnitCombatUnitCapture() = default;

// Linux XP2 RVA 0x2614e40
AdjustUnitPostCombatYield::AdjustUnitPostCombatYield() = default;

// Linux XP2 RVA 0x2438660
// Linux XP2 RVA 0x2438680
AdjustUnitPostCombatYield::~AdjustUnitPostCombatYield() = default;

// Linux XP2 RVA 0x24c59c0
AdjustUnitProduction::AdjustUnitProduction() = default;

// Linux XP2 RVA 0x2433520
// Linux XP2 RVA 0x2433550
AdjustUnitProduction::~AdjustUnitProduction() = default;

// Linux XP2 RVA 0x25968e0
AdjustUnitStrengthFromCulturalIdentity::AdjustUnitStrengthFromCulturalIdentity() = default;

// Linux XP2 RVA 0x2436610
// Linux XP2 RVA 0x2436640
AdjustUnitStrengthFromCulturalIdentity::~AdjustUnitStrengthFromCulturalIdentity() = default;

// Linux XP2 RVA 0x2597930
AllianceEffect::AllianceEffect() = default;

// Linux XP2 RVA 0x24366a0
AllianceEffect::~AllianceEffect() = default;

// Linux XP2 RVA 0x2436930
// Linux XP2 RVA 0x2436960
AlliancePlayersShareSuzerain::~AlliancePlayersShareSuzerain() = default;

// Linux XP2 RVA 0x24d0d00
AttachModifierEffect::AttachModifierEffect() = default;

// Linux XP2 RVA 0x2433af0
// Linux XP2 RVA 0x2433b20
AttachModifierEffect::~AttachModifierEffect() = default;

// Linux XP2 RVA 0x259af80
AttachModifierPlotUnitsEffect::AttachModifierPlotUnitsEffect() = default;

// Linux XP2 RVA 0x24369d0
// Linux XP2 RVA 0x2436a00
AttachModifierPlotUnitsEffect::~AttachModifierPlotUnitsEffect() = default;

// Linux XP2 RVA 0x259a9d0
AttachModifierToAdjacentPlotUnits::AttachModifierToAdjacentPlotUnits() = default;

// Linux XP2 RVA 0x2436980
// Linux XP2 RVA 0x24369b0
AttachModifierToAdjacentPlotUnits::~AttachModifierToAdjacentPlotUnits() = default;

// Linux XP2 RVA 0x2617400
AttachModifierToMinorCivBonusType::AttachModifierToMinorCivBonusType() = default;

// Linux XP2 RVA 0x2438790
// Linux XP2 RVA 0x24387c0
AttachModifierToMinorCivBonusType::~AttachModifierToMinorCivBonusType() = default;

// Linux XP2 RVA 0x2617980
AttachModifierToPlayerType::AttachModifierToPlayerType() = default;

// Linux XP2 RVA 0x24387e0
// Linux XP2 RVA 0x2438810
AttachModifierToPlayerType::~AttachModifierToPlayerType() = default;

// Linux XP2 RVA 0x259b510
AttachUnitModifier::AttachUnitModifier() = default;

// Linux XP2 RVA 0x2436a20
// Linux XP2 RVA 0x2436a50
AttachUnitModifier::~AttachUnitModifier() = default;

// Linux XP2 RVA 0x2365e90
DiplomacyBaseEffect::DiplomacyBaseEffect()
    : m_ScoreVisibility(0), m_ReasonVisibility(1), m_ReductionValue(0), m_ReductionTurns(0),
      m_pGameEffects(nullptr), m_modifierId(0), m_playerOwner(nullptr), m_InitialValue(0),
      m_MaxValue(0), m_IncrementValue(0), m_IncrementTurns(0), m_AccumulationValueSet(false),
      m_AccumulationValue(0), m_accumulates(false), m_updateWhileDead(true) {}

// Linux XP2 RVA 0x2434050
// Linux XP2 RVA 0x2434060
DiplomacyBaseEffect::~DiplomacyBaseEffect() = default;

// Linux XP2 RVA 0x2367cd0
DiplomacySimpleEffect::DiplomacySimpleEffect()
    : m_HasMessage(false), m_MessageThrottleTurns(20), m_MessageThreshold(0), m_modifierHash(0),
      m_HasStatement(false), m_HiddenAgenda(false) {}

// Linux XP2 RVA 0x2433e90
// Linux XP2 RVA 0x2434220
DiplomacySimpleEffect::~DiplomacySimpleEffect() = default;

// Linux XP2 RVA 0x261fa80
GrantRouteInRadius::GrantRouteInRadius() = default;

// Linux XP2 RVA 0x2438bc0
GrantRouteInRadius::~GrantRouteInRadius() = default;

// Linux XP2 RVA 0x24ef4c0
GrantStrengthPerAdjacentUnitType::GrantStrengthPerAdjacentUnitType() = default;

// Linux XP2 RVA 0x24348b0
// Linux XP2 RVA 0x24348e0
GrantStrengthPerAdjacentUnitType::~GrantStrengthPerAdjacentUnitType() = default;

// Linux XP2 RVA 0x2434b40
MapRemoveCliffsInDirection::~MapRemoveCliffsInDirection() = default;

// Linux XP2 RVA 0x25fdfd0
TooltippedTrackedValue::TooltippedTrackedValue()
    : m_Amount(0), m_StringHash(0), m_String("") {}

// Linux XP2 RVA 0x2371c70
UnitTeleport::UnitTeleport()
    : m_iMinRange(0), m_iMaxRange(9999), m_bKeepDomain(true) {}

} // namespace GameEffects::Effects
