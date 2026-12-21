#include "GameCore/Unit/Commands/RaidClan.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d90480
void RaidClan::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d90500
RaidClan* RaidClan::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_RaidClan.cpp",
        32, 51, 0) RaidClan();
}

// Linux XP2 RVA 0x2d90c40
Request RaidClan::MakeRequest() {
    Request request;
    request.eCommand = Manager::Get().GetHandlerIDFromHash(Types::TREAT_WITH_CLAN_RAID);
    return request;
}

// Linux XP2 RVA 0x2d90570
RaidClan::RaidClan() {
    m_uiCommandTypeHash = Types::TREAT_WITH_CLAN_RAID;
    m_eBarbCampImprovement = Context::Globals::GetMap()->GetImprovementBuilder().GetBarbarianCampImprovement();
}

} // namespace GameCore::Unit::Commands
