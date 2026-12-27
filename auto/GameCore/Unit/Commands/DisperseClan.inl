#pragma once
#include "GameCore/Unit/Commands/DisperseClan.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "Localization/Functions.hpp"
#include "Data/TypedVariant.hpp"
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
#include "GameCore/Unit/Instance.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"
namespace GameCore::Unit::Commands {
inline void DisperseClan::Register() {
    Manager{}.Edit().Register(Create());
}
}
namespace GameCore::Unit::Commands {
inline Request DisperseClan::MakeRequest() {
    Request request;
    request.eCommand = Manager::Get().GetHandlerIDFromHash(Types::TREAT_WITH_CLAN_DISPERSE);
    return request;
}
}
namespace GameCore::Unit::Commands {
inline DisperseClan::DisperseClan() {
    m_uiCommandTypeHash = Types::TREAT_WITH_CLAN_DISPERSE;
    m_eBarbCampImprovement = Context::Globals::GetMap()->GetImprovementBuilder().GetBarbarianCampImprovement();
    if (const auto* command = Definitions::GetUnitCommandDefinitions().Find(m_uiCommandTypeHash))
        m_uiXPReward = command->GetProperty(0x8d7ed1abu);
}
}
namespace GameCore::Unit::Commands {
inline int DisperseClan::GetDispersalXPReward() {
    const auto* command = Definitions::GetUnitCommandDefinitions().Find(Types::TREAT_WITH_CLAN_DISPERSE);
    return command ? static_cast<int>(command->GetProperty(0x8d7ed1abu)) : 0;
}
}
