#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class GoodyHutSubType_XP2 final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_SubTypeGoodyHutHash;
    ::String::Basic m_SubTypeGoodyHut;
    bool m_CityState : 1;
    bool m_StrategicResources : 1;
public:
    // XP2 declaration 0x2235ba0
    GoodyHutSubType_XP2() = default;
    // XP2 declaration 0x227c410
    // XP2 declaration 0x227c440
    virtual ~GoodyHutSubType_XP2();
    GoodyHutSubType_XP2(const GameCore::Definition::GoodyHutSubType_XP2 &);
    GoodyHutSubType_XP2(GameCore::Definition::GoodyHutSubType_XP2 &&);
    GameCore::Definition::GoodyHutSubType_XP2 & operator=(const GameCore::Definition::GoodyHutSubType_XP2 &);
    GameCore::Definition::GoodyHutSubType_XP2 & operator=(GameCore::Definition::GoodyHutSubType_XP2 &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2235be0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22d0470
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22d09a0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231c290
    const char * GetTypeName() const;
    // XP2 declaration 0x2b07c60
    bool IsCityState() const;
    // XP2 declaration 0x2235bf0
    void SetIsCityState(bool cityState);
    // XP2 declaration 0x2b07c70
    bool IsStrategicResources() const;
    // XP2 declaration 0x2235c00
    void SetIsStrategicResources(bool strategicResources);
    const char * GetSubTypeGoodyHut() const;
    uint32 GetSubTypeGoodyHutHash() const;
    // XP2 declaration 0x21fa560
    void SetSubTypeGoodyHut(const char * subTypeGoodyHut);
    // XP2 declaration 0x231c260
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
