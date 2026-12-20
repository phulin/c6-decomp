#include "GameCore/Definition/Building_XP2.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Definition {

// XP2 pending 0x20a12b0
const GameCore::Definition::Building * Building_XP2::GetBuildingReference() const {
    /* XP2 assembly
    0x20a12b0: mov    rax,QWORD PTR [rdi+0x50]
    0x20a12b4: ret
    */
    ::xp2::unimplemented(0x20a12b0);
}

// Linux XP2 RVA 0x2227980
Building_XP2::Building_XP2() = default;

Building_XP2::Building_XP2(std::int32_t housing, std::int32_t entertainment, bool present, bool pillaged,
                 std::int32_t bonus, std::int32_t range, std::span<const Simulation::RegionalBuilding> copies)
    : housing(housing), entertainment(entertainment), present(present), pillaged(pillaged),
      power_bonus(bonus), regional_range(range), regional_copies(copies) {}

// Linux XP2 RVA 0x22796d0
// Linux XP2 RVA 0x2279700
Building_XP2::~Building_XP2() = default;

} // namespace GameCore::Definition
