#include "GameCore/Unit/Commands/HeroGrantRandomTechBoost.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d86ce0
void HeroGrantRandomTechBoost::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d86d60
HeroGrantRandomTechBoost* HeroGrantRandomTechBoost::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_GrantRandomTechBoost.cpp",
        36, 51, 0) HeroGrantRandomTechBoost();
}

// Linux XP2 RVA 0x2d86dd0
HeroGrantRandomTechBoost::HeroGrantRandomTechBoost() {
    m_uiCommandTypeHash = Types::RANDOM_TECH_BOOST;
    Initialize();
}

// Linux XP2 RVA 0x2d873b0
Request HeroGrantRandomTechBoost::MakeRequest() {
    Request request;
    request.eCommand = Manager::Get().GetHandlerIDFromHash(Types::RANDOM_TECH_BOOST);
    return request;
}

} // namespace GameCore::Unit::Commands
