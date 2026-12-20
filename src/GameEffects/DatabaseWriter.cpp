#include "GameEffects/DatabaseWriter.hpp"

#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/IRequirementSetFactory.hpp"
#include "GameEffects/Registry.hpp"
#include "GameEffects/TypeInfo.hpp"

namespace GameEffects {

// Linux XP2 RVA 0x23273c0
DatabaseWriter::DatabaseWriter(Connection* connection) : db(connection) {
    if (!db) return;
    types = Query(db->Query("INSERT OR IGNORE INTO Types(Type,Kind) VALUES(?,?)", -1));
    effects = Query(db->Query("INSERT INTO GameEffects(Type, CommonName, Description, Tags, GameCapabilities, "
                    "ContextInterfaces, SubjectInterfaces, SupportsRemove) VALUES(?,?,?,?,?,?,?,?)", -1));
    arguments = Query(db->Query("INSERT INTO GameEffectArguments(Type, Name, CommonName, ArgumentType, DefaultValue, "
                      "Required, MinValue, MaxValue, DatabaseKind, Description) VALUES(?,?,?,?,?,?,?,?,?,?)", -1));
}

// Linux XP2 RVA 0x23274b0
void DatabaseWriter::Write() {
    if (!types || !effects || !arguments) return;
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
        // XP2 calls the getter but still passes a null pointer at 0x2327607.
        (void)factory->GetSupportsRemove();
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
    types->Bind(1, type, true);
    types->Bind(2, kind, true);
    types->Step();
    types->Reset();
}

// Linux XP2 RVA 0x2327810
void DatabaseWriter::WriteTypeInfo(const char* type, const TypeInfo& info, bool* supportsRemove) {
    WriteNullOrString(effects, 1, type);
    WriteNullOrString(effects, 2, info.GetCommonName());
    WriteNullOrString(effects, 3, info.GetDescription());
    WriteNullOrString(effects, 4, info.GetTags());
    WriteNullOrString(effects, 5, info.GetGameCapabilities());
    WriteNullOrString(effects, 6, info.GetContextInterfaces());
    WriteNullOrString(effects, 7, info.GetSubjectInterfaces());
    if (supportsRemove) effects->Bind(8, static_cast<int>(*supportsRemove));
    else effects->Bind(8, nullptr, true);
    effects->Step();
    effects->Reset();
    for (const auto& argument : info.GetArguments()) WriteTypeInfoArgument(type, argument);
}

// Linux XP2 RVA 0x2327950
void DatabaseWriter::WriteNullOrString(Query& query, unsigned index, const char* value) {
    query->Bind(index, value && *value ? value : nullptr, true);
}

// Linux XP2 RVA 0x2327a60
void DatabaseWriter::WriteTypeInfoArgument(const char* type, const TypeInfoArgument& arg) {
    WriteNullOrString(arguments, 1, type);
    WriteNullOrString(arguments, 2, arg.GetName());
    WriteNullOrString(arguments, 3, arg.GetCommonName());
    WriteNullOrString(arguments, 4, arg.GetArgumentType());
    WriteNullOrString(arguments, 5, arg.GetDefaultValue());
    arguments->Bind(6, static_cast<int>(arg.GetIsRequired()));
    WriteNullOrString(arguments, 7, arg.GetMinValue());
    WriteNullOrString(arguments, 8, arg.GetMaxValue());
    WriteNullOrString(arguments, 9, arg.GetDatabaseKind());
    WriteNullOrString(arguments, 10, arg.GetDescription());
    arguments->Step();
    arguments->Reset();
}

// Linux XP2 RVA 0x290d8f0
DatabaseWriter::~DatabaseWriter() = default;

} // namespace GameEffects
