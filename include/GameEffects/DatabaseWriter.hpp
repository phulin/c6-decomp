#pragma once

#include "Database/Interfaces.hpp"
#include "XP2/Types.hpp"

#include <memory>

namespace GameEffects {

struct DatabaseWriter {
    using Query = std::unique_ptr<Database::IDatabaseQuery1>;
    using Connection = Database::IDatabaseConnection1;
    explicit DatabaseWriter(Connection* connection);
    Connection* db;
    Query types, effects, arguments;

public:
    void Write();
    void WriteCollectionData();
    void WriteEffectData();
    void WriteRequirementData();
    void WriteRequirementSetData();
    void WriteType(const char * szType, const char * szKind);
    void WriteTypeInfo(const char * szType, const GameEffects::TypeInfo & info, bool * pSupportsRemove);
    // DWARF: void WriteNullOrString(std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > & query, unsigned int index, const char * szValue);
    void WriteNullOrString(std::unique_ptr<Database::IDatabaseQuery1> & query, unsigned int index, const char * szValue);
    void WriteTypeInfoArgument(const char * szType, const GameEffects::TypeInfoArgument & arg);
    ~DatabaseWriter();
};

} // namespace GameEffects
