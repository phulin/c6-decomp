#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Project_XP1 : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_ProjectTypeHash{};
    float m_IdentityPerCitizenChange{};
    std::string m_ProjectType{};
    bool m_UnlocksFromEffect{};

    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetIdentityPerCitizenChange(float identityPerCitizenChange);
    void SetIsUnlocksFromEffect(bool unlocksFromEffect);

    [[nodiscard]] float GetIdentityPerCitizenChange() const;
    [[nodiscard]] bool IsUnlocksFromEffect() const;

    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetProjectType(const char * projectType);
    Project_XP1();
    ~Project_XP1() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
