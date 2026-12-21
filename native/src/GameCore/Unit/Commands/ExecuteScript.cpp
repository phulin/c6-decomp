#include "Data/VariantSerializationOptions.hpp"
#include "Serialization/FieldStreams.inl"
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

// Linux XP2 RVA 0x2d80720
bool ExecuteScript::ClassParameters::Read(Serialization::IStream& in) {
    int version;
    in >> version >> uiModifiers >> sFunctionName;
    if (version >= 2) kParameters.Unserialize(in, nullptr);
    return true;
}

// Linux XP2 RVA 0x2d806d0
bool ExecuteScript::ClassParameters::Write(Serialization::OStream& out) const {
    out << 2 << uiModifiers << sFunctionName;
    kParameters.Serialize(out, Data::VariantSerializationOptions::SaveKeyNames);
    return true;
}

} // namespace GameCore::Unit::Commands
