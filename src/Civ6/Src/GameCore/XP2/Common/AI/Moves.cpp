#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Moves.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "au/GameCore/AI/MoveList.cpp.h"

#include <algorithm>

// XP2 sees both operations before clear(), so the destructor needs no unwind path.
// (conversion instantiation removed)
template void ::Types::Vector<GameCore::AI::Move, ::Types::LinearAlloc::Default<1, 0>>::Destroy(GameCore::AI::Move*, unsigned);

namespace GameCore::AI {

// Linux XP2 RVA 0x215a640
MoveList::~MoveList() { m_moves.clear(); }

// Linux XP2 RVA 0x215a750
void MoveList::Update() {
    m_moves.clear();
    m_moves.resize(m_baseMoves.size());
    for (unsigned i = 0; i < m_baseMoves.size(); ++i) {
        if (m_baseMoves[i] < 0) continue;
        m_moves[i].m_priority = m_baseMoves[i];
        m_moves[i].m_move = static_cast<MoveType>(i);
    }
    std::stable_sort(begin(), end());
}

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

// Linux XP2 RVA 0x215a530
AutoVariableString MoveList::toString() const {
    AutoVariableString text;
    text.reserve(m_baseMoves.size() * 2 + 12);
    text = AutoVariableString("Moves: ");
    for (const auto & move : m_baseMoves) {
        text << move;
        text += ":";
    }
    return text;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x215a4e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::MoveList & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::AI {
MoveList::MoveList() = default;
}
