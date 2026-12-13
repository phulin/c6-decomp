#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class StartEra_XP2 : public IProperties {
public:
    std::uint32_t m_EraTypeHash{};
    std::int32_t m_DiploVP{};

    // Linux XP2 RVA 0x2b2c3b0
    [[nodiscard]] std::int32_t GetDiploVP() const { return m_DiploVP; }
    // Linux XP2 RVA 0x2307350
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_EraTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::StartEra_XP2
    // XP2 declaration 0x226f080
    StartEra_XP2();
    // XP2 declaration 0x22805e0
    // XP2 declaration 0x2280610
    virtual ~StartEra_XP2();  // virtual slot 0
    // No separate body
    StartEra_XP2(const GameCore::Definition::StartEra_XP2 &);
    // No separate body
    StartEra_XP2(GameCore::Definition::StartEra_XP2 &&);
    // No separate body
    GameCore::Definition::StartEra_XP2 & operator=(const GameCore::Definition::StartEra_XP2 &);
    // No separate body
    GameCore::Definition::StartEra_XP2 & operator=(GameCore::Definition::StartEra_XP2 &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x226f0c0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2306e20
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231e5d0
    const char * GetTypeName() const;
    // XP2 declaration 0x226f0d0
    void SetDiploVP(int32 diploVP);
    // No separate body
    const char * GetEraType() const;
    // No separate body
    uint32 GetEraTypeHash() const;
    // XP2 declaration 0x22183e0
    void SetEraType(const char * eraType);
    // XP2 declaration 0x231e5a0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_EraType;  // offset 0x20
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::StartEra_XP2CollectionBuilder
namespace GameCore::Definition {
class StartEra_XP2CollectionBuilder {
public:
    // XP2 declaration 0x2218460
    static GameCore::Definition::StartEra_XP2 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2218520
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2218530
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
