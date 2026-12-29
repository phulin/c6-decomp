#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Boost_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentTier.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Tourism.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
inline bool GameCore::Game::TechNode::IsActive() const {
    return m_bActive;
}
namespace GameCore::Game {
inline GameCore::TechTypes TechNode::GetType() const { return m_eType; }
}
namespace GameCore::Game {
inline TechNode::TechNode(GameCore::TechTypes eType, bool bActive, GameCore::FixedPoint xCost) : m_eType(eType), m_bActive(bActive), m_xCost(xCost) {}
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
namespace GameCore::Game {
inline AutoVariableString TechNode::toString() const {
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
inline TechNode::TechNode() : m_eType(TechTypes::NO_TECH), m_bActive(true), m_xCost(-1) {}
}
