#include "Localization/Functions.hpp"
#include "GameCore/Unit/Commands/DisperseClan.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/UnitCommand.hpp"
#include "GameCore/Definition/UnitCommandCollection.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d7fca0
void DisperseClan::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d7fd20
DisperseClan* DisperseClan::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_DisperseClan.cpp",
        29, 51, 0) DisperseClan();
}

// Linux XP2 RVA 0x2d800c0
Request DisperseClan::MakeRequest() {
    Request request;
    request.eCommand = Manager::Get().GetHandlerIDFromHash(Types::TREAT_WITH_CLAN_DISPERSE);
    return request;
}

// Linux XP2 RVA 0x2d7fd90
DisperseClan::DisperseClan() {
    m_uiCommandTypeHash = Types::TREAT_WITH_CLAN_DISPERSE;
    m_eBarbCampImprovement = Context::Globals::GetMap()->GetImprovementBuilder().GetBarbarianCampImprovement();
    if (const auto* command = Definitions::GetUnitCommandDefinitions().Find(m_uiCommandTypeHash))
        m_uiXPReward = command->GetProperty(0x8d7ed1abu);
}

// Linux XP2 RVA 0x2d80080
int DisperseClan::GetDispersalXPReward() {
    const auto* command = Definitions::GetUnitCommandDefinitions().Find(Types::TREAT_WITH_CLAN_DISPERSE);
    return command ? static_cast<int>(command->GetProperty(0x8d7ed1abu)) : 0;
}

// Linux XP2 RVA 0x2d7fe20
bool DisperseClan::CanStart(const GameCore::Unit::Instance* pkUnit, const Command& kRequest,
                            bool bIsExclusionTest, ResultsType* pkResults) {
    if (!Barbarian::Manager::Get().GetClansManager().IsActive()) return false;
    if (!pkUnit->CanMove()) return false;

    const GameCore::PlotCoord location(pkUnit->GetLocation());
    if (!location.IsValid()) return false;

    const auto* map = Context::Globals::GetMap();
    if (!map) return false;

    const auto* plot = map->GetPlot(location);
    if (!plot || !pkUnit->IsCombat()) return false;

    const auto improvement = plot->GetImprovementType();
    if (improvement == static_cast<GameCore::ImprovementTypes>(-1) || improvement != m_eBarbCampImprovement) {
        if (pkResults) {
            Localization::String text("LOC_UNITCOMMAND_FAILURE_CLANS_NOT_ON_CAMP");
            Reporting::AddString(*pkResults, 0x87150719u, text);
        }
        return false;
    }

    if (pkResults) {
        const Localization::String text = GetCommandHelpText(pkUnit->GetOwner(), pkUnit);
        Reporting::AddString(*pkResults, 0xa3540d8du, text);
    }
    return true;
}

// Linux XP2 RVA 0x2d7ff80
void DisperseClan::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    if (!pkUnit) return;

    const GameCore::PlotCoord location(pkUnit->GetLocation());
    if (!location.IsValid()) return;

    const auto* plot = Context::Globals::GetMap()->GetPlot(location);
    if (!plot) return;

    plot->GetImprovementType();
    pkUnit->FinishMoves();
    Barbarian::Manager::Edit().EditClansManager().ClearCamp(location, pkUnit->GetOwner(), pkUnit);
    BaseHandler::Start(pkUnit, kCommand);
}

// Linux XP2 RVA 0x2d80040
Localization::String DisperseClan::GetCommandHelpText(
    GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const {
    Localization::String text = BaseHandler::GetCommandHelpText(ePlayer, pkUnit);
    text << static_cast<int>(m_uiXPReward);
    return text;
}

} // namespace GameCore::Unit::Commands
