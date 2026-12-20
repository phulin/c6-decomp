#include "GameCore/Combat/Member.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Combat/Manager.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "Localization/String.hpp"

namespace GameCore::Combat {

// Linux XP2 RVA 0x26aceb0
Member::PreviewText::PreviewText(GameCore::Combat::Member::PreviewTextType eTypeIn)
    : eType(eTypeIn) {}

} // namespace GameCore::Combat

// Linux XP2 RVA 0x28e0820
const GameCore::Player::ComponentID & GameCore::Combat::Member::GetID() const { return m_ID; }

// Linux XP2 RVA 0x28e3cd0
GameCore::CombatSubTypes GameCore::Combat::Member::GetCombatSubType() const { return m_eCombatSubType; }

// Linux XP2 RVA 0x28e3d50
void GameCore::Combat::Member::SetCombatSubType(GameCore::CombatSubTypes value) { this->m_eCombatSubType = value; }

// Linux XP2 RVA 0x28e3ce0
GameCore::EraTypes GameCore::Combat::Member::GetEra() const { return m_eEra; }

// Linux XP2 RVA 0x28e1590
void GameCore::Combat::Member::SetEra(GameCore::EraTypes value) { this->m_eEra = value; }

// Linux XP2 RVA 0x28e3cc0
const GameCore::PlotCoord & GameCore::Combat::Member::GetLocation() const { return m_kLocation; }
