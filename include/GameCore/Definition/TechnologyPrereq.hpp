#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

namespace GameCore::Definition {
class TechnologyPrereq : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::string m_PrereqTech{};
    std::string m_Technology{};
    const Technology* m_PrereqTechReference{};
    const Technology* m_TechnologyReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetCollectionIndex(std::uint32_t index);
    void SetPrereqTechReference(const Technology* prereqTechReference);
    void SetTechnologyReference(const Technology* technologyReference);

    void SetPrereqTech(const char* value);
    void SetTechnology(const char* value);
    TechnologyPrereq();

    [[nodiscard]] const Technology* GetPrereqTechReference() const;

    void SetDatabaseRowId(std::int32_t value);

    ~TechnologyPrereq() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
