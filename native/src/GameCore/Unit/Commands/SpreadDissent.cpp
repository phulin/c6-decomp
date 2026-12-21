#include "GameCore/Unit/Commands/SpreadDissent.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/SharedParameters/SingleLocation.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d90cb0
void SpreadDissent::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d90d30
SpreadDissent* SpreadDissent::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/UnitCommands/Unit_Commands_SpreadDissent.cpp",
        39, 51, 0) SpreadDissent();
}

// Linux XP2 RVA 0x2d90d90
SpreadDissent::SpreadDissent() {
    m_uiCommandTypeHash = Types::SPREAD_DISSENT;
}

// Linux XP2 RVA 0x2d91300
SharedParameters::InstanceRef SpreadDissent::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/UnitCommands/Unit_Commands_SpreadDissent.cpp",
        203, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2d90d70
GameCore::UnitCommandTypes SpreadDissent::GetCommandType() {
    return Manager::Get().GetHandlerIDFromHash(Types::SPREAD_DISSENT);
}

// Linux XP2 RVA 0x2d91270
bool SpreadDissent::MakeRequests(const GameCore::PlotCoord& kLocation, Request* request) {
    request->eCommand = Manager::Get().GetHandlerIDFromHash(Types::SPREAD_DISSENT);
    Manager::Get().MakeParameters(request);
    EditParameters(request->pkParameters)->SetAsLocation(kLocation);
    return true;
}

// Linux XP2 RVA 0x2d914d0
SpreadDissent::ClassParameters* SpreadDissent::EditParameters(SharedParameters::InstanceRef pkParameters) {
    return static_cast<ClassParameters*>(pkParameters.get());
}

} // namespace GameCore::Unit::Commands
