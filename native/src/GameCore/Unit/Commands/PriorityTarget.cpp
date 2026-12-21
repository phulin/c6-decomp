#include "GameCore/Unit/Commands/PriorityTarget.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/SharedParameters/SingleLocation.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d8ea10
void PriorityTarget::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d8ea90
PriorityTarget* PriorityTarget::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/UnitCommands/Unit_Commands_PriorityTarget.cpp",
        31, 51, 0) PriorityTarget();
}

// Linux XP2 RVA 0x2d8ead0
PriorityTarget::PriorityTarget() {
    m_uiCommandTypeHash = Types::PRIORITY_TARGET;
}

// Linux XP2 RVA 0x2d8f120
SharedParameters::InstanceRef PriorityTarget::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/UnitCommands/Unit_Commands_PriorityTarget.cpp",
        185, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2d8f0d0
Request PriorityTarget::MakeRequest() {
    Request request;
    request.eCommand = Manager::Get().GetHandlerIDFromHash(Types::PRIORITY_TARGET);
    return request;
}

// Linux XP2 RVA 0x2d8f3d0
const PriorityTarget::ClassParameters* PriorityTarget::GetParameters(const SharedParameters::InstanceRef pkParameters) {
    return static_cast<const ClassParameters*>(pkParameters.get());
}

} // namespace GameCore::Unit::Commands
