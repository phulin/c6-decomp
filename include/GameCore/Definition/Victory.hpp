#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Victory : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_VictoryTypeHash{};
    std::int32_t m_CriticalPercentage{};
    std::string m_Blurb{};
    std::string m_Name{};
    std::string m_RequirementSetId{};
    std::string m_VictoryType{};
    std::optional<std::string> m_Description{};
    std::optional<std::string> m_Icon{};
    bool m_EnabledByDefault{};
    bool m_RequiresMultipleTeams{};
    std::optional<bool> m_OneMoreTurn{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::int32_t GetCriticalPercentage() const;
    void SetCriticalPercentage(std::int32_t criticalPercentage);
    void SetIsEnabledByDefault(bool enabledByDefault);
    void SetIsOneMoreTurn(const std::optional<bool>& oneMoreTurn);
    void SetIsRequiresMultipleTeams(bool requiresMultipleTeams);
    [[nodiscard]] std::uint32_t GetVictoryTypeHash() const;

    [[nodiscard]] const char* GetRequirementSetId() const;
    [[nodiscard]] const char* GetTypeName() const;
    [[nodiscard]] bool IsEnabledByDefault() const;
    [[nodiscard]] bool IsRequiresMultipleTeams() const;

    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetBlurb(const char * blurb);
    void SetDescription(const char * description);
    void SetIcon(const char * icon);
    void SetName(const char * name);
    void SetRequirementSetId(const char * requirementSetId);
    void SetVictoryType(const char * victoryType);
    Victory();
    ~Victory() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetVictoryType() const;
    const char * GetName() const;
};
}
