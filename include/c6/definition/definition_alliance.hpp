#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Alliance : public IProperties {
public:
    // Linux XP2 RVA 0x231abc0
    [[nodiscard]] const char* GetTypeName() const { return m_AllianceType ? m_AllianceType->c_str() : nullptr; }

    std::optional<std::string> m_AllianceType{};
    DefinitionReferenceCollection<DiplomaticAction> m_ActionCollection{};

    // Linux XP2 RVA 0x206de60
    [[nodiscard]] const DefinitionReferenceCollection<DiplomaticAction>& GetActionCollection() const { return m_ActionCollection; }
    // Linux XP2 RVA 0x2104270
    [[nodiscard]] const char* GetAllianceType() const { return m_AllianceType ? m_AllianceType->c_str() : nullptr; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_AllianceTypeHash{};

    // Linux XP2 RVA 0x208ed30
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2082e90
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_AllianceTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::Alliance
    // XP2 declaration 0x2221860
    Alliance();
    // XP2 declaration 0x2278570
    // XP2 declaration 0x22785b0
    virtual ~Alliance();  // virtual slot 0
    // No separate body
    Alliance(const GameCore::Definition::Alliance &);
    // No separate body
    Alliance(GameCore::Definition::Alliance &&);
    // No separate body
    GameCore::Definition::Alliance & operator=(const GameCore::Definition::Alliance &);
    // No separate body
    GameCore::Definition::Alliance & operator=(GameCore::Definition::Alliance &&);
    // XP2 declaration 0x2112910
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22218f0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22aa2a0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x208ebd0
    uint32 GetAllianceTypeHash() const;
    // XP2 declaration 0x21e8dd0
    void SetAllianceType(const char * allianceType);
    // No separate body
    const char * GetDescription() const;
    // XP2 declaration 0x21e8e50
    void SetDescription(const char * description);
    // XP2 declaration 0x295c0b0
    const char * GetName() const;
    // XP2 declaration 0x21e8e70
    void SetName(const char * name);
    // XP2 declaration 0x2283240
    void SetActionCollection(GameCore::Definition::DiplomaticActionReferenceCollection && actionCollection);
    // XP2 declaration 0x231ab90
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    String::Basic m_Description;  // offset 0x20
    String::Basic m_Name;  // offset 0x28
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::AllianceActionCollectionPropertyBuilder
namespace GameCore::Definition {
class AllianceActionCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::AllianceActionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticAction> > {
public:
    // XP2 declaration 0x2282fa0
    static const char * GetPropertySql();
    // XP2 declaration 0x2283000
    static void AssignProperty(GameCore::Definition::Alliance * alliance, GameCore::Definition::DiplomaticActionReferenceCollection && actionCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::AllianceCollectionBuilder
namespace GameCore::Definition {
class AllianceCollectionBuilder {
public:
    // XP2 declaration 0x21e8e90
    static GameCore::Definition::Alliance * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e8f80
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e8f90
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
