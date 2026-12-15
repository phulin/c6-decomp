#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Quest : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_QuestTypeHash{};
    std::string m_Description{};
    std::string m_IconString{};
    std::string m_Name{};
    std::string m_QuestType{};
    std::string m_Reward{};
    std::optional<std::string> m_InstanceDescription{};
    std::optional<std::string> m_InstanceName{};
    std::optional<std::string> m_InstanceReward{};

    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);

    [[nodiscard]] const char* GetInstanceName() const;
    [[nodiscard]] const char* GetInstanceReward() const;
    [[nodiscard]] const char* GetName() const;
    [[nodiscard]] const char* GetReward() const;

    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetDescription(const char * description);
    void SetIconString(const char * iconString);
    void SetInstanceDescription(const char * instanceDescription);
    void SetInstanceName(const char * instanceName);
    void SetInstanceReward(const char * instanceReward);
    void SetName(const char * name);
    void SetQuestType(const char * questType);
    void SetReward(const char * reward);
    Quest();
    ~Quest() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
    const char * GetDescription() const;
    const char * GetInstanceDescription() const;
};
}
