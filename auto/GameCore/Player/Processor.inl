#pragma once
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Game/Processor.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Phase/Processor.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/IInstance.inl"
#include "GameCore/Context/Parameters.inl"
#include "GameCore/Map/UnitContainer.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "Types/StaticArray.inl"
#include "FAutoVariableAccess.inl"
#include "GameCore/Player/TurnManager.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/CInstance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "GameCore/AI/Control/Functions.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/LayeredPlotCoord.hpp"
#include "GameCore/Messages/GameTurnComplete.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Stopwatch.inl"
#include "GameCore/Unit/Placement.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "Platform/SimpleTimer.hpp"
#include "Serialization/ContainerStreams.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Serialization/IStream.inl"
#include "Serialization/OStream.inl"
#include "String/Buffer.hpp"
#include "String/Buffer.inl"
#include "Types/Vector.inl"
#include "Platform/Logging.hpp"
#include "Platform/Memory.hpp"
#include "Platform/String.hpp"
namespace GameCore::Player {
inline uint Processor::GetActiveAIPlayerCount() {
    uint count = 0;
    for (const auto* player : Manager::GetInstance().GetAlive()) {
        if (!player->IsHuman() && player->IsTurnActive()) ++count;
    }
    return count;
}
}
namespace GameCore::Player {
inline void Processor::SetEndTurnBlockingState(Instance & kPlayer, EndTurnBlockingTypes eEndTurnBlockingType) {
    const EndTurnBlockingTypes previous = kPlayer.m_eEndTurnBlockingType;
    if (previous == eEndTurnBlockingType) return;
    kPlayer.m_eEndTurnBlockingType = eEndTurnBlockingType;
    if (kPlayer.GetID() == GameCore::Context::Globals::GetLocalPlayer()) {
        GameCore::Reporting::Event::Send(0x55f15a7bu,
                                         static_cast<int>(previous), static_cast<int>(eEndTurnBlockingType));
    }
}
}
namespace GameCore::Player {
inline void Processor::DoOverstackedCheck(Instance & kPlayer) {
    if (!kPlayer.IsHuman()) {
        using UnitIDArray = ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0>>;
        UnitIDArray kUnitIDs;
        Units & kUnits = kPlayer.EditUnits();
        kUnits.GetUnitIDs(kUnitIDs);
        for (UnitIDArray::const_iterator itr = kUnitIDs.begin(); itr != kUnitIDs.end(); ++itr) {
            GameCore::Unit::Instance * pkUnit = kUnits.Find(*itr);
            if (pkUnit) {
                bool bMoveMe = false;
                int iNumTurnsFortified = pkUnit->GetFortifyTurns();
                const GameCore::Map::Plot::Instance * pkPlot = pkUnit->GetPlot();
                (void)pkPlot;
                const GameCore::Map::ComponentIDFixedVector & kPlotUnits =
                    GameCore::Context::Globals::GetMap()->GetUnits().GetUnits(pkUnit->GetLayeredLocation());
                for (GameCore::Map::ComponentIDFixedVector::const_iterator itrUnit = kPlotUnits.begin();
                     itrUnit != kPlotUnits.end(); ++itrUnit) {
                    GameCore::Unit::Instance * pkPlotUnit =
                        GameCore::Context::Globals::GetPlayer(itrUnit->GetOwner())
                            .GetUnits().Find(itrUnit->GetID());
                    if (pkPlotUnit && pkUnit != pkPlotUnit) {
                        if (pkPlotUnit->GetOwner() == pkUnit->GetOwner()) {
                            if (GameCore::Unit::Placement::CanShareLocation(pkUnit, pkPlotUnit) &&
                                GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(pkUnit, kPlotUnits, false) >
                                    GameCore::Context::Globals::GetParameters()->PLOT_UNIT_LIMIT()) {
                                if (pkPlotUnit->GetFortifyTurns() >= iNumTurnsFortified) {
                                    bMoveMe = true;
                                }
                            }
                        }
                    }
                }
                if (bMoveMe) {
                    GameCore::Unit::Placement::ValidateRange(pkUnit, 1, true);
                    break;
                }
                GameCore::Unit::Manager::Edit().DoDelayedDeath(pkUnit);
            }
        }
    }
}
}
