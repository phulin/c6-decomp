#include "AutoVariable/ToString.inl"
#include "FixedPointT.inl"
#include "GameCore/Game/CivicNode.hpp"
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

// Linux XP2 RVA 0x297a950
bool GameCore::Game::CivicNode::IsActive() const {
    return m_bActive;
}

namespace GameCore::Game {

// Linux XP2 RVA 0x2746770
GameCore::CivicTypes CivicNode::GetType() const { return m_eType; }

// Linux XP2 RVA 0x29773f0
CivicNode::CivicNode() : m_eType(CivicTypes::NO_CIVIC), m_bActive(true), m_xCost(-1) {}

// Linux XP2 RVA 0x2977420
CivicNode::CivicNode(GameCore::CivicTypes eType, bool bActive, GameCore::FixedPoint xCost) : m_eType(eType), m_bActive(bActive), m_xCost(xCost) {}

// Linux XP2 RVA 0x2746780
GameCore::FixedPoint CivicNode::GetCost() const {
    return m_xCost;
}

// Linux XP2 RVA 0x27467a0
const GameCore::Game::CivicList & CivicNode::GetPrereqs() const {
    return m_vPrereqs;
}

// Linux XP2 RVA 0x2977450
void CivicNode::AddPrereq(GameCore::CivicTypes ePrereq) {
    const auto found = eastl::find_if(m_vPrereqs.begin(), m_vPrereqs.end(),
        [ePrereq](GameCore::CivicTypes value) { return value == ePrereq; });
    if (!found || found == m_vPrereqs.end()) m_vPrereqs.push_back(ePrereq);
}

// Linux XP2 RVA 0x2977500
AutoVariableString CivicNode::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_eType = %i, m_bActive = %i, m_xCost = %d",
        m_eType, m_bActive, m_xCost.AsFloat());
    text += ", m_vPrereqs = ";
    AutoVariable::toStringVec(text, m_vPrereqs);
    return text;
}

} // namespace GameCore::Game

// Linux XP2 RVA 0x2979820
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::CivicNode & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
