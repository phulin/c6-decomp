#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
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
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivArmyKnowledge.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/BarbarianKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledgeOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/WarKnowledgeOpponent.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersStrategy.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/ElementArray.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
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
