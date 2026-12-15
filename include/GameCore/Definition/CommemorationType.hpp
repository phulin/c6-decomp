#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class CommemorationType : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_CommemorationTypeHash{};
    std::string m_CommemorationType{};
    std::optional<std::string> m_MaximumGameEra{};
    std::optional<std::string> m_MinimumGameEra{};
    std::optional<std::string> m_CategoryDescription{};
    std::optional<std::string> m_DarkAgeBonusDescription{};
    std::optional<std::string> m_GoldenAgeBonusDescription{};
    std::optional<std::string> m_NormalAgeBonusDescription{};
    CommemorationModifiersReferenceCollection m_CommemorationCollection{};
    ComplimentModifiersReferenceCollection m_ComplimentCollection{};
    const Era* m_MaximumGameEraReference{};
    const Era* m_MinimumGameEraReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetCommemorationCollection(CommemorationModifiersReferenceCollection&& commemorationCollection);
    void SetComplimentCollection(ComplimentModifiersReferenceCollection&& complimentCollection);
    void SetMaximumGameEraReference(const Era* maximumGameEraReference);
    void SetMinimumGameEraReference(const Era* minimumGameEraReference);

    [[nodiscard]] const char* GetCommemorationType() const;
    [[nodiscard]] const Era* GetMaximumGameEraReference() const;
    [[nodiscard]] const Era* GetMinimumGameEraReference() const;

    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetCategoryDescription(const char * categoryDescription);
    void SetCommemorationType(const char * commemorationType);
    void SetDarkAgeBonusDescription(const char * darkAgeBonusDescription);
    void SetGoldenAgeBonusDescription(const char * goldenAgeBonusDescription);
    void SetMaximumGameEra(const char * maximumGameEra);
    void SetMinimumGameEra(const char * minimumGameEra);
    void SetNormalAgeBonusDescription(const char * normalAgeBonusDescription);
    CommemorationType();
    ~CommemorationType() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
