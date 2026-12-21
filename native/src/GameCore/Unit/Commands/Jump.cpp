#include "GameCore/Unit/Commands/Jump.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/SharedParameters/SingleLocation.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d8a910
void Jump::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d8a990
Jump* Jump::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/UnitCommands/Unit_Commands_Jump.cpp",
        37, 51, 0) Jump();
}

// Linux XP2 RVA 0x2d8a9f0
Jump::Jump() {
    m_uiCommandTypeHash = Types::MOVE_JUMP;
}

// Linux XP2 RVA 0x2d8b120
SharedParameters::InstanceRef Jump::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/UnitCommands/Unit_Commands_Jump.cpp",
        235, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2d8a9d0
GameCore::UnitCommandTypes Jump::GetCommandType() {
    return Manager::Get().GetHandlerIDFromHash(Types::MOVE_JUMP);
}

// Linux XP2 RVA 0x2d8b090
bool Jump::MakeRequests(const GameCore::PlotCoord& kLocation, Request* request) {
    request->eCommand = Manager::Get().GetHandlerIDFromHash(Types::PRIORITY_TARGET);
    Manager::Get().MakeParameters(request);
    EditParameters(request->pkParameters)->SetAsLocation(kLocation);
    return true;
}

// Linux XP2 RVA 0x2d8b390
Jump::ClassParameters* Jump::EditParameters(SharedParameters::InstanceRef pkParameters) {
    return static_cast<ClassParameters*>(pkParameters.get());
}

// Linux XP2 RVA 0x2d8b380
const Jump::ClassParameters* Jump::GetParameters(const SharedParameters::InstanceRef pkParameters) {
    return static_cast<const ClassParameters*>(pkParameters.get());
}

} // namespace GameCore::Unit::Commands
