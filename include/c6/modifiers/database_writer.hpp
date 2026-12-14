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
