#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class NamedLake : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2203990
    void SetName(const char * name);
    // XP2 declaration 0x22039b0
    void SetNamedLakeType(const char * namedLakeType);
    // XP2 declaration 0x223fcf0
    NamedLake();
    // XP2 declaration 0x223fd60
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227e2d0
    // XP2 declaration 0x227e310
    virtual ~NamedLake();
    // XP2 declaration 0x229a030
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x229a050
    void SetLakeCivilizations(GameCore::Definition::CivilizationReferenceCollection && lakeCivilizations);
    // XP2 declaration 0x22e9980
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d140
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231d170
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_NamedLakeTypeHash;  // 0x18
    String::Basic m_Name;  // 0x20
    String::Basic m_NamedLakeType;  // 0x28
    GameCore::Definition::CivilizationReferenceCollection m_LakeCivilizations;  // 0x30
};

} // namespace xp2::GameCore::Definition
