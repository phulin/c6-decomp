#include "GameCore/Map/Route/Instance.hpp"

#include "Data/TypedVariant.hpp"
#include "GameCore/Map/Plot/Instance.hpp"

namespace GameCore::Map::Route {

// Linux XP2 RVA 0x2bcae80
Instance::Instance(Plot::Instance* pkOwner) : m_pkOwner(pkOwner) {}

// Linux XP2 RVA 0x2bcf310
Connections Instance::GetExplicitConnections() const {
    constexpr auto key = static_cast<Data::VariantKey>(Properties::Types::ExplicitConnections);
    const auto* value = GetProperties().FindVariant(key);
    return value ? Connections(static_cast<std::uint64_t>(*value)) : Connections();
}

// Linux XP2 RVA 0x2bcf360
const Instance::PropertyMap& Instance::GetProperties() const {
    return m_pkOwner->GetDynamicProperties(Map::Properties::Types::Route);
}

// Linux XP2 RVA 0x2bcf380
Instance::PropertyMap& Instance::EditProperties() {
    return m_pkOwner->EditDynamicProperties(Map::Properties::Types::Route);
}

} // namespace GameCore::Map::Route
