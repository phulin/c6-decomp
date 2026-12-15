#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class GameSpeed_Scaling : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_GameSpeedScalingTypeHash{};
    std::uint32_t m_ScalingTypeHash{};
    std::int32_t m_DefaultCostMultiplier{};
    std::string m_GameSpeedScalingType{};
    std::string m_GameSpeedType{};
    std::string m_ScalingType{};
    DefinitionReferenceCollection<GameSpeed_Duration> m_GameSpeedDurationCollection{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::uint32_t GetTypeHash() const;
    void SetDefaultCostMultiplier(std::int32_t defaultCostMultiplier);
    void SetGameSpeedDurationCollection(GameSpeed_DurationReferenceCollection&& gameSpeedDurationCollection);

    [[nodiscard]] const DefinitionReferenceCollection<GameSpeed_Duration>& GetGameSpeedDurationCollection() const;

    [[nodiscard]] std::int32_t GetDefaultCostMultiplier() const;
    [[nodiscard]] std::uint32_t GetScalingTypeHash() const;

    void SetGameSpeedScalingType(const char * gameSpeedScalingType);
    void SetGameSpeedType(const char * gameSpeedType);
    void SetScalingType(const char * scalingType);
    GameSpeed_Scaling();
    ~GameSpeed_Scaling() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
