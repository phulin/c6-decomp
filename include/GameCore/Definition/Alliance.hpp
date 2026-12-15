#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Alliance : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_AllianceTypeHash{};
    std::string m_Description{};
    std::string m_Name{};
    std::optional<std::string> m_AllianceType{};
    DefinitionReferenceCollection<DiplomaticAction> m_ActionCollection{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::uint32_t GetAllianceTypeHash() const;
    void SetActionCollection(DiplomaticActionReferenceCollection&& actionCollection);

    [[nodiscard]] const char* GetTypeName() const;

    [[nodiscard]] const DefinitionReferenceCollection<DiplomaticAction>& GetActionCollection() const;
    [[nodiscard]] const char* GetAllianceType() const;

    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetAllianceType(const char * allianceType);
    void SetDescription(const char * description);
    void SetName(const char * name);
    Alliance();
    ~Alliance() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetName() const;
};
}
