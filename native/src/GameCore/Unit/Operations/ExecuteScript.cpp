#include "GameCore/Unit/Operations/ExecuteScript.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9d0c0
void ExecuteScript::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d9d0f0
ExecuteScript * ExecuteScript::Create() {
    return new ExecuteScript();
}

// Linux XP2 RVA 0x2d9d210
ExecuteScript::ExecuteScript() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2d9d590
SharedParameters::InstanceRef ExecuteScript::MakeParameters() const {
    return SharedParameters::InstanceRef(new ClassParameters());
}

// Linux XP2 RVA 0x2d9d630
Types::TypeHash ExecuteScript::GetOperationHash() {
    return Types::TypeHash::EXECUTE_SCRIPT;
}

// Linux XP2 RVA 0x2d9d760
ExecuteScript::ClassParameters * ExecuteScript::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2d9d770
const ExecuteScript::ClassParameters * ExecuteScript::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}

} // namespace GameCore::Unit::Operations
