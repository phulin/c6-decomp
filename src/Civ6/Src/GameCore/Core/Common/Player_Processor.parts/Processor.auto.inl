#pragma once
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Phase_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_TurnManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Reconstruction/inc/GameCore/AI/Control/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_GameTurnComplete.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.parts/Type.inl"
#include "Civ6/Src/GameCore/Shared/Stopwatch.parts/Stopwatch.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/Platform/Common/Platform_Time.h"
#include "Reconstruction/src/Serialization/ContainerStreams.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Reconstruction/src/Platform/Logging.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Platform/String.hpp"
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
