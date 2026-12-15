#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class NamedVolcano : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_NamedVolcanoTypeHash{};
    std::string m_Name{};
    std::string m_NamedVolcanoType{};
    DefinitionReferenceCollection<Civilization> m_VolcanoCivilizations{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetVolcanoCivilizations(CivilizationReferenceCollection&& volcanoCivilizations);

    [[nodiscard]] const char* GetName() const;
    [[nodiscard]] const DefinitionReferenceCollection<Civilization>& GetVolcanoCivilizations() const;

    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetName(const char * name);
    void SetNamedVolcanoType(const char * namedVolcanoType);
    NamedVolcano();
    ~NamedVolcano() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
