#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_DisperseClan.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCommand.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Unit/Commands/DisperseClan.cpp.h"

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
