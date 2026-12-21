#include "GameCore/Unit/Commands/FormArmy.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/SharedParameters/SingleUnit.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d80ca0
void FormArmy::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d80d20
FormArmy* FormArmy::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_FormArmy.cpp",
        33, 51, 0) FormArmy();
}

// Linux XP2 RVA 0x2d80d80
FormArmy::FormArmy() {
    m_uiCommandTypeHash = Types::FORM_ARMY;
}

// Linux XP2 RVA 0x2d81780
SharedParameters::InstanceRef FormArmy::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_FormArmy.cpp",
        246, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2d80d60
GameCore::UnitCommandTypes FormArmy::GetCommandType() {
    return Manager::Get().GetHandlerIDFromHash(Types::FORM_ARMY);
}

// Linux XP2 RVA 0x2d81640
bool FormArmy::MakeRequests(const GameCore::Player::UnitID& unitId, Request* request) {
    request->eCommand = Manager::Get().GetHandlerIDFromHash(Types::FORM_ARMY);
    Manager::Get().MakeParameters(request);
    EditParameters(request->pkParameters)->SetAsUnitID(unitId);
    return true;
}

// Linux XP2 RVA 0x2d816e0
bool FormArmy::MakeRequests(const GameCore::PlayerTypes playerId, GameCore::IDType unitId, Request* request) {
    request->eCommand = Manager::Get().GetHandlerIDFromHash(Types::FORM_ARMY);
    Manager::Get().MakeParameters(request);
    EditParameters(request->pkParameters)->SetAsUnitID(playerId, unitId);
    return true;
}

// Linux XP2 RVA 0x2d81990
FormArmy::ClassParameters* FormArmy::EditParameters(SharedParameters::InstanceRef pkParameters) {
    return static_cast<ClassParameters*>(pkParameters.get());
}

// Linux XP2 RVA 0x2d81810
const FormArmy::ClassParameters* FormArmy::GetParameters(const SharedParameters::InstanceRef pkParameters) {
    return static_cast<const ClassParameters*>(pkParameters.get());
}

} // namespace GameCore::Unit::Commands
