#pragma once
#include "GameCore/Game/TechNode.hpp"
inline bool GameCore::Game::TechNode::IsActive() const {
    return m_bActive;
}
namespace GameCore::Game {
inline GameCore::TechTypes TechNode::GetType() const { return m_eType; }
}
namespace GameCore::Game {
inline GameCore::FixedPoint TechNode::GetCost() const {
    return m_xCost;
}
}
namespace GameCore::Game {
inline const GameCore::Game::TechList & TechNode::GetPrereqs() const {
    return m_vPrereqs;
}
}
namespace GameCore::Game {
inline void TechNode::AddPrereq(GameCore::TechTypes ePrereq) {
    const auto found = eastl::find_if(m_vPrereqs.begin(), m_vPrereqs.end(),
        // Linux XP2 RVA 0x2a2d730
        [ePrereq](GameCore::TechTypes value) { return value == ePrereq; });
    if (!found || found == m_vPrereqs.end()) m_vPrereqs.push_back(ePrereq);
}
}
