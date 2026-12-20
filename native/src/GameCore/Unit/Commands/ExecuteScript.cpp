#include "GameCore/Unit/Commands/ExecuteScript.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d80610
void ExecuteScript::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d80690
ExecuteScript* ExecuteScript::Create() {
    return new ExecuteScript();
}

// Linux XP2 RVA 0x2d80810
ExecuteScript::ExecuteScript() {
    m_uiCommandTypeHash = Types::EXECUTE_SCRIPT;
}

// Linux XP2 RVA 0x2d80830
bool ExecuteScript::CanStart(const GameCore::Unit::Instance* pkUnit, const Command& kRequest, bool bIsExclusionTest, ResultsType* pkResults) {
    return pkUnit && pkUnit->GetFormation();
}

// Linux XP2 RVA 0x2d80a40
SharedParameters::InstanceRef ExecuteScript::MakeParameters() const {
    return SharedParameters::InstanceRef(new ClassParameters());
}

} // namespace GameCore::Unit::Commands
