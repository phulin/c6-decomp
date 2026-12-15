#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Map_GreatPersonClass : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::optional<std::int32_t> m_MaxWorldInstances{};
    std::string m_GreatPersonClassType{};
    std::string m_MapSizeType{};
    const GreatPersonClass* m_GreatPersonClassReference{};
    const Map* m_MapSizeReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetMaxWorldInstances(const std::optional<std::int32_t>& maxWorldInstances);
    void SetGreatPersonClassReference(const GreatPersonClass* greatPersonClassReference);
    void SetMapSizeReference(const Map* mapSizeReference);

    [[nodiscard]] const GreatPersonClass* GetGreatPersonClassReference() const;
    [[nodiscard]] std::optional<std::int32_t> GetMaxWorldInstances() const;

    void SetGreatPersonClassType(const char * greatPersonClassType);
    void SetMapSizeType(const char * mapSizeType);
    Map_GreatPersonClass();
    ~Map_GreatPersonClass() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
