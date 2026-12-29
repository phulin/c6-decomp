#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.parts/Allocator.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_DatabaseWriter.parts/DatabaseWriter.inl"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/DatabaseWriter.cpp.h"

namespace GameEffects {

// Linux XP2 RVA 0x23273c0
DatabaseWriter::DatabaseWriter(::Database::IDatabaseConnection1* db) : m_db(db) {
    if (!db) return;
    m_qInsertType.reset(db->Query("INSERT OR IGNORE INTO Types(Type,Kind) VALUES(?,?)", -1));
    m_qInsertTypeInfo.reset(db->Query(
        "INSERT INTO GameEffects(Type, CommonName, Description, Tags, GameCapabilities, ContextInterfaces, SubjectInterfaces, SupportsRemove) VALUES(?,?,?,?,?,?,?,?)",
        -1));
    m_qInsertTypeInfoArgument.reset(db->Query(
        "INSERT INTO GameEffectArguments(Type, Name, CommonName, ArgumentType, DefaultValue, Required, MinValue, MaxValue, DatabaseKind, Description) VALUES(?,?,?,?,?,?,?,?,?,?)",
        -1));
}

// Linux XP2 RVA 0x23274b0
void DatabaseWriter::Write() {
    if (!m_qInsertType || !m_qInsertTypeInfo || !m_qInsertTypeInfoArgument) return;
    WriteCollectionData();
    WriteEffectData();
    WriteRequirementData();
    WriteRequirementSetData();
}

// Linux XP2 RVA 0x23274f0
void DatabaseWriter::WriteCollectionData() {
    for (const auto& factory : Registry<IModifierCollectionFactory>::GetTypes()) {
        const auto* type = factory->GetTypeName();
        WriteType(type, "KIND_COLLECTION");
        TypeInfo info;
        factory->GetTypeInfo(info);
        WriteTypeInfo(type, info, nullptr);
    }
}

// Linux XP2 RVA 0x23275a0
void DatabaseWriter::WriteEffectData() {
    for (const auto& factory : Registry<IModifierEffectFactory>::GetTypes()) {
        const auto* type = factory->GetTypeName();
        WriteType(type, "KIND_EFFECT");
        TypeInfo info;
        factory->GetTypeInfo(info);
        // XP2 records the result in this local but passes a null pointer to
        // WriteTypeInfo at 0x2327607.
        bool supportsRemove = factory->GetSupportsRemove();
        (void)supportsRemove;
        WriteTypeInfo(type, info, nullptr);
    }
}

// Linux XP2 RVA 0x2327650
void DatabaseWriter::WriteRequirementData() {
    for (const auto& factory : Registry<IRequirementFactory>::GetTypes()) {
        const auto* type = factory->GetTypeName();
        WriteType(type, "KIND_REQUIREMENT");
        TypeInfo info;
        factory->GetTypeInfo(info);
        WriteTypeInfo(type, info, nullptr);
    }
}

// Linux XP2 RVA 0x2327700
void DatabaseWriter::WriteRequirementSetData() {
    for (const auto& factory : Registry<IRequirementSetFactory>::GetTypes()) {
        const auto* type = factory->GetTypeName();
        WriteType(type, "KIND_REQUIREMENTSET");
        TypeInfo info;
        factory->GetTypeInfo(info);
        WriteTypeInfo(type, info, nullptr);
    }
}

// Linux XP2 RVA 0x23277b0
void DatabaseWriter::WriteType(const char* type, const char* kind) {
    m_qInsertType->BindText(1, type, -1);
    m_qInsertType->BindText(2, kind, -1);
    m_qInsertType->Execute();
    m_qInsertType->Reset();
}

// Linux XP2 RVA 0x2327810
void DatabaseWriter::WriteTypeInfo(const char* type, const TypeInfo& info, bool* supportsRemove) {
    WriteNullOrString(m_qInsertTypeInfo, 1, type);
    WriteNullOrString(m_qInsertTypeInfo, 2, info.GetCommonName());
    WriteNullOrString(m_qInsertTypeInfo, 3, info.GetDescription());
    WriteNullOrString(m_qInsertTypeInfo, 4, info.GetTags());
    WriteNullOrString(m_qInsertTypeInfo, 5, info.GetGameCapabilities());
    WriteNullOrString(m_qInsertTypeInfo, 6, info.GetContextInterfaces());
    WriteNullOrString(m_qInsertTypeInfo, 7, info.GetSubjectInterfaces());
    if (supportsRemove) m_qInsertTypeInfo->Bind(8, static_cast<int>(*supportsRemove));
    else m_qInsertTypeInfo->BindNULL(8);
    m_qInsertTypeInfo->Execute();
    m_qInsertTypeInfo->Reset();
    for (const auto& argument : info.GetArguments()) WriteTypeInfoArgument(type, argument);
}

// Linux XP2 RVA 0x2327950
void DatabaseWriter::WriteNullOrString(
    std::unique_ptr<::Database::IDatabaseQuery1>& query, unsigned int index, const char* value) {
    if (value && *value) query->BindText(index, value, -1);
    else query->BindNULL(index);
}

// Linux XP2 RVA 0x2327a60
void DatabaseWriter::WriteTypeInfoArgument(const char* type, const TypeInfoArgument& arg) {
    WriteNullOrString(m_qInsertTypeInfoArgument, 1, type);
    WriteNullOrString(m_qInsertTypeInfoArgument, 2, arg.GetName());
    WriteNullOrString(m_qInsertTypeInfoArgument, 3, arg.GetCommonName());
    WriteNullOrString(m_qInsertTypeInfoArgument, 4, arg.GetArgumentType());
    WriteNullOrString(m_qInsertTypeInfoArgument, 5, arg.GetDefaultValue());
    m_qInsertTypeInfoArgument->Bind(6, static_cast<int>(arg.GetIsRequired()));
    WriteNullOrString(m_qInsertTypeInfoArgument, 7, arg.GetMinValue());
    WriteNullOrString(m_qInsertTypeInfoArgument, 8, arg.GetMaxValue());
    WriteNullOrString(m_qInsertTypeInfoArgument, 9, arg.GetDatabaseKind());
    WriteNullOrString(m_qInsertTypeInfoArgument, 10, arg.GetDescription());
    m_qInsertTypeInfoArgument->Execute();
    m_qInsertTypeInfoArgument->Reset();
}

} // namespace GameEffects
