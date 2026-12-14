#include "GameCore/Definition/PropertyManagerAccessor.hpp"
#include "GameCore/Utilities/utilities.hpp"

namespace GameCore::Definition {

// Civ6 0x396a2b0, 0x396a350 and 0x3968580
Data::VariantKey PropertyManager::RegisterKey(const char* name) {
    const auto key = Utilities::GetLazyHasher().CalcString(name, UINT32_MAX);
    names.try_emplace(key, name);
    return key;
}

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
