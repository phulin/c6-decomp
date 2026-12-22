#include "GameCore/SharedParameters/Instance.hpp"
#include "AutoVariableString.hpp"
#include "Data/TypedVariantMap.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x21a3950
void GameCore::SharedParameters::Instance::SetModifiers(uint uiValue) {
    this->uiModifiers = uiValue;
}

namespace GameCore::SharedParameters {

// Linux XP2 RVA 0x2d51cb0
Instance::Instance() : uiModifiers(0) {}

// Linux XP2 RVA 0x2d51cd0
// Linux XP2 RVA 0x2d51fd0
Instance::~Instance() = default;

// Linux XP2 RVA 0x2d51fe0
AutoVariableString Instance::toString() const {
    AutoVariableString result;
    result.reserve(128);
    result.sprintf("uiModifiers: %u", uiModifiers);
    return result;
}

// Linux XP2 RVA 0x28199e0
bool Instance::Write(::Data::TypedVariantMap &) const { return false; }

} // namespace GameCore::SharedParameters

// Linux XP2 RVA 0x2d9c430
uint GameCore::SharedParameters::Instance::GetModifiers() const { return uiModifiers; }
