#include "GameEffects/IModifier.hpp"

namespace GameEffects {

// Linux XP2 RVA 0x241c000
IModifier::IModifier() = default;

// Linux XP2 RVA 0x2439c70
// Linux XP2 RVA 0x2439c60
IModifier::~IModifier() = default;

bool IModifier::GetMetaDataValue(const std::string&, ModifierObjectReference, GameCore::FixedPoint&) const {
    return false;
}

bool IModifier::GetMetaDataValue(const std::string&, ModifierObjectReference, std::string&) const {
    return false;
}

} // namespace GameEffects
