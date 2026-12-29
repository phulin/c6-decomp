#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseConnection1; }
namespace Database { class IDatabaseQuery1; }
namespace GameEffects { class TypeInfo; }
namespace GameEffects { class TypeInfoArgument; }

namespace GameEffects {

class DatabaseWriter {
    ::Database::IDatabaseConnection1 * m_db;
    std::unique_ptr<::Database::IDatabaseQuery1, std::default_delete<::Database::IDatabaseQuery1> > m_qInsertType;
    std::unique_ptr<::Database::IDatabaseQuery1, std::default_delete<::Database::IDatabaseQuery1> > m_qInsertTypeInfo;
    std::unique_ptr<::Database::IDatabaseQuery1, std::default_delete<::Database::IDatabaseQuery1> > m_qInsertTypeInfoArgument;
public:
    // XP2 declaration 0x23273c0
    DatabaseWriter(::Database::IDatabaseConnection1 * db);
    // XP2 declaration 0x290d8f0
    ~DatabaseWriter() = default;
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
    void WriteNullOrString(std::unique_ptr<::Database::IDatabaseQuery1, std::default_delete<::Database::IDatabaseQuery1> > & query, unsigned int index, const char * szValue);
};

} // namespace GameEffects

#include "CivTech/Libs/Database/include/Database_Interfaces.h"

namespace GameEffects {

} // namespace GameEffects
