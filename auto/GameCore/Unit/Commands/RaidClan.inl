#pragma once
#include "GameCore/Unit/Commands/RaidClan.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/PlotCoordOperations.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Barbarian/Instance.hpp"
#include "GameCore/Definition/BarbarianTribe.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/YieldTypes.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "FixedPointT.inl"
#include "GameCore/Message/Signal.inl"
#include "Platform/Memory.hpp"
namespace GameCore::Unit::Commands {
inline void RaidClan::Register() {
    Manager{}.Edit().Register(Create());
}
}
namespace GameCore::Unit::Commands {
inline RaidClan* RaidClan::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_RaidClan.cpp",
        32, 51, 0) RaidClan();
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
