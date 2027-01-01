#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_ExecuteScript.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"

#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"

#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

static constexpr const char* kSourceFile = C6_GAME_FILE(R"(Shared\Base\UnitCommands\Unit_Commands_ExecuteScript.cpp)", "Shared/Base/UnitCommands/Unit_Commands_ExecuteScript.cpp");

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_IScriptSystem.h"

#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"

#include "Civ6/Src/GameCore/Core/Lua/Lua_DynamicPropertiesHelpers.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"

#include "Civ6/Src/GameCore/Shared/Utilities.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"

#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"

#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "CivTech/Libs/String/Common/String_Buffer.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/Types/Types_HashTable.h"

#include "CivTech/Libs/Types/Types_Array.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"

#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

namespace GameCore::Unit::Commands {

static const int CurrentVersion = 2;

// Linux XP2 RVA 0x2d80610
void ExecuteScript::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d80690
ExecuteScript* ExecuteScript::Create() {
    return new (Platform::GetMemBlockType(),
        kSourceFile,
        22, 51, 0) ExecuteScript();
}

// Linux XP2 RVA 0x2d806d0
bool ExecuteScript::ClassParameters::Write(Serialization::OStream& out) const {
    out << CurrentVersion;
    out << uiModifiers;
    out << sFunctionName;
    kParameters.Serialize(out, Data::VariantSerializationOptions::SaveKeyNames);
    return true;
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

    String::BasicU8 sFunctionName(static_cast<const ClassParameters*>(kCommand.pkParameters.get())->sFunctionName);
    if (!sFunctionName.IsEmpty()) {
        auto* pScriptSystem = GameCore::Context::Globals::GetScriptSystem();
        auto* pArgs = pScriptSystem->CreateArgs();
        pArgs->Push(static_cast<int>(pkUnit->GetOwner()));
        pArgs->Push(static_cast<int>(pkUnit->GetID()));
        pArgs->Push(static_cast<const ClassParameters*>(kCommand.pkParameters.get())->kParameters);

        bool bResult = false;
        if (GameCore::Lua::Utility::CallHook(pScriptSystem, sFunctionName.c_str(), pArgs, bResult)) {
            uint hCommandSubType = 0;
            const uint KeyName_CommandSubType = 0x4e0f1ae7u;
            const auto& kParameters = static_cast<const ClassParameters*>(kCommand.pkParameters.get())->kParameters;
            const auto* pkVariant = kParameters.FindVariant(KeyName_CommandSubType);
            if (pkVariant) {
                hCommandSubType = GameCore::Utilities::GetNumberOrHash(pkVariant);
            }
            GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0xfc7db95eu, GetHash()),
                pkUnit->GetComponentID(), bResult ? 1 : 0, hCommandSubType);
        }
        pScriptSystem->DestroyArgs(pArgs);
    }
}

// Linux XP2 RVA 0x2d80a00
bool ExecuteScript::MakeRequests(const GameCore::PlayerTypes playerId, GameCore::IDType unitId, Request * request) {
    request->eCommand = Manager::Get().GetHandlerIDFromHash(Types::EXECUTE_SCRIPT);
    Manager::Get().MakeParameters(request);
    return true;
}

// Linux XP2 RVA 0x2d80a40
SharedParameters::InstanceRef ExecuteScript::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        kSourceFile,
        166, 51, 0) ClassParameters());
}

} // namespace GameCore::Unit::Commands
