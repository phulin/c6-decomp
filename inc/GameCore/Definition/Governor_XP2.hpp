#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class Governor_XP2 final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_GovernorTypeHash;
    ::String::Basic m_GovernorType;
    bool m_AssignToMajor : 1;
public:
    // XP2 declaration 0x2237640
    Governor_XP2() = default;
    // XP2 declaration 0x227cb30
    // XP2 declaration 0x227cb60
    virtual ~Governor_XP2();
    Governor_XP2(const GameCore::Definition::Governor_XP2 &);
    Governor_XP2(GameCore::Definition::Governor_XP2 &&);
    GameCore::Definition::Governor_XP2 & operator=(const GameCore::Definition::Governor_XP2 &);
    GameCore::Definition::Governor_XP2 & operator=(GameCore::Definition::Governor_XP2 &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2237680
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22d4880
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22d4db0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231c530
    const char * GetTypeName() const;
    // XP2 declaration 0x2b0d840
    bool IsAssignToMajor() const;
    // XP2 declaration 0x2237690
    void SetIsAssignToMajor(bool assignToMajor);
    const char * GetGovernorType() const;
    uint32 GetGovernorTypeHash() const;
    // XP2 declaration 0x21fc100
    void SetGovernorType(const char * governorType);
    // XP2 declaration 0x231c500
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
