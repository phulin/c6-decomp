#pragma once
#include "GameCore/Game/CivicNode.hpp"
#include "AutoVariable/ToString.inl"
#include "FixedPointT.inl"
#include "AutoVariableString.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/Improvement_Tourism.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/StartingCivic.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Utilities/Queue.hpp"
inline bool GameCore::Game::CivicNode::IsActive() const {
    return m_bActive;
}
namespace GameCore::Game {
inline GameCore::CivicTypes CivicNode::GetType() const { return m_eType; }
}
namespace GameCore::Game {
inline CivicNode::CivicNode(GameCore::CivicTypes eType, bool bActive, GameCore::FixedPoint xCost) : m_eType(eType), m_bActive(bActive), m_xCost(xCost) {}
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
namespace GameCore::Game {
inline AutoVariableString CivicNode::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_eType = %i, m_bActive = %i, m_xCost = %d",
        m_eType, m_bActive, m_xCost.AsFloat());
    text += ", m_vPrereqs = ";
    AutoVariable::toStringVec(text, m_vPrereqs);
    return text;
}
}
namespace GameCore::Game {
inline CivicNode::CivicNode() : m_eType(CivicTypes::NO_CIVIC), m_bActive(true), m_xCost(-1) {}
}
