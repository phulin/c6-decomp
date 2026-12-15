#pragma once

class AutoVariableString;
namespace GameCore {
enum class CivicTypes : int;
enum class DistrictTypes : int;
}

namespace GameCore::Player {

class DistrictUnlockCivic {
public:
    DistrictUnlockCivic();
    // XP2 declaration 0x2ae49d0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;

    GameCore::DistrictTypes m_eDistrict;  // 0x0
    GameCore::CivicTypes m_eCivic;  // 0x4
};

} // namespace GameCore::Player
