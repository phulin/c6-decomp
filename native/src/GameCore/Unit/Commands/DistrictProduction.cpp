#include "GameCore/Unit/Commands/DistrictProduction.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d80130
void DistrictProduction::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d801b0
DistrictProduction* DistrictProduction::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_DistrictProduction.cpp",
        29, 51, 0) DistrictProduction();
}

// Linux XP2 RVA 0x2d801f0
DistrictProduction::DistrictProduction() {
    m_uiCommandTypeHash = Types::DISTRICT_PRODUCTION;
}

// Linux XP2 RVA 0x2d805a0
Request DistrictProduction::MakeRequest() {
    Request request;
    request.eCommand = Manager::Get().GetHandlerIDFromHash(Types::DISTRICT_PRODUCTION);
    return request;
}

} // namespace GameCore::Unit::Commands
