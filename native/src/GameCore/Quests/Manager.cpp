#include "GameCore/WorldBuilder/Manager.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Game/Functions.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Quest.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/IndexList.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Quests/Logic/BaseQuest.hpp"
#include "GameCore/Quests/Logic/ClearBarbarianCamp.hpp"
#include "GameCore/Quests/Logic/ConvertCapitalToReligion.hpp"
#include "GameCore/Quests/Logic/RecruitGreatPersonClass.hpp"
#include "GameCore/Quests/Logic/SendTradeRoute.hpp"
#include "GameCore/Quests/Logic/TrainUnitType.hpp"
#include "GameCore/Quests/Logic/TriggerCivicBoost.hpp"
#include "GameCore/Quests/Logic/TriggerTechBoost.hpp"
#include "GameCore/Quests/Logic/ZoneDistrictType.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"

namespace GameCore::Quests {

// Linux XP2 RVA 0x26a7710
void Manager::DoTurn() {
    CleanupFinishedQuests();
}


uint Manager::ms_uiComponentIndex;
uint Manager::ms_uiComponentID;

// Linux XP2 RVA 0x26a6e50
const Manager & Manager::Get() {
    return *static_cast<const Manager*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x26a6e70
Manager & Manager::Edit() {
    return *static_cast<Manager*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x26a6e90
void Manager::RegisterComponent(const char * pszComponentID, Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x26a8d10
Game::Instance & Manager::EditParent() {
    return static_cast<Game::Instance&>(*m_pkParent);
}

// Linux XP2 RVA 0x2c958b0
eastl::vector<QuestData, eastl::allocator> & Manager::GetCurrentQuestData() {
    return m_vCurrentQuestData.edit();
}

// Linux XP2 RVA 0x26a7400
void Manager::Reset() {
    m_iNumQuestsEverAssigned = 0;
    m_vCurrentQuestData.edit().clear();
    m_vCompletedQuestData.edit().clear();
    m_vpQuestLogic.Reset();
}

// Linux XP2 RVA 0x26a7640
void Manager::Uninitialize() {
    m_syncArchive.SetID(0xffffffffu);
    UnsubscribeFromSignals();
    m_iNumQuestsEverAssigned = 0;
    m_vCurrentQuestData.edit().clear();
    m_vCompletedQuestData.edit().clear();
    m_vpQuestLogic.edit().clear();
}

// Linux XP2 RVA 0x26a76c0
void Manager::UnsubscribeFromSignals() {
    if (Context::Globals::GetContext()->GetWorldBuilder().IsActive()) return;
    EditParent();
    m_onPlayersMet.Unsubscribe();
    m_onPlayerChangeEra.Unsubscribe();
    m_onGameEraChanged.Unsubscribe();
}

// Linux XP2 RVA 0x26a7720
void Manager::CleanupFinishedQuests() {
    auto it = m_vCurrentQuestData.edit().begin();
    while (it != m_vCurrentQuestData.edit().end()) {
        if (it->m_eState == QuestStates::COMPLETED)
            m_vCompletedQuestData.edit().push_back(*it);
        else if (it->m_eState != QuestStates::CANCELLED) {
            ++it;
            continue;
        }
        it = m_vCurrentQuestData.edit().erase(it);
    }
}

// Linux XP2 RVA 0x26a77d0
bool Manager::HasActiveQuestFromPlayer(PlayerTypes eActor, PlayerTypes eFromPlayer, QuestTypes eQuest) const {
    for (const auto& q : m_vCurrentQuestData.get())
        if (q.m_eState == QuestStates::ACTIVE && q.m_eActor == eActor &&
            q.m_eClient == eFromPlayer && q.m_eType == eQuest) return true;
    return false;
}

// Linux XP2 RVA 0x26a7850
int Manager::CountActiveQuestsFromPlayer(PlayerTypes eActor, PlayerTypes eFromPlayer) const {
    int count = 0;
    for (const auto& q : m_vCurrentQuestData.get())
        if (q.m_eState == QuestStates::ACTIVE && q.m_eActor == eActor && q.m_eClient == eFromPlayer)
            ++count;
    return count;
}

// Linux XP2 RVA 0x26a7fc0
void Manager::OnPlayersMet(Player::Instance * pFirstPlayer, Player::Instance * pSecondPlayer) {
    if (!pFirstPlayer || !pSecondPlayer) return;
    AttemptNewQuests(pFirstPlayer->GetID(), pSecondPlayer->GetID());
    AttemptNewQuests(pSecondPlayer->GetID(), pFirstPlayer->GetID());
}

// Linux XP2 RVA 0x26a80e0
void Manager::OnPlayerChangeEra(PlayerTypes ePlayer, EraTypes eOldEra, EraTypes eNewEra) {
    for (auto client : Player::Manager::Get().GetWasEverAliveIDs())
        AttemptNewQuests(client, ePlayer);
}

// Linux XP2 RVA 0x26a8030
void Manager::OnGameEraChanged(EraTypes eOldEra, EraTypes eNewEra) {
    const auto& players = Player::Manager::Get();
    for (auto client : players.GetWasEverAliveIDs())
        for (auto actor : players.GetWasEverAliveIDs())
            AttemptNewQuests(client, actor);
}

} // namespace GameCore::Quests
