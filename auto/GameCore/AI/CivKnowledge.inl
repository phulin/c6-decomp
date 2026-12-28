#pragma once
#include "GameCore/AI/CivKnowledge.hpp"
namespace GameCore::AI {
inline const GameCore::AI::WarKnowledge & CivKnowledge::GetWarKnowledge(GameCore::PlayerTypes opponent) const {
    return m_warKnowledge[int(opponent)];
}
}
namespace GameCore::AI {
inline GameCore::AI::WarKnowledge & CivKnowledge::EditWarKnowledge(GameCore::PlayerTypes opponent) {
    return m_warKnowledge[int(opponent)];
}
}
namespace GameCore::AI {
inline uint CivKnowledge::NumKnownCamps() const {
    return m_barbarians.size();
}
}
namespace GameCore::AI {
inline uint CivKnowledge::NumKnownCities() const {
    return unsigned(m_knownCities.size());
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint CivKnowledge::GetAverageYield(GameCore::YieldTypes yield) const {
    return m_yieldAverage[int(yield)];
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint CivKnowledge::GetYieldError(GameCore::YieldTypes yield) const {
    return m_yieldError[int(yield)];
}
}
namespace GameCore::AI {
inline void CivKnowledge::IntroducePlayer(GameCore::PlayerTypes player) {
    if (player == static_cast<GameCore::PlayerTypes>(-1)) return;
    auto & army = m_playerArmies[int(player)];
    army.Initialize();
    army.Reset();
}
}
namespace GameCore::AI {
inline int CivKnowledge::GetTotalHostileArmiesOfType(GameCore::UnitTypes eUnitType) const {
    return m_totalHostileArmiesOfType[int(eUnitType)];
}
}
namespace GameCore::AI {
inline const GameCore::AI::CivKnowledge::BarbarianKnowledgeList & CivKnowledge::GetKnownBarbCamps() const {
    return m_barbarians;
}
}
namespace GameCore::AI {
inline const GameCore::AI::TradeKnowledge & CivKnowledge::GetTradeKnowledge() const {
    return m_tradeKnowledge;
}
}
#include "GameCore/AI/UnitInfo.hpp"
#include "Types/Vector.inl"
#include "AutoVariable/ToString.inl"
#include "GameCore/AI/CivArmyKnowledge.inl"
#include "GameCore/Map/Area/Instance.inl"
#include "GameCore/Map/Region/Instance.inl"
#include "GameCore/Definition/Unit.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Player/Instance.inl"
#include "FixedPointT.inl"
#include "AutoVariableString.hpp"
#include "GameCore/AI/BarbarianKnowledge.inl"
#include "GameCore/AI/CityKnowledge.inl"
#include "GameCore/AI/CityKnowledgeOwner.inl"
#include "GameCore/AI/DistrictDefenses.hpp"
#include "GameCore/AI/PlayerKnowledge.hpp"
#include "GameCore/AI/WarKnowledgeOpponent.inl"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/GlobalParametersStrategy.inl"
#include "GameCore/Context/Parameters.inl"
#include "GameCore/IndexList.inl"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "Serialization/Array.inl"
#include "Serialization/ElementArray.inl"
#include "Serialization/FieldStreams.inl"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
namespace GameCore::AI {
inline bool CivKnowledge::GetFullArmyAt(GameCore::PlayerTypes player, const GameCore::PlotCoord & location,
                                 uint range, ArmyInfo & info, uint turnsSinceSeen) const {
    info.clear();
    const uint numUnitTypes = GameCore::Definitions::GetUnitDefinitions().GetCount();
    ::Types::Vector<GameCore::AI::UnitInfo, ::Types::LinearAlloc::Default<1, 0> > unitInfo;
    for (uint i = 0; i < numUnitTypes; ++i) {
        const int num = m_playerArmies[int(player)].UnitsAt(i, location, range, unitInfo, UINT32_MAX);
        for (GameCore::AI::UnitInfo unit : unitInfo) {
            if (unit.TurnsSinceObservation > turnsSinceSeen) continue;
            info.push_back(ArmyUnitInfo(GameCore::UnitTypes(int(i)), unit.Location));
        }
    }
    return info.size() != 0;
}
}
namespace GameCore::AI {
inline void CivKnowledge::UnitKilledBy(const GameCore::Unit::Instance * unit, GameCore::PlayerTypes player) {
    if (!unit || player == static_cast<GameCore::PlayerTypes>(-1)) return;
    if (unit->GetOwner() == m_owner)
        m_warKnowledge[int(player)].EnemyKilledMyUnit(unit);
    else
        m_warKnowledge[int(unit->GetOwner())].KilledEnemyUnit(unit);
}
}
namespace GameCore::AI {
inline const GameCore::AI::CityKnowledge & CivKnowledge::GetKnownCity(uint i) const {
    return m_knownCities[i];
}
}
