#include "GameCore/Unit/Commands/DisperseClan.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/UnitCommand.hpp"
#include "GameCore/Definition/UnitCommandCollection.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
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
        m_uiXPReward = static_cast<int>(command->GetProperty(0x8d7ed1abu));
}

// Linux XP2 RVA 0x2d80080
int DisperseClan::GetDispersalXPReward() {
    const auto* command = Definitions::GetUnitCommandDefinitions().Find(Types::TREAT_WITH_CLAN_DISPERSE);
    return command ? static_cast<int>(command->GetProperty(0x8d7ed1abu)) : 0;
}

} // namespace GameCore::Unit::Commands
