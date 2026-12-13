#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class DiplomaticAction_XP1 : public IProperties {
public:
    std::optional<std::string> m_AllianceType{};
    bool m_RequiresAllianceSoonToEnd{};
    const Alliance* m_AllianceReference{};
    const CommemorationType* m_RequiresGoldenAgeCommemorationTypeReference{};

    // Linux XP2 RVA 0x208ed20
    [[nodiscard]] const Alliance* GetAllianceReference() const { return m_AllianceReference; }
    // Linux XP2 RVA 0x2ab7000
    [[nodiscard]] const char* GetAllianceType() const { return m_AllianceType ? m_AllianceType->c_str() : nullptr; }
    // Linux XP2 RVA 0x2ab6da0
    [[nodiscard]] const CommemorationType* GetRequiresGoldenAgeCommemorationTypeReference() const { return m_RequiresGoldenAgeCommemorationTypeReference; }
    // Linux XP2 RVA 0x2ab6ff0
    [[nodiscard]] bool IsRequiresAllianceSoonToEnd() const { return m_RequiresAllianceSoonToEnd; }

    std::uint32_t m_DiplomaticActionTypeHash{};

    // Linux XP2 RVA 0x208edf0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_DiplomaticActionTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticAction_XP1
    // XP2 declaration 0x222c2c0
    DiplomaticAction_XP1();
    // XP2 declaration 0x227a720
    // XP2 declaration 0x227a760
    virtual ~DiplomaticAction_XP1();  // virtual slot 0
    // No separate body
    DiplomaticAction_XP1(const GameCore::Definition::DiplomaticAction_XP1 &);
    // No separate body
    DiplomaticAction_XP1(GameCore::Definition::DiplomaticAction_XP1 &&);
    // No separate body
    GameCore::Definition::DiplomaticAction_XP1 & operator=(const GameCore::Definition::DiplomaticAction_XP1 &);
    // No separate body
    GameCore::Definition::DiplomaticAction_XP1 & operator=(GameCore::Definition::DiplomaticAction_XP1 &&);
    // XP2 declaration 0x228c090
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x222c340
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22be3a0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231b830
    const char * GetTypeName() const;
    // XP2 declaration 0x21f2d40
    void SetAllianceType(const char * allianceType);
    // No separate body
    const char * GetDiplomaticActionType() const;
    // No separate body
    uint32 GetDiplomaticActionTypeHash() const;
    // XP2 declaration 0x21f2da0
    void SetDiplomaticActionType(const char * diplomaticActionType);
    // XP2 declaration 0x222c350
    void SetIsRequiresAllianceSoonToEnd(bool requiresAllianceSoonToEnd);
    // No separate body
    bool IsRequiresBrokenPromise() const;
    // XP2 declaration 0x222c360
    void SetIsRequiresBrokenPromise(bool requiresBrokenPromise);
    // No separate body
    bool IsRequiresDifferentLateGovernment() const;
    // XP2 declaration 0x222c370
    void SetIsRequiresDifferentLateGovernment(bool requiresDifferentLateGovernment);
    // No separate body
    const char * GetRequiresGoldenAgeCommemorationType() const;
    // XP2 declaration 0x21f2de0
    void SetRequiresGoldenAgeCommemorationType(const char * requiresGoldenAgeCommemorationType);
    // XP2 declaration 0x228c0b0
    void SetAllianceReference(const GameCore::Definition::Alliance * allianceReference);
    // XP2 declaration 0x228c0e0
    void SetRequiresGoldenAgeCommemorationTypeReference(const GameCore::Definition::CommemorationType * requiresGoldenAgeCommemorationTypeReference);
    // XP2 declaration 0x231b800
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_DiplomaticActionType;  // offset 0x20
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_RequiresGoldenAgeCommemorationType;  // offset 0x38
    bool m_RequiresBrokenPromise : 1;  // offset 0x48
    bool m_RequiresDifferentLateGovernment : 1;  // offset 0x48
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticAction_XP1AllianceReferencePropertyBuilder
namespace GameCore::Definition {
class DiplomaticAction_XP1AllianceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticAction_XP1AllianceReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228c060
    static const char * GetPropertySql();
    // XP2 declaration 0x228c0a0
    static void AssignProperty(GameCore::Definition::DiplomaticAction_XP1 * diplomaticAction_XP1, const GameCore::Definition::Alliance * allianceReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticAction_XP1CollectionBuilder
namespace GameCore::Definition {
class DiplomaticAction_XP1CollectionBuilder {
public:
    // XP2 declaration 0x21f2e40
    static GameCore::Definition::DiplomaticAction_XP1 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f2fa0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f2fb0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticAction_XP1RequiresGoldenAgeCommemorationTypeReferencePropertyBuilder
namespace GameCore::Definition {
class DiplomaticAction_XP1RequiresGoldenAgeCommemorationTypeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticAction_XP1RequiresGoldenAgeCommemorationTypeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228c0c0
    static const char * GetPropertySql();
    // XP2 declaration 0x228c0d0
    static void AssignProperty(GameCore::Definition::DiplomaticAction_XP1 * diplomaticAction_XP1, const GameCore::Definition::CommemorationType * requiresGoldenAgeCommemorationTypeReference);
};
}
#endif // XP2 scaffold
