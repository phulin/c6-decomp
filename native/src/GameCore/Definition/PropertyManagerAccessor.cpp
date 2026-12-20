#include "GameCore/Definition/PropertyManagerAccessor.hpp"
#include "Data/TypedVariantManager.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2641510
PropertyManagerAccessor::PropertyManagerAccessor() : m_pkPropertyManager(nullptr) {}

// Linux XP2 RVA 0x2641140
PropertyManagerAccessor::~PropertyManagerAccessor() { delete m_pkPropertyManager; }

// Linux XP2 RVA 0x2641150
PropertyManager * PropertyManagerAccessor::Get() {
    if (!m_pkPropertyManager) m_pkPropertyManager = new PropertyManager;
    return m_pkPropertyManager;
}

} // namespace GameCore::Definition
