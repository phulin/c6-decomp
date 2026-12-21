#include "GameCore/Unit/Commands/CondemnHeretic.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d7f130
void CondemnHeretic::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d7f1b0
CondemnHeretic* CondemnHeretic::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_CondemnHeretic.cpp",
        29, 51, 0) CondemnHeretic();
}

// Linux XP2 RVA 0x2d7f1f0
CondemnHeretic::CondemnHeretic() {
    m_uiCommandTypeHash = Types::CONDEMN_HERETIC;
}

// Linux XP2 RVA 0x2d7f910
Request CondemnHeretic::MakeRequest() {
    Request request;
    request.eCommand = Manager::Get().GetHandlerIDFromHash(Types::CONDEMN_HERETIC);
    return request;
}

} // namespace GameCore::Unit::Commands
