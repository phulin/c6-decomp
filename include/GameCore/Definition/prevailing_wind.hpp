#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class PrevailingWind : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x2241f80
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22f0e30
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2241f90
    void SetMaximumLatitude(std::int32_t maximumLatitude) { m_MaximumLatitude = maximumLatitude; }
    // Linux XP2 RVA 0x2241fa0
    void SetMinimumLatitude(std::int32_t minimumLatitude) { m_MinimumLatitude = minimumLatitude; }
    // Linux XP2 RVA 0x2241fb0
    void SetWeight(std::int32_t weight) { m_Weight = weight; }

    std::string m_DirectionType{};

    // Linux XP2 RVA 0x2974800
    [[nodiscard]] const char* GetDirectionType() const { return m_DirectionType.c_str(); }

    std::int32_t m_MaximumLatitude{};
    std::int32_t m_MinimumLatitude{};
    std::int32_t m_Weight{};

    // Linux XP2 RVA 0x2974820
    [[nodiscard]] std::int32_t GetMaximumLatitude() const { return m_MaximumLatitude; }
    // Linux XP2 RVA 0x2974810
    [[nodiscard]] std::int32_t GetMinimumLatitude() const { return m_MinimumLatitude; }
    // Linux XP2 RVA 0x2974830
    [[nodiscard]] std::int32_t GetWeight() const { return m_Weight; }

    // XP2 declaration 0x2205c70
    void SetDirectionType(const char * directionType);
    // XP2 declaration 0x2241f40
    static void Construct();
    // XP2 declaration 0x227ea40
    // XP2 declaration 0x227ea70
    void Destruct();
    // XP2 declaration 0x231d550
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
