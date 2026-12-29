#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_QuestData.h"

int main() {
    using namespace GameCore;
    const Quests::QuestData data;
    if (data.m_eState != Quests::QuestStates::INACTIVE) return 1;
    if (data.m_eClient != PlayerTypes::NO_PLAYER || data.m_eActor != PlayerTypes::NO_PLAYER) return 2;
    if (data.m_eType != QuestTypes::NO_QUEST || data.m_iID != -1) return 3;
    if (data.m_iTurnStarted != -1 || data.m_iTurnCompleted != -1) return 4;
    if (data.m_iPrimaryParameter != -1 || data.m_iSecondaryParameter != -1) return 5;
    Barbarian::CampLocation camp, copy;
    if (camp.GetPlotIndex() != -1) return 6;
    camp.SetPlotIndex(47);
    if (&(copy = camp) != &copy || copy.GetPlotIndex() != 47) return 7;
    camp.SetPlotIndex(29);
    if (&(copy = std::move(camp)) != &copy || copy.GetPlotIndex() != 29) return 8;
    if (camp.GetPlotIndex() != 29) return 9;
}
