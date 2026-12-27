#include "AutoVariable/ToString.inl"
#include "FixedPointT.inl"
#include "GameCore/Game/TechNode.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/Definition/BoostName.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GovernmentTier.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_Tourism.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Utilities/Queue.hpp"

// Linux XP2 RVA 0x2a2e460
bool GameCore::Game::TechNode::IsActive() const {
    return m_bActive;
}

namespace GameCore::Game {

// Linux XP2 RVA 0x276a270
GameCore::TechTypes TechNode::GetType() const { return m_eType; }

// Linux XP2 RVA 0x2a2c520
TechNode::TechNode() : m_eType(TechTypes::NO_TECH), m_bActive(true), m_xCost(-1) {}

// Linux XP2 RVA 0x2a2c550
TechNode::TechNode(GameCore::TechTypes eType, bool bActive, GameCore::FixedPoint xCost) : m_eType(eType), m_bActive(bActive), m_xCost(xCost) {}

// Linux XP2 RVA 0x276a280
GameCore::FixedPoint TechNode::GetCost() const {
    return m_xCost;
}

// Linux XP2 RVA 0x276a2a0
const GameCore::Game::TechList & TechNode::GetPrereqs() const {
    return m_vPrereqs;
}

// Linux XP2 RVA 0x2a2c580
void TechNode::AddPrereq(GameCore::TechTypes ePrereq) {
    const auto found = eastl::find_if(m_vPrereqs.begin(), m_vPrereqs.end(),
        // Linux XP2 RVA 0x2a2d730
        [ePrereq](GameCore::TechTypes value) { return value == ePrereq; });
    if (!found || found == m_vPrereqs.end()) m_vPrereqs.push_back(ePrereq);
}

// Linux XP2 RVA 0x2a2c630
AutoVariableString TechNode::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_eType = %i, m_bActive = %i, m_xCost = %d",
        m_eType, m_bActive, m_xCost.AsFloat());
    text += ", m_vPrereqs = ";
    AutoVariable::toStringVec(text, m_vPrereqs);
    return text;
}

} // namespace GameCore::Game

// Linux XP2 RVA 0x2a2d6e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::TechNode & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
