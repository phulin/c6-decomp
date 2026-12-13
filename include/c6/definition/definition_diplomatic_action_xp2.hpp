#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class DiplomaticAction_XP2 : public IProperties {
public:
    std::optional<std::string> m_RequiredPromise{};

    // Linux XP2 RVA 0x2ab70a0
    [[nodiscard]] const char* GetRequiredPromise() const { return m_RequiredPromise ? m_RequiredPromise->c_str() : nullptr; }

    std::uint32_t m_DiplomaticActionTypeHash{};
    std::uint32_t m_PromiseTypeHash{};
    std::uint32_t m_RequiredPromiseHash{};
    std::int32_t m_FavorCost{};
    std::int32_t m_GrievancesForRefusal{};
    std::int32_t m_GrievancesPerIncursion{};

    // Linux XP2 RVA 0x291cb00
    [[nodiscard]] std::int32_t GetFavorCost() const { return m_FavorCost; }
    // Linux XP2 RVA 0x2ab7f00
    [[nodiscard]] std::int32_t GetGrievancesForRefusal() const { return m_GrievancesForRefusal; }
    // Linux XP2 RVA 0x2ab88d0
    [[nodiscard]] std::int32_t GetGrievancesPerIncursion() const { return m_GrievancesPerIncursion; }
    // Linux XP2 RVA 0x291caf0
    [[nodiscard]] std::uint32_t GetPromiseTypeHash() const { return m_PromiseTypeHash; }
    // Linux XP2 RVA 0x2ab70d0
    [[nodiscard]] std::uint32_t GetRequiredPromiseHash() const { return m_RequiredPromiseHash; }
    // Linux XP2 RVA 0x22bf0f0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_DiplomaticActionTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticAction_XP2
    // XP2 declaration 0x222c580
    DiplomaticAction_XP2();
    // XP2 declaration 0x227a780
    // XP2 declaration 0x227a7c0
    virtual ~DiplomaticAction_XP2();  // virtual slot 0
    // No separate body
    DiplomaticAction_XP2(const GameCore::Definition::DiplomaticAction_XP2 &);
    // No separate body
    DiplomaticAction_XP2(GameCore::Definition::DiplomaticAction_XP2 &&);
    // No separate body
    GameCore::Definition::DiplomaticAction_XP2 & operator=(const GameCore::Definition::DiplomaticAction_XP2 &);
    // No separate body
    GameCore::Definition::DiplomaticAction_XP2 & operator=(GameCore::Definition::DiplomaticAction_XP2 &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x222c600
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22bebc0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231b890
    const char * GetTypeName() const;
    // No separate body
    const char * GetDiplomaticActionType() const;
    // No separate body
    uint32 GetDiplomaticActionTypeHash() const;
    // XP2 declaration 0x21f2fe0
    void SetDiplomaticActionType(const char * diplomaticActionType);
    // XP2 declaration 0x222c610
    void SetFavorCost(int32 favorCost);
    // No separate body
    int32 GetGrievanceCost() const;
    // XP2 declaration 0x222c620
    void SetGrievanceCost(int32 grievanceCost);
    // XP2 declaration 0x222c630
    void SetGrievancesForRefusal(int32 grievancesForRefusal);
    // XP2 declaration 0x222c640
    void SetGrievancesPerIncursion(int32 grievancesPerIncursion);
    // No separate body
    const char * GetPromiseType() const;
    // XP2 declaration 0x21f3020
    void SetPromiseType(const char * promiseType);
    // XP2 declaration 0x21f30a0
    void SetRequiredPromise(const char * requiredPromise);
    // XP2 declaration 0x231b860
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    int32 m_GrievanceCost;  // offset 0x28
    String::Basic m_DiplomaticActionType;  // offset 0x38
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_PromiseType;  // offset 0x40
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticAction_XP2CollectionBuilder
namespace GameCore::Definition {
class DiplomaticAction_XP2CollectionBuilder {
public:
    // XP2 declaration 0x21f3120
    static GameCore::Definition::DiplomaticAction_XP2 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f3290
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f32a0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
