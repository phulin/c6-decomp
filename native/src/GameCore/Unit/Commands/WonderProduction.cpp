#include "GameCore/Unit/Commands/WonderProduction.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d92210
void WonderProduction::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d92290
WonderProduction* WonderProduction::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_WonderProduction.cpp",
        32, 51, 0) WonderProduction();
}

// Linux XP2 RVA 0x2d922d0
WonderProduction::WonderProduction() {
    m_uiCommandTypeHash = Types::WONDER_PRODUCTION;
}

// Linux XP2 RVA 0x2d926f0
Request WonderProduction::MakeRequest() {
    Request request;
    request.eCommand = Manager::Get().GetHandlerIDFromHash(Types::WONDER_PRODUCTION);
    return request;
}

} // namespace GameCore::Unit::Commands
