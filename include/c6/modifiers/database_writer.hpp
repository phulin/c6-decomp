#pragma once

#include "xp2/types.hpp"

#include <functional>
#include <memory>

namespace c6::modifiers {
struct DatabaseWriter {
    struct Statement { virtual ~Statement() = default; };
    using Query = std::unique_ptr<Statement>;
    using Connection = std::function<Query(const char*, int)>;
    // Linux XP2 RVA 0x23273c0
    explicit DatabaseWriter(Connection* connection) : db(connection) {
        if (!db) return;
        types = (*db)("INSERT OR IGNORE INTO Types(Type,Kind) VALUES(?,?)", -1);
        effects = (*db)("INSERT INTO GameEffects(Type, CommonName, Description, Tags, GameCapabilities, "
                        "ContextInterfaces, SubjectInterfaces, SupportsRemove) VALUES(?,?,?,?,?,?,?,?)", -1);
        arguments = (*db)("INSERT INTO GameEffectArguments(Type, Name, CommonName, ArgumentType, DefaultValue, "
                          "Required, MinValue, MaxValue, DatabaseKind, Description) VALUES(?,?,?,?,?,?,?,?,?,?)", -1);
    }
    Connection* db;
    Query types, effects, arguments;

public:
    // XP2 declaration 0x23274b0
    void Write();
    // XP2 declaration 0x23274f0
    void WriteCollectionData();
    // XP2 declaration 0x23275a0
    void WriteEffectData();
    // XP2 declaration 0x2327650
    void WriteRequirementData();
    // XP2 declaration 0x2327700
    void WriteRequirementSetData();
    // XP2 declaration 0x23277b0
    void WriteType(const char * szType, const char * szKind);
    // XP2 declaration 0x2327810
    void WriteTypeInfo(const char * szType, const GameEffects::TypeInfo & info, bool * pSupportsRemove);
    // XP2 declaration 0x2327950
    // DWARF: void WriteNullOrString(std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > & query, unsigned int index, const char * szValue);
    void WriteNullOrString(::xp2::Type<"std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >"> & query, unsigned int index, const char * szValue);
    // XP2 declaration 0x2327a60
    void WriteTypeInfoArgument(const char * szType, const GameEffects::TypeInfoArgument & arg);
    // XP2 declaration 0x290d8f0
    void Destruct();
};
} // namespace c6::modifiers
