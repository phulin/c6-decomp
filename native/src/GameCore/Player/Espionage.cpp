#include "FAutoVariableAccess.inl"
#include "FAutoVariableDestructor.inl"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/ParentPtr.inl"

namespace GameCore::Player {

// Linux XP2 RVA 0x2af47c0
const GameCore::Player::Instance & Espionage::GetPlayer() const {
    return *m_pPlayer;
}

// Linux XP2 RVA 0x2af4be0
GameCore::Player::Instance & Espionage::EditPlayer() {
    return *m_pPlayer;
}

} // namespace GameCore::Player
#include "GameCore/Player/CounterSpyYieldAward.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Reporting/Notification/Instance.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2af0df0
Espionage::~Espionage() = default;

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x21d63a0
int Espionage::GetNumSpiesOffMap() const {
    return m_OffMapSpies.get().size();
}

// Linux XP2 RVA 0x2421980
void Espionage::ChangeGlobalOffenseBonus(int iDelta) {
    m_iGlobalOffenseBonus = m_iGlobalOffenseBonus.get() + iDelta;
}

// Linux XP2 RVA 0x24219a0
void Espionage::ChangeGlobalDefenseBonus(int iDelta) {
    m_iGlobalDefenseBonus = m_iGlobalDefenseBonus.get() + iDelta;
}

// Linux XP2 RVA 0x24219d0
void Espionage::ChangeExtraStealTechBoosts(int iDelta) {
    m_iExtraStealTechBoosts = m_iExtraStealTechBoosts.get() + iDelta;
}

// Linux XP2 RVA 0x27cf250
const GameCore::Player::MissionHistoryList & Espionage::GetMissionHistories() const {
    return m_MissionHistories.get();
}

// Linux XP2 RVA 0x2bea380
int Espionage::GetGlobalOffenseBonus() const {
    return m_iGlobalOffenseBonus.get();
}

// Linux XP2 RVA 0x2bea3c0
int Espionage::GetGlobalDefenseBonus() const {
    return m_iGlobalDefenseBonus.get();
}

// Linux XP2 RVA 0x2db58c0
int Espionage::GetExtraStealTechBoosts() const {
    return m_iExtraStealTechBoosts.get();
}

// Linux XP2 RVA 0x2704950
const GameCore::Player::OffMapSpy * Espionage::GetNthOffMapSpy(int iIndex) const {
    return &m_OffMapSpies.get()[iIndex];
}

// Linux XP2 RVA 0x2af1ad0
void Espionage::DoTurn() {
    TurnStartExpireSources();
    TurnStartReturnSpies();
    CheckNotifications();
}

// Linux XP2 RVA 0x2af3060
void Espionage::AddCounterSpyYieldAwardPerLevel(GameCore::YieldTypes eYield, int iAmount, int iPerXAmount) {
    const CounterSpyYieldAward entry{eYield, iAmount, iPerXAmount};
    m_aCounterSpyYieldAward.edit().push_back(entry);
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x21d6390
int GameCore::Player::Espionage::GetSpyCapacity() const { return m_iSpyCapacity.get(); }

namespace GameCore::Player {

// Linux XP2 RVA 0x2af1f30
void Espionage::ChangeSpyCapacity(int iDelta) {
    if (m_pPlayer->IsMajor()) {
        m_iSpyCapacity = m_iSpyCapacity.get() + iDelta;
    } else {
        m_iSpyCapacity = 0;
    }
}

} // namespace GameCore::Player
