#include "GameCore/Definition/PropertyManagerAccessor.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2641140
PropertyManagerAccessor::~PropertyManagerAccessor() = default;

// Linux XP2 RVA 0x2641150
PropertyManager* PropertyManagerAccessor::Get() {
    if (!m_pkPropertyManager) m_pkPropertyManager = std::make_unique<PropertyManager>();
    return m_pkPropertyManager.get();
}

// Linux XP2 RVA 0x2641510
PropertyManagerAccessor::PropertyManagerAccessor() = default;

} // namespace GameCore::Definition
