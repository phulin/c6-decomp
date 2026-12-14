#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class BarbarianTribeName : public IProperties {
public:
    std::optional<std::int32_t> m_NumMilitary{};
    std::optional<std::int32_t> m_NumScouts{};
    std::optional<std::int32_t> m_PercentRangedUnits{};
    std::optional<std::int32_t> m_RaidingBoldness{};
    std::optional<std::int32_t> m_TurnsToWarriorSpawn{};
    std::string m_TribeDisplayName{};
    const BarbarianTribe* m_TribeTypeReference{};

    // Linux XP2 RVA 0x28293f0
    [[nodiscard]] std::optional<std::int32_t> GetNumMilitary() const { return m_NumMilitary; }
    // Linux XP2 RVA 0x28293d0
    [[nodiscard]] std::optional<std::int32_t> GetNumScouts() const { return m_NumScouts; }
    // Linux XP2 RVA 0x2829430
    [[nodiscard]] std::optional<std::int32_t> GetPercentRangedUnits() const { return m_PercentRangedUnits; }
    // Linux XP2 RVA 0x28295e0
    [[nodiscard]] std::optional<std::int32_t> GetRaidingBoldness() const { return m_RaidingBoldness; }
    // Linux XP2 RVA 0x263da70
    [[nodiscard]] const char* GetTribeDisplayName() const { return m_TribeDisplayName.c_str(); }
    // Linux XP2 RVA 0x26b3290
    [[nodiscard]] const BarbarianTribe* GetTribeTypeReference() const { return m_TribeTypeReference; }
    // Linux XP2 RVA 0x2829410
    [[nodiscard]] std::optional<std::int32_t> GetTurnsToWarriorSpawn() const { return m_TurnsToWarriorSpawn; }

    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x282a3b0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }

public:
    // XP2 declaration 0x21ea170
    void SetRaidingBehaviorTree(const char * raidingBehaviorTree);
    // XP2 declaration 0x21ea1d0
    void SetScoutingBehaviorTree(const char * scoutingBehaviorTree);
    // XP2 declaration 0x21ea230
    void SetTribeDisplayName(const char * tribeDisplayName);
    // XP2 declaration 0x21ea250
    void SetTribeNameType(const char * tribeNameType);
    // XP2 declaration 0x21ea290
    void SetTribeType(const char * tribeType);
    // XP2 declaration 0x2222570
    static void Construct();
    // XP2 declaration 0x2222660
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2222670
    // DWARF: void SetNumMilitary(const GameCore::Optional<int> & numMilitary);
    void SetNumMilitary(const ::xp2::Type<"GameCore::Optional<int>"> & numMilitary);
    // XP2 declaration 0x22226a0
    // DWARF: void SetNumScouts(const GameCore::Optional<int> & numScouts);
    void SetNumScouts(const ::xp2::Type<"GameCore::Optional<int>"> & numScouts);
    // XP2 declaration 0x22226b0
    // DWARF: void SetPercentRangedUnits(const GameCore::Optional<int> & percentRangedUnits);
    void SetPercentRangedUnits(const ::xp2::Type<"GameCore::Optional<int>"> & percentRangedUnits);
    // XP2 declaration 0x22226c0
    // DWARF: void SetRaidingBoldness(const GameCore::Optional<int> & raidingBoldness);
    void SetRaidingBoldness(const ::xp2::Type<"GameCore::Optional<int>"> & raidingBoldness);
    // XP2 declaration 0x22226d0
    // DWARF: void SetTurnsToWarriorSpawn(const GameCore::Optional<int> & turnsToWarriorSpawn);
    void SetTurnsToWarriorSpawn(const ::xp2::Type<"GameCore::Optional<int>"> & turnsToWarriorSpawn);
    // XP2 declaration 0x2278930
    // XP2 declaration 0x2278990
    void Destruct();
    // XP2 declaration 0x2283840
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2283b60
    void SetAttackCollection(GameCore::Definition::BarbarianAttackForceReferenceCollection && attackCollection);
    // XP2 declaration 0x2283be0
    void SetTribeTypeReference(const GameCore::Definition::BarbarianTribe * tribeTypeReference);
    // XP2 declaration 0x22add50
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x22ae280
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231ae20
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231ae50
    const char * GetTypeName() const;
    // XP2 declaration 0x2829460
    const char * GetTribeNameType() const;
    // XP2 declaration 0x2829760
    const char * GetScoutingBehaviorTree() const;
    // XP2 declaration 0x28298f0
    const char * GetRaidingBehaviorTree() const;
    // XP2 declaration 0x2829950
    const GameCore::Definition::BarbarianAttackForceReferenceCollection & GetAttackCollection() const;
};
}
