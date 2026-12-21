#include "GameCore/Unit/Commands/Airlift.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/SharedParameters/SingleLocation.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d7d290
void Airlift::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d7d310
Airlift* Airlift::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Airlift.cpp",
        38, 51, 0) Airlift();
}

// Linux XP2 RVA 0x2d7d370
Airlift::Airlift() {
    m_uiCommandTypeHash = Types::AIRLIFT;
}

// Linux XP2 RVA 0x2d7dea0
SharedParameters::InstanceRef Airlift::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Airlift.cpp",
        333, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2d7d350
GameCore::UnitCommandTypes Airlift::GetCommandType() {
    return Manager::Get().GetHandlerIDFromHash(Types::AIRLIFT);
}

// Linux XP2 RVA 0x2d7de10
bool Airlift::MakeRequests(const GameCore::PlotCoord& kLocation, Request* request) {
    request->eCommand = Manager::Get().GetHandlerIDFromHash(Types::AIRLIFT);
    Manager::Get().MakeParameters(request);
    EditParameters(request->pkParameters)->SetAsLocation(kLocation);
    return true;
}

// Linux XP2 RVA 0x2d7e570
Airlift::ClassParameters* Airlift::EditParameters(SharedParameters::InstanceRef pkParameters) {
    return static_cast<ClassParameters*>(pkParameters.get());
}

// Linux XP2 RVA 0x2d7e4c0
const Airlift::ClassParameters* Airlift::GetParameters(const SharedParameters::InstanceRef pkParameters) {
    return static_cast<const ClassParameters*>(pkParameters.get());
}

} // namespace GameCore::Unit::Commands
