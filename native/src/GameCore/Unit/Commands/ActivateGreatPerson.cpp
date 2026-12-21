#include "GameCore/Unit/Commands/ActivateGreatPerson.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d7c160
void ActivateGreatPerson::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d7c1e0
ActivateGreatPerson* ActivateGreatPerson::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_ActivateGreatPerson.cpp",
        38, 51, 0) ActivateGreatPerson();
}

// Linux XP2 RVA 0x2d7c220
ActivateGreatPerson::ActivateGreatPerson() {
    m_uiCommandTypeHash = Types::ACTIVATE_GREAT_PERSON;
}

// Linux XP2 RVA 0x2d7d070
Request ActivateGreatPerson::MakeRequest() {
    Request request;
    request.eCommand = Manager::Get().GetHandlerIDFromHash(Types::ACTIVATE_GREAT_PERSON);
    return request;
}

} // namespace GameCore::Unit::Commands
