#include "GameCore/Unit/Commands/FormCorps.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/SharedParameters/SingleUnit.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d81d90
void FormCorps::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d81e10
FormCorps* FormCorps::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_FormCorps.cpp",
        33, 51, 0) FormCorps();
}

// Linux XP2 RVA 0x2d81e70
FormCorps::FormCorps() {
    m_uiCommandTypeHash = Types::FORM_CORPS;
}

// Linux XP2 RVA 0x2d827e0
SharedParameters::InstanceRef FormCorps::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_FormCorps.cpp",
        231, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2d81e50
GameCore::UnitCommandTypes FormCorps::GetCommandType() {
    return Manager::Get().GetHandlerIDFromHash(Types::FORM_CORPS);
}

// Linux XP2 RVA 0x2d826a0
bool FormCorps::MakeRequests(const GameCore::Player::UnitID& unitId, Request* request) {
    request->eCommand = Manager::Get().GetHandlerIDFromHash(Types::FORM_CORPS);
    Manager::Get().MakeParameters(request);
    EditParameters(request->pkParameters)->SetAsUnitID(unitId);
    return true;
}

// Linux XP2 RVA 0x2d82740
bool FormCorps::MakeRequests(const GameCore::PlayerTypes playerId, GameCore::IDType unitId, Request* request) {
    request->eCommand = Manager::Get().GetHandlerIDFromHash(Types::FORM_CORPS);
    Manager::Get().MakeParameters(request);
    EditParameters(request->pkParameters)->SetAsUnitID(playerId, unitId);
    return true;
}

// Linux XP2 RVA 0x2d82880
FormCorps::ClassParameters* FormCorps::EditParameters(SharedParameters::InstanceRef pkParameters) {
    return static_cast<ClassParameters*>(pkParameters.get());
}

// Linux XP2 RVA 0x2d82870
const FormCorps::ClassParameters* FormCorps::GetParameters(const SharedParameters::InstanceRef pkParameters) {
    return static_cast<const ClassParameters*>(pkParameters.get());
}

} // namespace GameCore::Unit::Commands
