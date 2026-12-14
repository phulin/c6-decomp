#include "GameCore/SharedParameters/shared_parameters.hpp"

namespace GameCore::SharedParameters {

// XP2 pending 0x28199e0
bool Instance::Write(::xp2::Type<"Data::TypedVariantMap"> & kParameters) const {
    /* XP2 assembly
    0x28199e0: xor    eax,eax
    0x28199e2: ret
    */
    ::xp2::unimplemented(0x28199e0);
}

// XP2 pending 0x2d51cd0
// XP2 pending 0x2d51fd0
void Instance::Destruct() {
    /* XP2 assembly
    0x2d51cd0: ud2
    */
    /* XP2 assembly
    0x2d51fd0: ret
    */
    ::xp2::unimplemented(0x2d51cd0);
}

} // namespace GameCore::SharedParameters
