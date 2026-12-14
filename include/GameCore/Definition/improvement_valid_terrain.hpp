#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Improvement_ValidTerrain : public IProperties {
public:
    std::string m_ImprovementType{};
    std::string m_TerrainType{};
    std::optional<std::string> m_PrereqCivic{};
    std::optional<std::string> m_PrereqTech{};
    const Civic* m_PrereqCivicReference{};
    const Technology* m_PrereqTechReference{};

    // Linux XP2 RVA 0x2a3e190
    [[nodiscard]] const char* GetImprovementType() const { return m_ImprovementType.c_str(); }
    // Linux XP2 RVA 0x2a3e210
    [[nodiscard]] const char* GetPrereqCivic() const { return m_PrereqCivic ? m_PrereqCivic->c_str() : nullptr; }
    // Linux XP2 RVA 0x2a3e1a0
    [[nodiscard]] const Civic* GetPrereqCivicReference() const { return m_PrereqCivicReference; }
    // Linux XP2 RVA 0x2a3e240
    [[nodiscard]] const char* GetPrereqTech() const { return m_PrereqTech ? m_PrereqTech->c_str() : nullptr; }
    // Linux XP2 RVA 0x2a3e1b0
    [[nodiscard]] const Technology* GetPrereqTechReference() const { return m_PrereqTechReference; }
    // Linux XP2 RVA 0x2a3e180
    [[nodiscard]] const char* GetTerrainType() const { return m_TerrainType.c_str(); }

    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x2a3e170
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }

};
}
