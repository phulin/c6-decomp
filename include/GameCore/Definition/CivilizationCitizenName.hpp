#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class CivilizationCitizenName : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::string m_CitizenName{};
    std::string m_CivilizationType{};
    bool m_Female{};
    bool m_Modern{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetIsFemale(bool female);
    void SetIsModern(bool modern);

    [[nodiscard]] const char* GetCitizenName() const;
    [[nodiscard]] bool IsFemale() const;
    [[nodiscard]] bool IsModern() const;

    void SetCitizenName(const char * citizenName);
    void SetCivilizationType(const char * civilizationType);
    CivilizationCitizenName();
    ~CivilizationCitizenName() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
