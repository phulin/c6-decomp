#pragma once

#include "GameCore/Definition/i_properties.hpp"

#include "GameCore/Definition/references.hpp"

namespace GameCore::Definition {
class Map_GreatPersonClass;
class Map : public IProperties {
public:
    DefinitionReferenceCollection<Map_GreatPersonClass> m_GreatPersonClassesReference{};

    // Linux XP2 RVA 0x29d4120
    [[nodiscard]] const DefinitionReferenceCollection<Map_GreatPersonClass>& GetGreatPersonClassesReference() const { return m_GreatPersonClassesReference; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_MapSizeTypeHash{};
    std::int32_t m_Continents{};
    std::int32_t m_GridHeight{};
    std::int32_t m_GridWidth{};

    // Linux XP2 RVA 0x295bcd0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2d199c0
    [[nodiscard]] std::int32_t GetContinents() const { return m_Continents; }
    // Linux XP2 RVA 0x2974ba0
    [[nodiscard]] std::int32_t GetGridHeight() const { return m_GridHeight; }
    // Linux XP2 RVA 0x2974b90
    [[nodiscard]] std::int32_t GetGridWidth() const { return m_GridWidth; }
    // Linux XP2 RVA 0x2973e20
    [[nodiscard]] std::uint32_t GetMapSizeTypeHash() const { return m_MapSizeTypeHash; }
    // Linux XP2 RVA 0x22e4620
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_MapSizeTypeHash; }

};
}
