#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_ExecuteScript.parts/ExecuteScript.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantSerializationOptions.hpp"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_ExecuteScript.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/FormationAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Reconstruction/src/GameCore/Interfaces/IScriptSystem1.hpp"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "au/GameCore/Unit/Commands/ExecuteScript.cpp.h"

namespace GameCore::Unit::Commands {

static const int CurrentVersion_GameCore_Unit_Commands_ExecuteScript = 2;

// Linux XP2 RVA 0x2d80610
void ExecuteScript::Register() {
    Manager{}.Edit().Register(Create());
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
            if (parameters.FindVariant(keyNameCommandSubType)) {
                commandSubType = GameCore::Utilities::GetNumberOrHash(parameters.FindVariant(keyNameCommandSubType));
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
        C6_SRC_SHARED_BASE_UNIT_COMMANDS("Unit_Commands_ExecuteScript.cpp"),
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
    out << CurrentVersion_GameCore_Unit_Commands_ExecuteScript;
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

} // namespace GameCore::Unit::Commands
