#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class MajorStartingUnit : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_DistrictHash{};
    std::int32_t m_Quantity{};
    float m_DifficultyDelta{};
    std::string m_District{};
    std::string m_Era{};
    std::string m_Unit{};
    std::optional<std::string> m_MinDifficulty{};
    bool m_AiOnly{};
    bool m_NotStartTile{};
    bool m_OnDistrictCreated{};
    const Difficulty* m_DifficultyReference{};
    const Era* m_EraReference{};
    const Unit* m_UnitReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetIsAiOnly(bool aiOnly);
    void SetDifficultyDelta(float difficultyDelta);
    void SetIsNotStartTile(bool notStartTile);
    void SetIsOnDistrictCreated(bool onDistrictCreated);
    void SetQuantity(std::int32_t quantity);
    void SetDifficultyReference(const Difficulty* difficultyReference);
    void SetEraReference(const Era* eraReference);
    void SetUnitReference(const Unit* unitReference);

    [[nodiscard]] float GetDifficultyDelta() const;
    [[nodiscard]] const Difficulty* GetDifficultyReference() const;
    [[nodiscard]] const Unit* GetUnitReference() const;
    [[nodiscard]] bool IsAiOnly() const;
    [[nodiscard]] bool IsNotStartTile() const;
    [[nodiscard]] bool IsOnDistrictCreated() const;

    [[nodiscard]] std::uint32_t GetDistrictHash() const;
    [[nodiscard]] std::int32_t GetQuantity() const;

    void SetDistrict(const char * district);
    void SetEra(const char * era);
    void SetMinDifficulty(const char * minDifficulty);
    void SetUnit(const char * unit);
    MajorStartingUnit();
    ~MajorStartingUnit() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
