#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class CoastalLowland : public IProperties {
public:
    std::string m_Name{};

    // Linux XP2 RVA 0x295e9f0
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_CoastalLowlandTypeHash{};
    std::uint32_t m_FloodedEventHash{};
    std::uint32_t m_SubmergedEventHash{};

    // Linux XP2 RVA 0x295e880
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2974470
    [[nodiscard]] std::uint32_t GetFloodedEventHash() const { return m_FloodedEventHash; }
    // Linux XP2 RVA 0x2974480
    [[nodiscard]] std::uint32_t GetSubmergedEventHash() const { return m_SubmergedEventHash; }
    // Linux XP2 RVA 0x22b9370
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_CoastalLowlandTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::CoastalLowland
    // XP2 declaration 0x222a860
    CoastalLowland();
    // XP2 declaration 0x227a140
    // XP2 declaration 0x227a190
    virtual ~CoastalLowland();  // virtual slot 0
    // No separate body
    CoastalLowland(const GameCore::Definition::CoastalLowland &);
    // No separate body
    CoastalLowland(GameCore::Definition::CoastalLowland &&);
    // No separate body
    GameCore::Definition::CoastalLowland & operator=(const GameCore::Definition::CoastalLowland &);
    // No separate body
    GameCore::Definition::CoastalLowland & operator=(GameCore::Definition::CoastalLowland &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x222a910
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22b8e40
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231b490
    const char * GetTypeName() const;
    // No separate body
    const char * GetCoastalLowlandType() const;
    // No separate body
    uint32 GetCoastalLowlandTypeHash() const;
    // XP2 declaration 0x21f0270
    void SetCoastalLowlandType(const char * coastalLowlandType);
    // No separate body
    const char * GetDescription() const;
    // XP2 declaration 0x21f02b0
    void SetDescription(const char * description);
    // No separate body
    const char * GetFloodedEvent() const;
    // XP2 declaration 0x21f02d0
    void SetFloodedEvent(const char * floodedEvent);
    // XP2 declaration 0x21f0310
    void SetName(const char * name);
    // No separate body
    const char * GetSubmergedEvent() const;
    // XP2 declaration 0x21f0330
    void SetSubmergedEvent(const char * submergedEvent);
    // XP2 declaration 0x231b460
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    String::Basic m_CoastalLowlandType;  // offset 0x28
    String::Basic m_Description;  // offset 0x30
    String::Basic m_FloodedEvent;  // offset 0x38
    String::Basic m_SubmergedEvent;  // offset 0x48
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::CoastalLowlandCollectionBuilder
namespace GameCore::Definition {
class CoastalLowlandCollectionBuilder {
public:
    // XP2 declaration 0x21f0370
    static GameCore::Definition::CoastalLowland * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f0470
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f0480
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
