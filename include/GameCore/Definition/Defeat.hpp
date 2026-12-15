#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Defeat : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_DefeatTypeHash{};
    std::string m_Blurb{};
    std::string m_DefeatType{};
    std::string m_Name{};
    std::string m_RequirementSetId{};
    bool m_EnabledByDefault{};
    bool m_Global{};
    std::optional<bool> m_OneMoreTurn{};

    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetIsEnabledByDefault(bool enabledByDefault);
    void SetIsGlobal(bool global);
    void SetIsOneMoreTurn(const std::optional<bool>& oneMoreTurn);

    [[nodiscard]] const char* GetRequirementSetId() const;
    [[nodiscard]] const char* GetTypeName() const;
    [[nodiscard]] bool IsEnabledByDefault() const;
    [[nodiscard]] bool IsGlobal() const;

    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetBlurb(const char * blurb);
    void SetDefeatType(const char * defeatType);
    void SetName(const char * name);
    void SetRequirementSetId(const char * requirementSetId);
    Defeat();
    ~Defeat() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetName() const;
};
}
