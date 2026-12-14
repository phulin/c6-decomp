#pragma once

#include "xp2/types.hpp"

namespace xp2::GameEffects {

class DatabaseWriter {
public:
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
    // XP2 declaration 0x2327950
    // DWARF: void WriteNullOrString(std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > & query, unsigned int index, const char * szValue);
    void WriteNullOrString(xp2::Type<"std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >"> & query, unsigned int index, const char * szValue);
    // XP2 declaration 0x2327a60
    void WriteTypeInfoArgument(const char * szType, const GameEffects::TypeInfoArgument & arg);
public:
    // XP2 declaration 0x290d8f0
    ~DatabaseWriter();
private:
    Database::IDatabaseConnection1 * m_db;  // 0x0
    xp2::Type<"std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >"> m_qInsertType;  // 0x8
    xp2::Type<"std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >"> m_qInsertTypeInfo;  // 0x10
    xp2::Type<"std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >"> m_qInsertTypeInfoArgument;  // 0x18
};

} // namespace xp2::GameEffects
