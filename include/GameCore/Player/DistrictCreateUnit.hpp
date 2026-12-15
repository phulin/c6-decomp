#pragma once

class AutoVariableString;
namespace GameCore {
enum class DistrictTypes : int;
}

namespace GameCore::Player {

class DistrictCreateUnit {
public:
    DistrictCreateUnit();
    // XP2 declaration 0x2ae48b0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;

    GameCore::DistrictTypes m_eDistrict;  // 0x0
    unsigned int m_eUnitTypeHash;  // 0x4
};

} // namespace GameCore::Player
