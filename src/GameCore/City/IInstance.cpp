#include "GameCore/City/IInstance.hpp"

namespace GameCore::City {

// Linux XP2 RVA 0x288cdc0
// Linux XP2 RVA 0x288ce30
IInstance::~IInstance() = default;
    /* XP2 assembly
    0x288ce30: ud2
    */

// Linux XP2 RVA 0x288cf10
void IInstance::InitializePostLoad() {}

} // namespace GameCore::City
