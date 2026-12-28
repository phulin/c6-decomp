#pragma once
#include "GameCore/FreeCities/Instance.hpp"
#include "GameCore/Map/Plot/Instance.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Rules/Cities/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
inline int GameCore::FreeCities::Instance::GetIndex() const {
    return m_cityIndex;
}
inline const GameCore::PlotCoord & GameCore::FreeCities::Instance::GetLocation() const { return m_cityLocation; }
namespace GameCore::FreeCities {
inline int Instance::GetX() const {
    return m_cityLocation.x;
}
}
namespace GameCore::FreeCities {
inline int Instance::GetY() const {
    return m_cityLocation.y;
}
}
#include "c6elems.hpp"
#include "GameCore/Definition/Building.inl"
#include "GameCore/Definition/District.inl"
#include "GameCore/Definition/Unit.inl"
#include "RecycledIDContainer.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/ParentPtr.inl"
#include "GameCore/IndexList.inl"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoArchiveClassContainer.inl"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/TargetList.inl"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/Control/UnitEvaluator.hpp"
#include "GameCore/AI/Governors.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/RegionEvaluator.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/BarbarianAttackForce.hpp"
#include "GameCore/Definition/BarbarianTribe.hpp"
#include "GameCore/Definition/BarbarianTribe_MapCondition.hpp"
#include "GameCore/Definition/BarbarianTribe_MapConditionSet.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Message/ISignal.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitReplace.hpp"
#include "GameCore/Definition/Unit_XP2.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/CityHexspace.hpp"
#include "GameCore/City/Operations/Build.hpp"
#include "GameCore/City/Operations/Manager.hpp"
#include "GameCore/City/Operations/Request.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "fastdelegate/MakeDelegate.inl"
#include "String/BasicT.inl"
#include "GameCore/Utilities/WeightedVector.inl"
inline void GameCore::FreeCities::Instance::InitializeSignals() {
}
namespace GameCore::FreeCities {
inline void Instance::Reset() {
    m_living = false;
    m_turnsSinceLastUnit = 0;
    m_iUrbanDefenses = 0;
    m_retaliationTarget = GameCore::PlayerTypes(-1);
    m_player->GetBehaviorTreeManager().RemoveTree(m_retaliationBehaviorTree);
    m_retaliationBehaviorTree = GameCore::IDType(-1);
    m_buildableUnits.Reset(false);
    m_buildableWalls.Reset(false);
}
}
namespace GameCore::FreeCities {
inline void Instance::Uninitialize() {
    Reset();
}
}
namespace GameCore::FreeCities {
inline AutoVariableString Instance::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("Free City: %d, UrbanDefenses: %d", m_cityIndex, m_iUrbanDefenses);
    return text;
}
}
