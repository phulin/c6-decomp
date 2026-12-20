#include "GameCore/Combat/Results.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "Localization/String.hpp"

namespace GameCore::Combat {

// Linux XP2 RVA 0x28e2eb0
Results::Results() = default;

} // namespace GameCore::Combat

// Linux XP2 RVA 0x2100a10
const GameCore::PlotCoord & GameCore::Combat::Results::GetLocation() const { return m_kTargetLocation; }

// Linux XP2 RVA 0x28e07d0
const GameCore::PlotCoord & GameCore::Combat::Results::GetAltSourceLocation() const { return m_kAltSourceLocation; }

// Linux XP2 RVA 0x21b9930
GameCore::CombatTypes GameCore::Combat::Results::GetType() const { return m_eCombatType; }

// Linux XP2 RVA 0x26de520
void GameCore::Combat::Results::SetType(GameCore::CombatTypes value) { this->m_eCombatType = value; }

// Linux XP2 RVA 0x28e09b0
bool GameCore::Combat::Results::GetAttackerAdvances() const { return m_bAttackerAdvances; }

// Linux XP2 RVA 0x28e06f0
void GameCore::Combat::Results::SetAttackerAdvances(bool value) { this->m_bAttackerAdvances = value; }

// Linux XP2 RVA 0x28e0a20
bool GameCore::Combat::Results::GetDefenderRetaliates() const { return m_bDefenderRetaliates; }

// Linux XP2 RVA 0x28e0700
void GameCore::Combat::Results::SetDefenderRetaliates(bool value) { this->m_bDefenderRetaliates = value; }

// Linux XP2 RVA 0x28e3e10
void GameCore::Combat::Results::SetDefenderCaptured(bool value) { this->m_bDefenderCaptured = value; }

// Linux XP2 RVA 0x28e0a40
bool GameCore::Combat::Results::GetLocationIsPillaged() const { return m_bLocationPillaged; }

// Linux XP2 RVA 0x28e07c0
void GameCore::Combat::Results::SetLocationIsPillaged(bool value) { this->m_bLocationPillaged = value; }

// Linux XP2 RVA 0x28e0510
GameCore::WMDTypes GameCore::Combat::Results::GetWMDType() const { return m_eWMDType; }

// Linux XP2 RVA 0x28e0480
void GameCore::Combat::Results::SetWMDType(GameCore::WMDTypes value) { this->m_eWMDType = value; }

// Linux XP2 RVA 0x28e3e20
void GameCore::Combat::Results::SetWMDStrikeRange(int value) { this->m_iWMDStrikeRange = value; }

// Linux XP2 RVA 0x28e0a30
GameCore::WMDStatus GameCore::Combat::Results::GetWMDStatus() const { return m_eWMDStatus; }

// Linux XP2 RVA 0x28e3e30
void GameCore::Combat::Results::SetWMDStatus(GameCore::WMDStatus value) { this->m_eWMDStatus = value; }

// Linux XP2 RVA 0x28e07e0
void GameCore::Combat::Results::SetVisualizeCombat(bool value) { this->m_bVisualize = value; }

// Linux XP2 RVA 0x28e09c0
bool GameCore::Combat::Results::GetAttackerAdvancedVisualization() const { return m_bAttackedAdvancedVis; }

// Linux XP2 RVA 0x28e07f0
void GameCore::Combat::Results::SetAttackerAdvancedVisualization(bool value) { this->m_bAttackedAdvancedVis = value; }

// Linux XP2 RVA 0x28e09d0
GameCore::DefenseTypes GameCore::Combat::Results::GetDefenseType() const { return m_eDefenseType; }

// Linux XP2 RVA 0x28e0750
void GameCore::Combat::Results::SetDefenseType(GameCore::DefenseTypes value) { this->m_eDefenseType = value; }
