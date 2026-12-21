#include "GameCore/Unit/Commands/Unlevy.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d91500
void Unlevy::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d91580
Unlevy* Unlevy::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Unlevy.cpp",
        26, 51, 0) Unlevy();
}

// Linux XP2 RVA 0x2d915e0
Unlevy::Unlevy() {
    m_uiCommandTypeHash = Types::RELEASE_LEVY;
}

// Linux XP2 RVA 0x2d915c0
GameCore::UnitCommandTypes Unlevy::GetCommandType() {
    return Manager::Get().GetHandlerIDFromHash(Types::RELEASE_LEVY);
}

// Linux XP2 RVA 0x2d91740
Request Unlevy::MakeRequest() {
    Request request;
    request.eCommand = Manager::Get().GetHandlerIDFromHash(Types::RELEASE_LEVY);
    return request;
}

} // namespace GameCore::Unit::Commands
