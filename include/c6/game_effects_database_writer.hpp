#pragma once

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
};
} // namespace c6::modifiers

#if 0 // XP2 scaffold
// GameEffects::DatabaseWriter
namespace GameEffects {
class DatabaseWriter {
public:
    // XP2 declaration 0x290d8f0
    ~DatabaseWriter();
    // XP2 declaration 0x23274b0
    void Write();
private:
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
    // XP2 declaration 0x2327a60
    void WriteTypeInfoArgument(const char * szType, const GameEffects::TypeInfoArgument & arg);
    // XP2 declaration 0x2327950
    void WriteNullOrString(std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > & query, unsigned int index, const char * szValue);
    Database::IDatabaseConnection1 * m_db;  // offset 0x0
    std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > m_qInsertType;  // offset 0x8
    std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > m_qInsertTypeInfo;  // offset 0x10
    std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > m_qInsertTypeInfoArgument;  // offset 0x18
};
}
#endif // XP2 scaffold
