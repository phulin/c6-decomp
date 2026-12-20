#include "GameEffects/ArgumentDefinition.hpp"

namespace GameEffects {

// Linux XP2 RVA 0x2439be0
ArgumentDefinition::~ArgumentDefinition() = default;

// Linux XP2 RVA 0x2456060
ArgumentDefinition& ArgumentDefinition::operator=(ArgumentDefinition&&) noexcept = default;

// Linux XP2 RVA 0x24d0f70
ArgumentDefinition& ArgumentDefinition::operator=(const ArgumentDefinition&) = default;

} // namespace GameEffects
