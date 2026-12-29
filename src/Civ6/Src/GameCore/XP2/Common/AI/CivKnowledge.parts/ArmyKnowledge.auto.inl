#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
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
}
namespace GameCore::AI {
}
namespace GameCore::AI {
inline int ArmyKnowledge::UnitsAt(uint index, const GameCore::PlotCoord& loc, uint range,
                           GameCore::AI::ArmyKnowledge::UnitInfoList& info,
                           uint numTurns) const {
    if (index >= m_armySize.size()) return 0;
    const auto* map = Context::Globals::GetMap();
    info.clear();
    for (const auto& unit : m_armySize[index]) {
        if (static_cast<int>(numTurns) >= 0 && unit.TurnsSinceObservation > numTurns) continue;
        if (static_cast<uint>(map->GetPlotDistance(loc, unit.Location)) <= range)
            info.push_back(unit);
    }
    return static_cast<int>(info.size());
}
}
namespace GameCore::AI {
inline int ArmyKnowledge::At(uint index, const GameCore::PlotCoord& loc, uint range,
                      uint numTurns) const {
    int numInRange = 0;
    if (index >= m_armySize.size()) return numInRange;
    const auto* map = Context::Globals::GetMap();
    for (const auto& info : m_armySize[index]) {
        if (info.TurnsSinceObservation > numTurns) continue;
        if (map->GetPlotDistance(loc, info.Location) <= range) ++numInRange;
    }
    return numInRange;
}
}
