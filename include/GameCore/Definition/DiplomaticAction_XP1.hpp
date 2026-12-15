#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class DiplomaticAction_XP1 : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_DiplomaticActionTypeHash{};
    std::string m_DiplomaticActionType{};
    std::optional<std::string> m_AllianceType{};
    std::optional<std::string> m_RequiresGoldenAgeCommemorationType{};
    bool m_RequiresAllianceSoonToEnd{};
    bool m_RequiresBrokenPromise{};
    bool m_RequiresDifferentLateGovernment{};
    const Alliance* m_AllianceReference{};
    const CommemorationType* m_RequiresGoldenAgeCommemorationTypeReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetIsRequiresAllianceSoonToEnd(bool requiresAllianceSoonToEnd);
    void SetIsRequiresBrokenPromise(bool requiresBrokenPromise);
    void SetIsRequiresDifferentLateGovernment(bool requiresDifferentLateGovernment);
    void SetAllianceReference(const Alliance* allianceReference);
    void SetRequiresGoldenAgeCommemorationTypeReference(const CommemorationType* requiresGoldenAgeCommemorationTypeReference);

    [[nodiscard]] const Alliance* GetAllianceReference() const;
    [[nodiscard]] const char* GetAllianceType() const;
    [[nodiscard]] const CommemorationType* GetRequiresGoldenAgeCommemorationTypeReference() const;
    [[nodiscard]] bool IsRequiresAllianceSoonToEnd() const;

    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetAllianceType(const char * allianceType);
    void SetDiplomaticActionType(const char * diplomaticActionType);
    void SetRequiresGoldenAgeCommemorationType(const char * requiresGoldenAgeCommemorationType);
    DiplomaticAction_XP1();
    ~DiplomaticAction_XP1() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
