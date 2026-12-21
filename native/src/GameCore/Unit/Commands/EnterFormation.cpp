#include "GameCore/Unit/Commands/EnterFormation.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/SharedParameters/SingleUnit.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d828b0
void EnterFormation::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d82930
EnterFormation* EnterFormation::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Formation.cpp",
        25, 51, 0) EnterFormation();
}

// Linux XP2 RVA 0x2d82990
EnterFormation::EnterFormation() {
    m_uiCommandTypeHash = Types::ENTER_FORMATION;
}

// Linux XP2 RVA 0x2d830d0
SharedParameters::InstanceRef EnterFormation::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Formation.cpp",
        217, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2d82970
GameCore::UnitCommandTypes EnterFormation::GetCommandType() {
    return Manager::Get().GetHandlerIDFromHash(Types::ENTER_FORMATION);
}

// Linux XP2 RVA 0x2d82f90
bool EnterFormation::MakeRequests(const GameCore::Player::UnitID& unitId, Request* request) {
    request->eCommand = Manager::Get().GetHandlerIDFromHash(Types::ENTER_FORMATION);
    Manager::Get().MakeParameters(request);
    EditParameters(request->pkParameters)->SetAsUnitID(unitId);
    return true;
}

// Linux XP2 RVA 0x2d83030
bool EnterFormation::MakeRequests(const GameCore::PlayerTypes playerId, GameCore::IDType unitId, Request* request) {
    request->eCommand = Manager::Get().GetHandlerIDFromHash(Types::ENTER_FORMATION);
    Manager::Get().MakeParameters(request);
    EditParameters(request->pkParameters)->SetAsUnitID(playerId, unitId);
    return true;
}

// Linux XP2 RVA 0x2d833d0
EnterFormation::ClassParameters* EnterFormation::EditParameters(SharedParameters::InstanceRef pkParameters) {
    return static_cast<ClassParameters*>(pkParameters.get());
}

// Linux XP2 RVA 0x2d833c0
const EnterFormation::ClassParameters* EnterFormation::GetParameters(const SharedParameters::InstanceRef pkParameters) {
    return static_cast<const ClassParameters*>(pkParameters.get());
}

} // namespace GameCore::Unit::Commands
