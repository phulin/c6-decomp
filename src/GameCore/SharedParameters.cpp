#include "GameCore/SharedParameters.hpp"

namespace GameCore::SharedParameters {

// Linux XP2 RVA 0x28199e0
bool Instance::Write(::Data::TypedVariantMap&) const { return false; }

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

// Linux XP2 RVA 0x2d51fe0
std::string Instance::toString() const {
    std::string text;
    text.reserve(128);
    text = "uiModifiers: ";
    text += std::to_string(modifiers);
    return text;
}

// Linux XP2 RVA 0x21a3950
void Instance::SetModifiers(std::uint32_t value) { modifiers = value; }

} // namespace GameCore::SharedParameters
