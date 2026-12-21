#include "GameCore/Unit/Commands/Paradrop.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/SharedParameters/SingleLocation.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d8cff0
void Paradrop::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d8d070
Paradrop* Paradrop::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/UnitCommands/Unit_Commands_Paradrop.cpp",
        41, 51, 0) Paradrop();
}

// Linux XP2 RVA 0x2d8d0d0
Paradrop::Paradrop() {
    m_uiCommandTypeHash = Types::PARADROP;
}

// Linux XP2 RVA 0x2d8d9f0
SharedParameters::InstanceRef Paradrop::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/UnitCommands/Unit_Commands_Paradrop.cpp",
        326, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2d8d0b0
GameCore::UnitCommandTypes Paradrop::GetCommandType() {
    return Manager::Get().GetHandlerIDFromHash(Types::PARADROP);
}

// Linux XP2 RVA 0x2d8d960
bool Paradrop::MakeRequests(const GameCore::PlotCoord& kLocation, Request* request) {
    request->eCommand = Manager::Get().GetHandlerIDFromHash(Types::PRIORITY_TARGET);
    Manager::Get().MakeParameters(request);
    EditParameters(request->pkParameters)->SetAsLocation(kLocation);
    return true;
}

// Linux XP2 RVA 0x2d8de60
Paradrop::ClassParameters* Paradrop::EditParameters(SharedParameters::InstanceRef pkParameters) {
    return static_cast<ClassParameters*>(pkParameters.get());
}

// Linux XP2 RVA 0x2d8de30
const Paradrop::ClassParameters* Paradrop::GetParameters(const SharedParameters::InstanceRef pkParameters) {
    return static_cast<const ClassParameters*>(pkParameters.get());
}

} // namespace GameCore::Unit::Commands
