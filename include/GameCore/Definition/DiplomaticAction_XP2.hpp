#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class DiplomaticAction_XP2 : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_DiplomaticActionTypeHash{};
    std::uint32_t m_PromiseTypeHash{};
    std::uint32_t m_RequiredPromiseHash{};
    std::int32_t m_FavorCost{};
    std::int32_t m_GrievanceCost{};
    std::int32_t m_GrievancesForRefusal{};
    std::int32_t m_GrievancesPerIncursion{};
    std::string m_DiplomaticActionType{};
    std::optional<std::string> m_PromiseType{};
    std::optional<std::string> m_RequiredPromise{};

    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetFavorCost(std::int32_t favorCost);
    void SetGrievanceCost(std::int32_t grievanceCost);
    void SetGrievancesForRefusal(std::int32_t grievancesForRefusal);
    void SetGrievancesPerIncursion(std::int32_t grievancesPerIncursion);

    [[nodiscard]] const char* GetRequiredPromise() const;

    [[nodiscard]] std::int32_t GetFavorCost() const;
    [[nodiscard]] std::int32_t GetGrievancesForRefusal() const;
    [[nodiscard]] std::int32_t GetGrievancesPerIncursion() const;
    [[nodiscard]] std::uint32_t GetPromiseTypeHash() const;
    [[nodiscard]] std::uint32_t GetRequiredPromiseHash() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetDiplomaticActionType(const char * diplomaticActionType);
    void SetPromiseType(const char * promiseType);
    void SetRequiredPromise(const char * requiredPromise);
    DiplomaticAction_XP2();
    ~DiplomaticAction_XP2() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
