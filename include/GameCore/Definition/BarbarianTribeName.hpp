#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class BarbarianTribeName : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_TribeNameTypeHash{};
    std::optional<std::int32_t> m_NumMilitary{};
    std::optional<std::int32_t> m_NumScouts{};
    std::optional<std::int32_t> m_PercentRangedUnits{};
    std::optional<std::int32_t> m_RaidingBoldness{};
    std::optional<std::int32_t> m_TurnsToWarriorSpawn{};
    std::string m_TribeDisplayName{};
    std::string m_TribeNameType{};
    std::string m_TribeType{};
    std::optional<std::string> m_RaidingBehaviorTree{};
    std::optional<std::string> m_ScoutingBehaviorTree{};
    BarbarianAttackForceReferenceCollection m_AttackCollection{};
    const BarbarianTribe* m_TribeTypeReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::uint32_t GetTypeHash() const;
    void SetNumMilitary(const std::optional<std::int32_t>& numMilitary);
    void SetNumScouts(const std::optional<std::int32_t>& numScouts);
    void SetPercentRangedUnits(const std::optional<std::int32_t>& percentRangedUnits);
    void SetRaidingBoldness(const std::optional<std::int32_t>& raidingBoldness);
    void SetTurnsToWarriorSpawn(const std::optional<std::int32_t>& turnsToWarriorSpawn);
    [[nodiscard]] const BarbarianAttackForceReferenceCollection& GetAttackCollection() const;
    void SetAttackCollection(BarbarianAttackForceReferenceCollection&& attackCollection);
    void SetTribeTypeReference(const BarbarianTribe* tribeTypeReference);

    [[nodiscard]] std::optional<std::int32_t> GetNumMilitary() const;
    [[nodiscard]] std::optional<std::int32_t> GetNumScouts() const;
    [[nodiscard]] std::optional<std::int32_t> GetPercentRangedUnits() const;
    [[nodiscard]] std::optional<std::int32_t> GetRaidingBoldness() const;
    [[nodiscard]] const char* GetTribeDisplayName() const;
    [[nodiscard]] const BarbarianTribe* GetTribeTypeReference() const;
    [[nodiscard]] std::optional<std::int32_t> GetTurnsToWarriorSpawn() const;

    [[nodiscard]] std::uint32_t GetCollectionIndex() const;

    void SetRaidingBehaviorTree(const char * raidingBehaviorTree);
    void SetScoutingBehaviorTree(const char * scoutingBehaviorTree);
    void SetTribeDisplayName(const char * tribeDisplayName);
    void SetTribeNameType(const char * tribeNameType);
    void SetTribeType(const char * tribeType);
    BarbarianTribeName();
    ~BarbarianTribeName() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
    const char * GetTribeNameType() const;
    const char * GetScoutingBehaviorTree() const;
    const char * GetRaidingBehaviorTree() const;
};
}
