#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class BoostName : public IProperties {
public:
    std::int32_t m_BoostValue{};

    // Linux XP2 RVA 0x1fccba0
    [[nodiscard]] std::int32_t GetBoostValue() const { return m_BoostValue; }

#if 0 // XP2 scaffold
// GameCore::Definition::BoostName
    // XP2 declaration 0x22245e0
    BoostName();
    // XP2 declaration 0x2278e40
    // XP2 declaration 0x2278e70
    virtual ~BoostName();  // virtual slot 0
    // No separate body
    BoostName(const GameCore::Definition::BoostName &);
    // No separate body
    BoostName(GameCore::Definition::BoostName &&);
    // No separate body
    GameCore::Definition::BoostName & operator=(const GameCore::Definition::BoostName &);
    // No separate body
    GameCore::Definition::BoostName & operator=(GameCore::Definition::BoostName &&);
    // XP2 declaration 0x2284330
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2224620
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b01c0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22b06e0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231af90
    const char * GetTypeName() const;
    // No separate body
    const char * GetBoostType() const;
    // No separate body
    uint32 GetBoostTypeHash() const;
    // XP2 declaration 0x21ec570
    void SetBoostType(const char * boostType);
    // XP2 declaration 0x2224630
    void SetBoostValue(int32 boostValue);
    // XP2 declaration 0x231af60
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_BoostTypeHash;  // offset 0x18
    String::Basic m_BoostType;  // offset 0x20
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::BoostNameCollectionBuilder
namespace GameCore::Definition {
class BoostNameCollectionBuilder {
public:
    // XP2 declaration 0x21ec5b0
    static GameCore::Definition::BoostName * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ec650
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ec660
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
