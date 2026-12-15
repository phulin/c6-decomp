#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Moment : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_MomentTypeHash{};
    std::int32_t m_InterestLevel{};
    std::optional<std::int32_t> m_EraScore{};
    std::optional<std::int32_t> m_RepeatTurnCooldown{};
    std::string m_MomentType{};
    std::optional<std::string> m_BackgroundTexture{};
    std::optional<std::string> m_CommemorationType{};
    std::optional<std::string> m_IconTexture{};
    std::optional<std::string> m_MaximumGameEra{};
    std::optional<std::string> m_MinimumGameEra{};
    std::optional<std::string> m_MomentIllustrationType{};
    std::optional<std::string> m_ObsoleteEra{};
    std::string m_Description{};
    std::string m_Name{};
    std::optional<std::string> m_InstanceDescription{};
    const CommemorationType* m_CommemorationReference{};
    const Era* m_MaximumGameEraReference{};
    const Era* m_MinimumGameEraReference{};
    const Era* m_ObsoleteEraReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    void SetCollectionIndex(std::uint32_t index);
    void SetEraScore(const std::optional<std::int32_t>& eraScore);
    [[nodiscard]] std::int32_t GetInterestLevel() const;
    void SetInterestLevel(std::int32_t interestLevel);
    void SetRepeatTurnCooldown(const std::optional<std::int32_t>& repeatTurnCooldown);
    void SetCommemorationReference(const CommemorationType* commemorationReference);
    void SetMaximumGameEraReference(const Era* maximumGameEraReference);
    void SetMinimumGameEraReference(const Era* minimumGameEraReference);
    void SetObsoleteEraReference(const Era* obsoleteEraReference);

    [[nodiscard]] const char* GetDescription() const;
    [[nodiscard]] std::optional<std::int32_t> GetEraScore() const;
    [[nodiscard]] const char* GetInstanceDescription() const;
    [[nodiscard]] const Era* GetMaximumGameEraReference() const;
    [[nodiscard]] const Era* GetMinimumGameEraReference() const;
    [[nodiscard]] const char* GetName() const;
    [[nodiscard]] const Era* GetObsoleteEraReference() const;
    [[nodiscard]] std::optional<std::int32_t> GetRepeatTurnCooldown() const;

    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetBackgroundTexture(const char * backgroundTexture);
    void SetCommemorationType(const char * commemorationType);
    void SetDescription(const char * description);
    void SetIconTexture(const char * iconTexture);
    void SetInstanceDescription(const char * instanceDescription);
    void SetMaximumGameEra(const char * maximumGameEra);
    void SetMinimumGameEra(const char * minimumGameEra);
    void SetMomentIllustrationType(const char * momentIllustrationType);
    void SetMomentType(const char * momentType);
    void SetName(const char * name);
    void SetObsoleteEra(const char * obsoleteEra);
    Moment();
    ~Moment() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
    const char * GetCommemorationType() const;
    const char * GetMomentType() const;
};
}
