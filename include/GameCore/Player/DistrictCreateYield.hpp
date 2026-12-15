#pragma once

class AutoVariableString;
namespace GameCore {
enum class DistrictTypes : int;
enum class ImprovementTypes : int;
enum class YieldTypes : int;
}

namespace GameCore::Player {

class DistrictCreateYield {
public:
    DistrictCreateYield();
    // XP2 declaration 0x2ae4850
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;

    GameCore::DistrictTypes m_eDistrict;  // 0x0
    GameCore::YieldTypes m_eYield;  // 0x4
    int m_iAmount;  // 0x8
    bool m_bYieldBasedOnAppeal;  // 0xc
    bool m_bMustReplaceImprovement;  // 0xd
    GameCore::ImprovementTypes m_eImprovement;  // 0x10
};

} // namespace GameCore::Player
