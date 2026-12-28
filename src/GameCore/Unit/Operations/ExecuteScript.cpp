#include "Data/TypedVariantMap.hpp"
#include "Data/VariantSerializationOptions.hpp"
#include "Serialization/FieldStreams.inl"
#include "GameCore/Unit/Operations/ExecuteScript.hpp"
#include "GameCore/Context/ScriptSystem.inl"
#include "GameCore/Interfaces/IScriptSystem1.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/ProcessingData.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameCore/UnitActivityTypes.hpp"
#include "String/BasicU8.hpp"
#include "String/BasicT.inl"
#include "Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/ExecuteScript.cpp.h"

namespace GameCore::Unit::Operations {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x2d9d0c0
void ExecuteScript::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d9d0f0
ExecuteScript * ExecuteScript::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_ExecuteScript.cpp",
        30, 51, 0) ExecuteScript();
}

// Linux XP2 RVA 0x2d9d210
ExecuteScript::ExecuteScript() {
    m_uiOperationTypeHash = GetOperationHash();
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
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_ExecuteScript.cpp",
        156, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2d9d760
ExecuteScript::ClassParameters * ExecuteScript::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2d9d770
const ExecuteScript::ClassParameters * ExecuteScript::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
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

} // namespace GameCore::Unit::Operations
