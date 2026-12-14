#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Project_GreatPersonPoint : public IProperties {
public:
    const GreatPersonClass* m_GreatPersonClassReference{};

    // Linux XP2 RVA 0x21d60b0
    [[nodiscard]] const GreatPersonClass* GetGreatPersonClassReference() const { return m_GreatPersonClassReference; }

    std::uint32_t m_PointProgressionModelHash{};
    std::int32_t m_PointProgressionParam1{};
    std::int32_t m_Points{};

    // Linux XP2 RVA 0x2b148a0
    [[nodiscard]] std::uint32_t GetPointProgressionModelHash() const { return m_PointProgressionModelHash; }
    // Linux XP2 RVA 0x21d60d0
    [[nodiscard]] std::int32_t GetPointProgressionParam1() const { return m_PointProgressionParam1; }
    // Linux XP2 RVA 0x21d60c0
    [[nodiscard]] std::int32_t GetPoints() const { return m_Points; }

};
}
