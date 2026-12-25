#include "Data/VariantSerializationOptions.hpp"
#include "Serialization/FieldStreams.inl"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Commands/ExecuteScript.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/FormationAccess.inl"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "Platform/Memory.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Context/ScriptSystem.inl"
#include "GameCore/Interfaces/IScriptSystem1.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "String/BasicT.inl"

namespace GameCore::Unit::Commands {

static const int CurrentVersion = 2;

// Linux XP2 RVA 0x2d80610
void ExecuteScript::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d80690
ExecuteScript* ExecuteScript::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_ExecuteScript.cpp",
        22, 51, 0) ExecuteScript();
}

// Linux XP2 RVA 0x2d80810
ExecuteScript::ExecuteScript() {
    m_uiCommandTypeHash = Types::EXECUTE_SCRIPT;
}

// Linux XP2 RVA 0x2d80830
bool ExecuteScript::CanStart(const GameCore::Unit::Instance* pkUnit, const Command& kRequest, bool bIsExclusionTest, ResultsType* pkResults) {
    if (pkUnit == nullptr || pkUnit->GetFormation() == nullptr) return false;
    return true;
}

// Linux XP2 RVA 0x2d80850
void ExecuteScript::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    if (!pkUnit) return;

    String::BasicU8 functionName(
        static_cast<const ClassParameters*>(kCommand.pkParameters.get())->sFunctionName);
    if (!functionName.IsEmpty()) {
        auto* scriptSystem = GameCore::Context::Globals::GetScriptSystem();
        auto* args = scriptSystem->CreateArgs();
        args->Push(static_cast<int>(pkUnit->GetOwner()));
        args->Push(static_cast<int>(pkUnit->GetID()));
        args->Push(static_cast<const ClassParameters*>(kCommand.pkParameters.get())->kParameters);

        bool result = false;
        if (GameCore::Lua::Utility::CallHook(scriptSystem, functionName.c_str(), args, result)) {
            uint commandSubType = 0;
            const uint keyNameCommandSubType = 0x4e0f1ae7u;
            const auto& parameters = static_cast<const ClassParameters*>(kCommand.pkParameters.get())->kParameters;
            const auto* variant = parameters.FindVariant(keyNameCommandSubType);
            if (variant) {
                commandSubType = GameCore::Utilities::GetNumberOrHash(variant);
            }
            GameCore::Reporting::Event::Send(
                GameCore::Reporting::Event::Type(0xfc7db95eu, GetHash()),
                pkUnit->GetComponentID(), result, commandSubType);
        }
        scriptSystem->DestroyArgs(args);
    }
}

// Linux XP2 RVA 0x2d80a40
SharedParameters::InstanceRef ExecuteScript::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_ExecuteScript.cpp",
        166, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2d80720
bool ExecuteScript::ClassParameters::Read(Serialization::IStream& in) {
    int version;
    in >> version;
    in >> uiModifiers;
    in >> sFunctionName;
    if (version >= 2) kParameters.Unserialize(in, nullptr);
    return true;
}

// Linux XP2 RVA 0x2d80780
bool ExecuteScript::ClassParameters::Read(const Data::TypedVariantMap& kInParameters) {
    sFunctionName.Empty();
    if (const auto* functionName = kInParameters.FindVariant(0xd98081f5u))
        sFunctionName = functionName->GetAs<const char>();
    if (sFunctionName.IsEmpty()) {
        if (const auto* functionName = kInParameters.FindVariant(0x7ab4c6adu))
            sFunctionName = functionName->GetAs<const char>();
    }
    kParameters.Copy(kInParameters, nullptr, false);
    return true;
}

// Linux XP2 RVA 0x2d806d0
bool ExecuteScript::ClassParameters::Write(Serialization::OStream& out) const {
    out << CurrentVersion;
    out << uiModifiers;
    out << sFunctionName;
    kParameters.Serialize(out, Data::VariantSerializationOptions::SaveKeyNames);
    return true;
}

// Linux XP2 RVA 0x2d80a00
bool ExecuteScript::MakeRequests(const GameCore::PlayerTypes playerId, GameCore::IDType unitId, Request * request) {
    request->eCommand = Manager::Get().GetHandlerIDFromHash(Types::EXECUTE_SCRIPT);
    Manager::Get().MakeParameters(request);
    return true;
}

// Linux XP2 RVA 0x2702e90
ExecuteScript::ClassParameters * ExecuteScript::EditParameters(GameCore::SharedParameters::InstanceRef pkParameters) {
    return static_cast<ClassParameters *>(pkParameters.get());
}

} // namespace GameCore::Unit::Commands
