#include "GameCore/Definition/Resource_Distribution.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x226c8e0
Resource_Distribution::Resource_Distribution() = default;

// Linux XP2 RVA 0x227fe20
Resource_Distribution::~Resource_Distribution() = default;

// XP2 pending 0x231de90
void Resource_Distribution::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231de90: ret
    */
    xp2::unimplemented(0x231de90);
}

} // namespace GameCore::Definition
