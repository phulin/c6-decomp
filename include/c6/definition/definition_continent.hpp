#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Continent : public IProperties {
public:
    std::string m_ContinentType{};
    std::optional<std::string> m_Description{};

    // Linux XP2 RVA 0x2907580
    [[nodiscard]] const char* GetContinentType() const { return m_ContinentType.c_str(); }
    // Linux XP2 RVA 0x295bd20
    [[nodiscard]] const char* GetDescription() const { return m_Description ? m_Description->c_str() : nullptr; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_ContinentTypeHash{};

    // Linux XP2 RVA 0x295bd10
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22bacc0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_ContinentTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::Continent
    // XP2 declaration 0x222b430
    Continent();
    // XP2 declaration 0x227a3d0
    // XP2 declaration 0x227a400
    virtual ~Continent();  // virtual slot 0
    // No separate body
    Continent(const GameCore::Definition::Continent &);
    // No separate body
    Continent(GameCore::Definition::Continent &&);
    // No separate body
    GameCore::Definition::Continent & operator=(const GameCore::Definition::Continent &);
    // No separate body
    GameCore::Definition::Continent & operator=(GameCore::Definition::Continent &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x222b490
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22ba790
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231b5a0
    const char * GetTypeName() const;
    // No separate body
    uint32 GetContinentTypeHash() const;
    // XP2 declaration 0x21f0ef0
    void SetContinentType(const char * continentType);
    // XP2 declaration 0x21f0f30
    void SetDescription(const char * description);
    // XP2 declaration 0x231b570
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::ContinentCollectionBuilder
namespace GameCore::Definition {
class ContinentCollectionBuilder {
public:
    // XP2 declaration 0x21f0f90
    static GameCore::Definition::Continent * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f1050
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f1060
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
