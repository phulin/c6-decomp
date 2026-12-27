#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class GovernmentBonusName final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_GovernmentBonusTypeHash;
    ::String::Basic m_GovernmentBonusType;
public:
    // XP2 declaration 0x2236300
    GovernmentBonusName() = default;
    // XP2 declaration 0x227c5b0
    // XP2 declaration 0x227c5e0
    virtual ~GovernmentBonusName();
    GovernmentBonusName(const GameCore::Definition::GovernmentBonusName &);
    GovernmentBonusName(GameCore::Definition::GovernmentBonusName &&);
    GameCore::Definition::GovernmentBonusName & operator=(const GameCore::Definition::GovernmentBonusName &);
    GameCore::Definition::GovernmentBonusName & operator=(GameCore::Definition::GovernmentBonusName &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2236340
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x295c9c0
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22d2800
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22d2d30
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231c400
    const char * GetTypeName() const;
    const char * GetGovernmentBonusType() const;
    uint32 GetGovernmentBonusTypeHash() const;
    // XP2 declaration 0x21fae50
    void SetGovernmentBonusType(const char * governmentBonusType);
    // XP2 declaration 0x231c3d0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
