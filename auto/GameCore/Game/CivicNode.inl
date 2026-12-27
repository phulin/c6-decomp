#pragma once
#include "GameCore/Game/CivicNode.hpp"
inline bool GameCore::Game::CivicNode::IsActive() const {
    return m_bActive;
}
namespace GameCore::Game {
inline GameCore::CivicTypes CivicNode::GetType() const { return m_eType; }
}
namespace GameCore::Game {
inline GameCore::FixedPoint CivicNode::GetCost() const {
    return m_xCost;
}
}
namespace GameCore::Game {
inline const GameCore::Game::CivicList & CivicNode::GetPrereqs() const {
    return m_vPrereqs;
}
}
namespace GameCore::Game {
inline void CivicNode::AddPrereq(GameCore::CivicTypes ePrereq) {
    const auto found = eastl::find_if(m_vPrereqs.begin(), m_vPrereqs.end(),
        [ePrereq](GameCore::CivicTypes value) { return value == ePrereq; });
    if (!found || found == m_vPrereqs.end()) m_vPrereqs.push_back(ePrereq);
}
}
