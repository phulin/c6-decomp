#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class BarbarianTribe : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_TribeTypeHash{};
    std::int32_t m_CityAttackBoldness{};
    std::int32_t m_PercentRangedUnits{};
    std::int32_t m_RaidingBoldness{};
    std::int32_t m_ResourceRange{};
    std::int32_t m_TurnsToWarriorSpawn{};
    std::string m_CityAttackOperation{};
    std::string m_DefenderTag{};
    std::string m_MeleeTag{};
    std::string m_RaidingBehaviorTree{};
    std::string m_RangedTag{};
    std::string m_ScoutingBehaviorTree{};
    std::string m_ScoutTag{};
    std::string m_SiegeTag{};
    std::string m_TribeType{};
    std::optional<std::string> m_Name{};
    std::optional<std::string> m_RequiredResource{};
    std::optional<std::string> m_SupportTag{};
    bool m_IsCoastal{};
    BarbarianAttackForceReferenceCollection m_AttackCollection{};
    const Resource* m_RequiredResourceReference{};
    DefinitionReferenceCollection<BarbarianTribeName> m_TribeNames{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::uint32_t GetTypeHash() const;
    void SetCityAttackBoldness(std::int32_t cityAttackBoldness);
    void SetIsIsCoastal(bool isCoastal);
    void SetPercentRangedUnits(std::int32_t percentRangedUnits);
    void SetRaidingBoldness(std::int32_t raidingBoldness);
    void SetResourceRange(std::int32_t resourceRange);
    void SetTurnsToWarriorSpawn(std::int32_t turnsToWarriorSpawn);
    [[nodiscard]] const BarbarianAttackForceReferenceCollection& GetAttackCollection() const;
    void SetAttackCollection(BarbarianAttackForceReferenceCollection&& attackCollection);
    void SetRequiredResourceReference(const Resource* requiredResourceReference);
    void SetTribeNames(BarbarianTribeNameReferenceCollection&& tribeNames);

    [[nodiscard]] const char* GetDefenderTag() const;
    [[nodiscard]] const char* GetMeleeTag() const;
    [[nodiscard]] const char* GetRangedTag() const;
    [[nodiscard]] const Resource* GetRequiredResourceReference() const;
    [[nodiscard]] const char* GetScoutTag() const;
    [[nodiscard]] const char* GetSiegeTag() const;
    [[nodiscard]] const char* GetSupportTag() const;
    [[nodiscard]] const DefinitionReferenceCollection<BarbarianTribeName>& GetTribeNames() const;
    [[nodiscard]] bool IsIsCoastal() const;

    [[nodiscard]] std::int32_t GetCityAttackBoldness() const;
    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] std::int32_t GetPercentRangedUnits() const;
    [[nodiscard]] std::int32_t GetRaidingBoldness() const;
    [[nodiscard]] std::int32_t GetResourceRange() const;
    [[nodiscard]] std::uint32_t GetTribeTypeHash() const;
    [[nodiscard]] std::int32_t GetTurnsToWarriorSpawn() const;

    void SetCityAttackOperation(const char * cityAttackOperation);
    void SetDefenderTag(const char * defenderTag);
    void SetMeleeTag(const char * meleeTag);
    void SetName(const char * name);
    void SetRaidingBehaviorTree(const char * raidingBehaviorTree);
    void SetRangedTag(const char * rangedTag);
    void SetRequiredResource(const char * requiredResource);
    void SetScoutingBehaviorTree(const char * scoutingBehaviorTree);
    void SetScoutTag(const char * scoutTag);
    void SetSiegeTag(const char * siegeTag);
    void SetSupportTag(const char * supportTag);
    void SetTribeType(const char * tribeType);
    BarbarianTribe();
    ~BarbarianTribe() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
    const char * GetScoutingBehaviorTree() const;
    const char * GetRaidingBehaviorTree() const;
    const char * GetCityAttackOperation() const;
};
}
