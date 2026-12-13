#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Visibility : public IProperties {
public:
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x29fba50
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }

#if 0 // XP2 scaffold
// GameCore::Definition::Visibility
    // XP2 declaration 0x2277750
    Visibility();
    // XP2 declaration 0x2281cb0
    // XP2 declaration 0x2281ce0
    virtual ~Visibility();  // virtual slot 0
    // No separate body
    Visibility(const GameCore::Definition::Visibility &);
    // No separate body
    Visibility(GameCore::Definition::Visibility &&);
    // No separate body
    GameCore::Definition::Visibility & operator=(const GameCore::Definition::Visibility &);
    // No separate body
    GameCore::Definition::Visibility & operator=(GameCore::Definition::Visibility &&);
    // XP2 declaration 0x229c650
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22777b0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x23178b0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2317de0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231f2f0
    const char * GetTypeName() const;
    // No separate body
    const char * GetName() const;
    // XP2 declaration 0x221efb0
    void SetName(const char * name);
    // No separate body
    bool IsRevealAgendas() const;
    // XP2 declaration 0x22777c0
    void SetIsRevealAgendas(bool revealAgendas);
    // No separate body
    const char * GetVisibilityType() const;
    // No separate body
    uint32 GetVisibilityTypeHash() const;
    // XP2 declaration 0x221efd0
    void SetVisibilityType(const char * visibilityType);
    // XP2 declaration 0x231f2c0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_VisibilityTypeHash;  // offset 0x18
    String::Basic m_Name;  // offset 0x20
    String::Basic m_VisibilityType;  // offset 0x28
    bool m_RevealAgendas : 1;  // offset 0x30
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::VisibilityCollectionBuilder
namespace GameCore::Definition {
class VisibilityCollectionBuilder {
public:
    // XP2 declaration 0x221f010
    static GameCore::Definition::Visibility * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221f0d0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221f0e0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
