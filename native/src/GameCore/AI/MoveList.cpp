#include "GameCore/AI/MoveList.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/Move.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x215a640
MoveList::~MoveList() { m_moves.clear(); }

// Linux XP2 RVA 0x215a670
void MoveList::Initialize(const char * leaderName, GameCore::CivilizationTypes civ, GameCore::AI::MoveListType listType, GameCore::HandicapTypes difficulty) {
    switch (listType) {
    case MoveListType::TACTICAL_MOVE_LIST:
        Context::Globals::GetGame()->GetGlobalAi().GetTacticsMoveHandler().ExecuteLeaderQuery(
            m_baseMoves, leaderName, civ, difficulty);
        break;
    case MoveListType::HOMELAND_MOVE_LIST:
        Context::Globals::GetGame()->GetGlobalAi().GetHomelandMoveHandler().ExecuteLeaderQuery(
            m_baseMoves, leaderName, civ, difficulty);
        break;
    }
}

// Linux XP2 RVA 0x215a6f0
void MoveList::Modify(GameCore::AgendaTypes agenda, GameCore::AI::MoveListType listType, GameCore::HandicapTypes difficulty) {
    switch (listType) {
    case MoveListType::TACTICAL_MOVE_LIST:
        Context::Globals::GetGame()->GetGlobalAi().GetTacticsMoveHandler().ExecuteAgendaQuery(
            m_baseMoves, agenda, difficulty);
        break;
    case MoveListType::HOMELAND_MOVE_LIST:
        Context::Globals::GetGame()->GetGlobalAi().GetHomelandMoveHandler().ExecuteAgendaQuery(
            m_baseMoves, agenda, difficulty);
        break;
    }
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x215a610
MoveList::MoveList() = default;

} // namespace GameCore::AI
