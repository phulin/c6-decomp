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

// Linux XP2 RVA 0x28199e0
bool Instance::Write(::Data::TypedVariantMap &) const { return false; }

} // namespace GameCore::SharedParameters
