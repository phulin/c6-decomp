#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class GovernorReplace : public IProperties {
public:
    const Governor* m_BaseGovernorReference{};

    // Linux XP2 RVA 0x2b0d5b0
    [[nodiscard]] const Governor* GetBaseGovernorReference() const { return m_BaseGovernorReference; }

    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x2b0d5c0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }

#if 0 // XP2 scaffold
// GameCore::Definition::GovernorReplace
    // XP2 declaration 0x22373d0
    GovernorReplace();
    // XP2 declaration 0x227cae0
    // XP2 declaration 0x227cb10
    virtual ~GovernorReplace();  // virtual slot 0
    // No separate body
    GovernorReplace(const GameCore::Definition::GovernorReplace &);
    // No separate body
    GovernorReplace(GameCore::Definition::GovernorReplace &&);
    // No separate body
    GameCore::Definition::GovernorReplace & operator=(const GameCore::Definition::GovernorReplace &);
    // No separate body
    GameCore::Definition::GovernorReplace & operator=(GameCore::Definition::GovernorReplace &&);
    // XP2 declaration 0x2295ae0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2237430
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22d74f0
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetReplacesGovernorType() const;
    // XP2 declaration 0x21fbfe0
    void SetReplacesGovernorType(const char * replacesGovernorType);
    // No separate body
    const char * GetUniqueGovernorType() const;
    // XP2 declaration 0x21fc000
    void SetUniqueGovernorType(const char * uniqueGovernorType);
    // XP2 declaration 0x2295b00
    void SetBaseGovernorReference(const GameCore::Definition::Governor * baseGovernorReference);
    // No separate body
    const GameCore::Definition::Governor * GetReplacementGovernorReference() const;
    // XP2 declaration 0x2295b30
    void SetReplacementGovernorReference(const GameCore::Definition::Governor * replacementGovernorReference);
    // XP2 declaration 0x231c6c0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    String::Basic m_ReplacesGovernorType;  // offset 0x18
    String::Basic m_UniqueGovernorType;  // offset 0x20
    const GameCore::Definition::Governor * m_ReplacementGovernorReference;  // offset 0x30
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::GovernorReplaceBaseGovernorReferencePropertyBuilder
namespace GameCore::Definition {
class GovernorReplaceBaseGovernorReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GovernorReplaceBaseGovernorReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2295ab0
    static const char * GetPropertySql();
    // XP2 declaration 0x2295af0
    static void AssignProperty(GameCore::Definition::GovernorReplace * governorReplace, const GameCore::Definition::Governor * baseGovernorReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GovernorReplaceCollectionBuilder
namespace GameCore::Definition {
class GovernorReplaceCollectionBuilder {
public:
    // XP2 declaration 0x21fc020
    static GameCore::Definition::GovernorReplace * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fc0c0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fc0d0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GovernorReplaceReplacementGovernorReferencePropertyBuilder
namespace GameCore::Definition {
class GovernorReplaceReplacementGovernorReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GovernorReplaceReplacementGovernorReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2295b10
    static const char * GetPropertySql();
    // XP2 declaration 0x2295b20
    static void AssignProperty(GameCore::Definition::GovernorReplace * governorReplace, const GameCore::Definition::Governor * replacementGovernorReference);
};
}
#endif // XP2 scaffold
