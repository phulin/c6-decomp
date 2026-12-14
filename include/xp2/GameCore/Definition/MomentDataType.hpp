#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class MomentDataType : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2203030
    void SetMomentDataType(const char * momentDataType);
    // XP2 declaration 0x223f320
    MomentDataType();
    // XP2 declaration 0x223f370
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x223f380
    // DWARF: void SetName(const GameCore::Optional<int> & name);
    void SetName(const xp2::Type<"GameCore::Optional<int>"> & name);
    // XP2 declaration 0x227e030
    // XP2 declaration 0x227e060
    virtual ~MomentDataType();
    // XP2 declaration 0x22e6cc0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x22e71f0
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231cfa0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231cfd0
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_MomentDataTypeHash;  // 0x18
    xp2::Type<"GameCore::Optional<int>"> m_Name;  // 0x1c
    String::Basic m_MomentDataType;  // 0x28
};

} // namespace xp2::GameCore::Definition
