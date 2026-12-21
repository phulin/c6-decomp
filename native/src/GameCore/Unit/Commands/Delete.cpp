#include "GameCore/Unit/Commands/Delete.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d7f990
void Delete::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d7fa10
Delete* Delete::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Delete.cpp",
        28, 51, 0) Delete();
}

// Linux XP2 RVA 0x2d7fa70
Delete::Delete() {
    m_uiCommandTypeHash = Types::DELETE;
}

// Linux XP2 RVA 0x2d7fa90
bool Delete::CanStart(const GameCore::Unit::Instance* pkUnit, const Command& kRequest, bool bIsExclusionTest, ResultsType* pkResults) {
    if (pkUnit->GetDefinition() && pkUnit->GetDefinition()->IsFoundReligion()) return false;
    return !pkUnit->IsLevied() && pkUnit->GetDamage() <= 0;
}

// Linux XP2 RVA 0x2d7fa50
GameCore::UnitCommandTypes Delete::GetCommandType() {
    return Manager::Get().GetHandlerIDFromHash(Types::DELETE);
}

// Linux XP2 RVA 0x2d7fc30
Request Delete::MakeRequest() {
    Request request;
    request.eCommand = Manager::Get().GetHandlerIDFromHash(Types::DELETE);
    return request;
}

} // namespace GameCore::Unit::Commands
