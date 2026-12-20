#include "Data/TypedVariantKeyedContainer.hpp"
#include "GameCore/Definition/IProperties.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x26411d0
IProperties::IProperties() : m_pkProperties(nullptr) {}

// Linux XP2 RVA 0x26411f0
IProperties::~IProperties() { delete m_pkProperties; }

} // namespace GameCore::Definition
