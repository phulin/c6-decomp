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
#include "au/GameCore/Unit/Commands/DisperseClan.cpp.h"

namespace GameCore::Unit::Commands {

















} // namespace GameCore::Unit::Commands

namespace GameCore::Unit::Commands {

void DisperseClan::Register() {
    Manager{}.Edit().Register(Create());
}

} // namespace GameCore::Unit::Commands

namespace GameCore::Unit::Commands {

Request DisperseClan::MakeRequest() {
    Request request;
    request.eCommand = Manager::Get().GetHandlerIDFromHash(Types::TREAT_WITH_CLAN_DISPERSE);
    return request;
}

} // namespace GameCore::Unit::Commands

namespace GameCore::Unit::Commands {

Localization::String DisperseClan::GetCommandHelpText(
    GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const {
    Localization::String text = BaseHandler::GetCommandHelpText(ePlayer, pkUnit);
    text << static_cast<int>(m_uiXPReward);
    return text;
}

} // namespace GameCore::Unit::Commands
