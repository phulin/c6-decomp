#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class NamedMountain : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_NamedMountainTypeHash{};
    std::string m_Name{};
    std::string m_NamedMountainType{};
    DefinitionReferenceCollection<Civilization> m_MountainCivilizations{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetMountainCivilizations(CivilizationReferenceCollection&& mountainCivilizations);

    [[nodiscard]] const DefinitionReferenceCollection<Civilization>& GetMountainCivilizations() const;
    [[nodiscard]] const char* GetName() const;

    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetName(const char * name);
    void SetNamedMountainType(const char * namedMountainType);
    NamedMountain();
    ~NamedMountain() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
