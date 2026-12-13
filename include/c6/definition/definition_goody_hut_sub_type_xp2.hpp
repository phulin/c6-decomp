#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class GoodyHutSubType_XP2 : public IProperties {
public:
    bool m_CityState{};
    bool m_StrategicResources{};

    // Linux XP2 RVA 0x2b07c60
    [[nodiscard]] bool IsCityState() const { return m_CityState; }
    // Linux XP2 RVA 0x2b07c70
    [[nodiscard]] bool IsStrategicResources() const { return m_StrategicResources; }

    std::uint32_t m_SubTypeGoodyHutHash{};

    // Linux XP2 RVA 0x22d09a0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_SubTypeGoodyHutHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::GoodyHutSubType_XP2
    // XP2 declaration 0x2235ba0
    GoodyHutSubType_XP2();
    // XP2 declaration 0x227c410
    // XP2 declaration 0x227c440
    virtual ~GoodyHutSubType_XP2();  // virtual slot 0
    // No separate body
    GoodyHutSubType_XP2(const GameCore::Definition::GoodyHutSubType_XP2 &);
    // No separate body
    GoodyHutSubType_XP2(GameCore::Definition::GoodyHutSubType_XP2 &&);
    // No separate body
    GameCore::Definition::GoodyHutSubType_XP2 & operator=(const GameCore::Definition::GoodyHutSubType_XP2 &);
    // No separate body
    GameCore::Definition::GoodyHutSubType_XP2 & operator=(GameCore::Definition::GoodyHutSubType_XP2 &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2235be0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22d0470
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231c290
    const char * GetTypeName() const;
    // XP2 declaration 0x2235bf0
    void SetIsCityState(bool cityState);
    // XP2 declaration 0x2235c00
    void SetIsStrategicResources(bool strategicResources);
    // No separate body
    const char * GetSubTypeGoodyHut() const;
    // No separate body
    uint32 GetSubTypeGoodyHutHash() const;
    // XP2 declaration 0x21fa560
    void SetSubTypeGoodyHut(const char * subTypeGoodyHut);
    // XP2 declaration 0x231c260
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_SubTypeGoodyHut;  // offset 0x20
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::GoodyHutSubType_XP2CollectionBuilder
namespace GameCore::Definition {
class GoodyHutSubType_XP2CollectionBuilder {
public:
    // XP2 declaration 0x21fa5a0
    static GameCore::Definition::GoodyHutSubType_XP2 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fa660
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fa670
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
