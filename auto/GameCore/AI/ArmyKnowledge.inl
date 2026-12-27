#pragma once
#include "GameCore/AI/ArmyKnowledge.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/UnitInfo.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Area/Instance.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Region/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "Types/Vector.inl"
#include "Types/VectorAt.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
namespace GameCore::AI {
inline void ArmyKnowledge::Initialize() {
    m_armySize.resize(Definitions::GetUnitDefinitions().GetCount());
}
}
namespace GameCore::AI {
inline void ArmyKnowledge::Uninitialize() {
    m_armySize.deallocate();
}
}
namespace GameCore::AI {
inline int ArmyKnowledge::Units(uint index, GameCore::AI::ArmyKnowledge::UnitInfoList & info) const {
    if (index >= m_armySize.size()) return 0;
    Context::Globals::GetMap();
    info.clear();
    for (const auto& unit : m_armySize[index]) info.push_back(unit);
    return int(info.size());
}
}
namespace GameCore::AI {
inline void ArmyKnowledge::Reset() {
    for (auto& units : m_armySize) units.clear();
}
}
namespace GameCore::AI {
inline uint ArmyKnowledge::size() const {
    return m_armySize.size();
}
}
namespace GameCore::AI {
inline GameCore::AI::ArmyKnowledge::const_iterator ArmyKnowledge::begin() const {
    return m_armySize.begin();
}
}
namespace GameCore::AI {
inline GameCore::AI::ArmyKnowledge::const_iterator ArmyKnowledge::end() const {
    return m_armySize.end();
}
}
namespace GameCore::AI {
inline ArmyKnowledge::ArmyKnowledge() = default;
}
namespace GameCore::AI {
inline ArmyKnowledge::~ArmyKnowledge() = default;
}
