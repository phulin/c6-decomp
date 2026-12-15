#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class NamedSeaCivilization : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::string m_CivilizationType{};
    std::string m_NamedSeaType{};
    const NamedSea* m_NamedSeaReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetNamedSeaReference(const NamedSea* namedSeaReference);

    [[nodiscard]] const char* GetCivilizationType() const;
    [[nodiscard]] const NamedSea* GetNamedSeaReference() const;

    void SetCivilizationType(const char * civilizationType);
    void SetNamedSeaType(const char * namedSeaType);
    NamedSeaCivilization();
    ~NamedSeaCivilization() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
