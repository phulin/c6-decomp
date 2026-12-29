#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantSerializationOptions.hpp"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_ExecuteScript.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/src/GameCore/Interfaces/IScriptSystem1.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "Reconstruction/src/Platform/Memory.hpp"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

namespace GameCore::Unit::Operations {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x2d9d0c0
void ExecuteScript::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d9d240
bool ExecuteScript::CanStart(const Unit::Instance * pkUnit, const Operation &, const Map::Plot::Instance *, bool, ResultsType *) const {
    if (!pkUnit || !pkUnit->GetFormation()) {
        return false;
    }
    if (pkUnit->IsHuman() && pkUnit->GetActivityType() != UnitActivityTypes::ACTIVITY_AWAKE) {
        return false;
    }
    return pkUnit->CanMove();
}

// Linux XP2 RVA 0x2d9d280
void ExecuteScript::Start(Unit::Instance * pkUnit, const Node & kNode, StartData & kCallerData) {
    m_iTurnDuration = m_iTurnsActive = -1;
    Data::TypedVariantMap parameters(GetParameters(kNode.pkParameters.get())->kParameters);
    const auto key = parameters.GetManager()->CreateKey("TurnDuration");
    const auto * variant = parameters.FindVariant(key);
    if (variant) {
        m_iTurnDuration = variant->GetValue();
        m_iTurnsActive = 0;
    }
    TryScriptCallback(pkUnit, kNode, "OnStart");
    BaseHandler::Start(pkUnit, kNode, kCallerData);
}

// Linux XP2 RVA 0x2d9d360
bool ExecuteScript::TryScriptCallback(Unit::Instance * pkUnit, const Node & kNode, const char * sCallbackFunctionName) {
    const auto * parameters = GetParameters(kNode.pkParameters.get());
    const auto & variants = static_cast<const Data::TypedVariantKeyedContainer &>(parameters->kParameters);
    const auto key = variants.GetManager()->CreateKey(sCallbackFunctionName);
    const auto * variant = variants.FindVariant(key);
    if (!variant) {
        return false;
    }

    String::BasicU8 callbackName(variant->GetValue());
    if (callbackName.IsEmpty()) {
        return false;
    }

    auto * arguments = Context::Globals::GetScriptSystem()->CreateArgs();
    arguments->Push(static_cast<int>(pkUnit->GetOwner()));
    arguments->Push(static_cast<int>(pkUnit->GetID()));
    arguments->Push(variants);
    bool result = false;
    if (Context::Globals::GetScriptSystem()->CallHook(callbackName.c_str(), arguments, result) &&
        Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
        Reporting::Event::Send(0xb6b48d9c, pkUnit->GetX(), pkUnit->GetY());
    }
    Context::Globals::GetScriptSystem()->DestroyArgs(arguments);
    return result;
}

// Linux XP2 RVA 0x2d9d4f0
bool ExecuteScript::Update(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    TryScriptCallback(pkUnit, kNode, "OnUpdate");
    return BaseHandler::Update(pkUnit, kNode, kCallerData);
}

// Linux XP2 RVA 0x2d9d530
bool ExecuteScript::CheckComplete(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    if (m_iTurnDuration <= 0 || m_iTurnsActive < m_iTurnDuration) {
        kCallerData.bDone = false;
        kCallerData.bSegmentDone = true;
    } else {
        kCallerData.bDone = true;
        TryScriptCallback(pkUnit, kNode, "OnTurnsComplete");
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);
    }
    return false;
}

// Linux XP2 RVA 0x2d9d580
bool ExecuteScript::TurnStartCheck(Unit::Instance *) {
    if (m_iTurnDuration > 0) {
        ++m_iTurnsActive;
    }
    return false;
}

// Linux XP2 RVA 0x2d9d590
SharedParameters::InstanceRef ExecuteScript::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_OPERATIONS("Unit_Operations_ExecuteScript.cpp"),
        156, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2d9d1b0
bool ExecuteScript::ClassParameters::Read(Serialization::IStream& in) {
    int version;
    in >> version;
    in >> uiModifiers;
    kParameters.Unserialize(in, nullptr);
    return true;
}

// Linux XP2 RVA 0x2d9d1f0
bool ExecuteScript::ClassParameters::Read(const Data::TypedVariantMap& input) {
    kParameters.Copy(input, nullptr, false);
    return true;
}

// Linux XP2 RVA 0x2d9d160
bool ExecuteScript::ClassParameters::Write(Serialization::OStream& out) const {
    out << CurrentVersion;
    out << uiModifiers;
    kParameters.Serialize(out, Data::VariantSerializationOptions::SaveKeyNames);
    return true;
}

// Linux XP2 RVA 0x2d9d0f0
ExecuteScript * ExecuteScript::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_OPERATIONS("Unit_Operations_ExecuteScript.cpp"),
        30, 51, 0) ExecuteScript();
}

// Linux XP2 RVA 0x2d9d210
ExecuteScript::ExecuteScript() {
    m_uiOperationTypeHash = GetOperationHash();
}

} // namespace GameCore::Unit::Operations
