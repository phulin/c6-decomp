#pragma once
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_RaidClan.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
namespace GameCore::Unit::Commands {
inline void RaidClan::Register() {
    Manager{}.Edit().Register(Create());
}
}
namespace GameCore::Unit::Commands {
inline Request RaidClan::MakeRequest() {
    Request request;
    request.eCommand = Manager::Get().GetHandlerIDFromHash(Types::TREAT_WITH_CLAN_RAID);
    return request;
}
}
namespace GameCore::Unit::Commands {
inline RaidClan::RaidClan() {
    m_uiCommandTypeHash = Types::TREAT_WITH_CLAN_RAID;
    m_eBarbCampImprovement = Context::Globals::GetMap()->GetImprovementBuilder().GetBarbarianCampImprovement();
}
}
namespace GameCore::Unit::Commands {
inline Localization::String RaidClan::GetCommandHelpText(
    GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const {
    Localization::String text = BaseHandler::GetCommandHelpText(ePlayer, pkUnit);
    const GameCore::PlotCoord kLocation = pkUnit->GetLocation();
    if (kLocation.IsValid()) {
        auto & barbarians = Barbarian::Manager::Edit();
        if (const Barbarian::Instance * pkTribe = barbarians.GetTribeByCampLocation(kLocation)) {
            const auto * pkDefinition = Definitions::GetBarbarianTribeDefinitions().At(
                static_cast<uint>(pkTribe->GetTribeType()));
            if (pkDefinition) {
                int iInterval, iPoints;
                iInterval = pkDefinition->GetProperty(0xbe5fbb29u);
                iPoints = pkDefinition->GetProperty(0xcce287cbu);
                const int iGold = barbarians.GetClansManager().GetRaidClanGoldReward(pkTribe->GetTribeIndex(), ePlayer);
                text << iGold;
                text << std::abs(iPoints);
                text << iInterval;
            }
        }
    }
    return text;
}
}
