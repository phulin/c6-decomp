#pragma once

class AutoVariableString;
namespace GameCore {
enum class DistrictTypes : int;
enum class TechTypes : int;
}

namespace GameCore::Player {

class DistrictUnlockTech {
public:
    DistrictUnlockTech();
    // XP2 declaration 0x2ae4970
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;

    GameCore::DistrictTypes m_eDistrict;  // 0x0
    GameCore::TechTypes m_eTechnology;  // 0x4
};

} // namespace GameCore::Player
