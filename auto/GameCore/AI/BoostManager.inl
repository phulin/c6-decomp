#pragma once
#include "GameCore/AI/BoostManager.hpp"
#include "AutoVariable/ToString.inl"
#include "FAutoVariableAccess.inl"
#include "FixedPointT.inl"
#include "Types/Vector.inl"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/Control/ControlPriority.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/BoostSupport.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Operation/Operation.inl"
#include "GameCore/AI/Research.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.inl"
#include "GameCore/Definition/Boost.inl"
#include "GameCore/Definition/BoostName.hpp"
#include "GameCore/Definition/Civic.inl"
#include "GameCore/Definition/District.inl"
#include "GameCore/Definition/Improvement.inl"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Technology.inl"
#include "GameCore/Definition/Unit.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/BoostSupportAccess.inl"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Units.hpp"
#include "GameCore/PlotCoord.hpp"
namespace GameCore::AI {
inline const GameCore::Definition::Boost * BoostManager::GetBoostPtr(GameCore::CivicTypes civic) {
    const auto & civicBoosts =
        Definitions::GetCivicDefinitions().At(static_cast<unsigned>(civic))->GetBoostCollectionRef();
    return civicBoosts.GetCount() != 0 ? civicBoosts.At(0) : nullptr;
}
}
namespace GameCore::AI {
inline const GameCore::Definition::Boost * BoostManager::GetBoostPtr(GameCore::TechTypes tech) {
    const auto & techBoosts =
        Definitions::GetTechnologyDefinitions().At(static_cast<unsigned>(tech))->GetBoostCollectionReference();
    return techBoosts.GetCount() != 0 ? techBoosts.At(0) : nullptr;
}
}
namespace GameCore::AI {
inline AutoVariableString BoostManager::toString() const {
    AutoVariableString text;
    text << m_managedBoosts.size();
    text += " of ";
    text << m_allowedActiveBoosts;
    text += " trees managed";
    return text;
}
}
