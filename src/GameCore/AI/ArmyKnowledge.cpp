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
#include <algorithm>
#include "Types/Vector.inl"
#include "Types/VectorAt.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"

namespace GameCore::Definition {
// Find comes before At, which uses the same vector access.
template const Unit* DefinitionCollectionWithTypeIndex<Unit>::Find(uint32_t) const;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x1ffec50
void ArmyKnowledge::Initialize() {
    m_armySize.resize(Definitions::GetUnitDefinitions().GetCount());
}

// Linux XP2 RVA 0x1ffec70
void ArmyKnowledge::Uninitialize() {
    m_armySize.deallocate();
}

// Linux XP2 RVA 0x1ffec80
void ArmyKnowledge::IncrementTurn() {
    for (auto& units : m_armySize) {
        auto* info = units.begin();
        while (info != units.end()) {
            if (!info) {
                ++info;
            } else if (info->TurnsSinceObservation++ >= 21) {
                info = units.erase(info);
            } else {
                ++info;
            }
        }
    }
}

// Linux XP2 RVA 0x1ffed10
void ArmyKnowledge::AddUnit(GameCore::UnitTypes unit, const GameCore::PlotCoord& location,
                            uint damage, GameCore::MilitaryFormationTypes formation,
                            uint unitId) {
    const int unitType = static_cast<int>(unit);
    if (unitType >= static_cast<int>(m_armySize.size())) return;

    const auto* map = Context::Globals::GetMap();
    const auto* plot = map->GetPlot(location);
    const GameCore::IDType plotArea = plot->GetArea()->GetID();
    GameCore::IDType plotRegion;
    if (plot->GetRegion()) plotRegion = plot->GetRegion()->GetID();
    else plotRegion = static_cast<GameCore::IDType>(-1);

    bool foundUnit = false;
    for (auto& it : m_armySize[unitType]) {
        if (it.UnitId != unitId) continue;
        foundUnit = true;
        it.TurnsSinceObservation = 0;
        it.Location = location;
        it.AreaId = plotArea;
        it.RegionId = plotRegion;
        it.KnownDamage = static_cast<int>(damage);
        it.MilitaryFormation = formation;
        break;
    }
    if (foundUnit) return;

    m_armySize[unitType].push_back();
    m_armySize[unitType].back().UnitId = unitId;
    m_armySize[unitType].back().Location = location;
    m_armySize[unitType].back().AreaId = plotArea;
    m_armySize[unitType].back().RegionId = plotRegion;
    m_armySize[unitType].back().KnownDamage = static_cast<int>(damage);
    m_armySize[unitType].back().MilitaryFormation = formation;
    m_armySize[unitType].back().TurnsSinceObservation = 0;
}

// Linux XP2 RVA 0x1fff030
int ArmyKnowledge::UnitsAt(uint index, const GameCore::PlotCoord& loc, uint range,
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

// Linux XP2 RVA 0x1ffef20
GameCore::IDType ArmyKnowledge::GetUnit(uint unitType, uint index) const {
    if (unitType >= m_armySize.size()) return static_cast<GameCore::IDType>(-1);
    if (index >= m_armySize[unitType].size()) return static_cast<GameCore::IDType>(-1);
    return m_armySize[unitType][index].UnitId;
}

// Linux XP2 RVA 0x1fff100
int ArmyKnowledge::UnitsIn(uint index, GameCore::IDType area, GameCore::IDType region,
                           GameCore::AI::ArmyKnowledge::UnitInfoList& info) const {
    if (index >= m_armySize.size()) return 0;
    const auto* map = Context::Globals::GetMap();
    (void)map;
    info.clear();
    for (const auto& unit : m_armySize[index]) {
        if (unit.AreaId == area || unit.RegionId == region) info.push_back(unit);
    }
    return static_cast<int>(info.size());
}

// Linux XP2 RVA 0x1ffef80
int ArmyKnowledge::At(uint index, const GameCore::PlotCoord& loc, uint range,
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

// Linux XP2 RVA 0x1fff1a0
int ArmyKnowledge::Units(uint index, GameCore::AI::ArmyKnowledge::UnitInfoList & info) const {
    if (index >= m_armySize.size()) return 0;
    Context::Globals::GetMap();
    info.clear();
    for (const auto& unit : m_armySize[index]) info.push_back(unit);
    return int(info.size());
}

// Linux XP2 RVA 0x1fff230
void ArmyKnowledge::Reset() {
    for (auto& units : m_armySize) units.clear();
}

// Linux XP2 RVA 0x1fff270
void ArmyKnowledge::LogArmyKnowledge(int gameTurn, PlayerTypes owner, Interfaces::ILogFile1* log) const {
    if (!log || m_armySize.size() == 0) return;
    ::String::BasicA units("");
    ::String::BasicA text;
    for (size_t i = 0; i < Definitions::GetUnitDefinitions().GetCount(); ++i) {
        const auto& seen = m_armySize.at(i);
        if (seen.size() == 0) continue;
        // Linux XP2 RVA 0x2002370
        const auto newest = std::max_element(seen.begin(), seen.end(), [](const UnitInfo& a, const UnitInfo& b) {
            return a.TurnsSinceObservation < b.TurnsSinceObservation;
        });
        const int turnsSince = newest != seen.end() ? static_cast<int>(newest->TurnsSinceObservation) : -1;
        text.Format("%s %d %d,", Definitions::GetUnitDefinitions().At(static_cast<uint>(i))->GetUnitType(),
                    seen.size(), turnsSince);
        units += text;
    }
    log->Message("%d, %d, ARMY,, %s", gameTurn, owner, units.c_str());
}

// Linux XP2 RVA 0x20bcfb0
uint ArmyKnowledge::size() const {
    return m_armySize.size();
}

// Linux XP2 RVA 0x20f3390
GameCore::AI::ArmyKnowledge::const_iterator ArmyKnowledge::begin() const {
    return m_armySize.begin();
}

// Linux XP2 RVA 0x20f33a0
GameCore::AI::ArmyKnowledge::const_iterator ArmyKnowledge::end() const {
    return m_armySize.end();
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x1ffec30
ArmyKnowledge::ArmyKnowledge() = default;

// Linux XP2 RVA 0x1ffec40
ArmyKnowledge::~ArmyKnowledge() = default;

// Linux XP2 RVA 0x1ffeee0
int ArmyKnowledge::operator[](uint index) const {
    return index < m_armySize.size() ? int(m_armySize[index].size()) : 0;
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x1ffd7c0
AutoVariableString ArmyKnowledge::toString() const {
    AutoVariableString text;
    int unitType = 0;
    for (auto units = m_armySize.begin(), end = m_armySize.end(); units != end; ++units) {
        text.append_sprintf("Unit %d (%d), ", unitType, units->size());
        for (auto unit = units->begin(), last = units->end(); unit != last; ++unit) {
            text.append_sprintf("ID %d, Last seen %d turns at %d %d, damage %d, Formation %d, region %d area %d, ",
                unit->UnitId, unit->TurnsSinceObservation, unit->Location.x, unit->Location.y,
                unit->KnownDamage, unit->MilitaryFormation, unit->RegionId, unit->AreaId);
        }
        ++unitType;
    }
    return text;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x1ffd770
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::ArmyKnowledge & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
