#include "GameCore/Map/Improvement/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"

namespace GameCore::Map::Improvement {

namespace {
constexpr auto directions = static_cast<Data::VariantKey>(Properties::Types::Directions);
}

// Linux XP2 RVA 0x2bcae70
Instance::Instance(Plot::Instance* pkOwner) : m_pkOwner(pkOwner) {}

// Linux XP2 RVA 0x2421440
bool Instance::IsValid() const { return m_pkOwner != nullptr; }

// Linux XP2 RVA 0x2a3e750
ImprovementTypes Instance::GetType() const { return m_pkOwner->GetImprovementType(); }

// Linux XP2 RVA 0x2a3e760
PlayerTypes Instance::GetOwner() const { return m_pkOwner->GetImprovementOwner(); }

// Linux XP2 RVA 0x2a3e770
IDType Instance::GetID() const { return m_pkOwner->GetImprovementID(); }

// Linux XP2 RVA 0x2a3e790
bool Instance::IsPillaged() const { return m_pkOwner->IsImprovementPillaged(); }

// Linux XP2 RVA 0x2a3e7a0
bool Instance::HasDirection(DirectionTypes eDirection) const {
    const auto* value = GetProperties().FindVariant(directions);
    return value && (value->AsUnsigned() & (1u << (unsigned(eDirection) & 31)));
}

// Linux XP2 RVA 0x2a3e7d0
const Instance::PropertyMap& Instance::GetProperties() const {
    return m_pkOwner->GetDynamicProperties(Map::Properties::Types::Improvement);
}

// Linux XP2 RVA 0x2a3e7f0
unsigned Instance::GetDirections() const {
    const auto* value = GetProperties().FindVariant(directions);
    return value ? value->AsUnsigned() : 0;
}

// Linux XP2 RVA 0x2a3e8c0
Instance::PropertyMap& Instance::EditProperties() {
    return m_pkOwner->EditDynamicProperties(Map::Properties::Types::Improvement);
}

} // namespace GameCore::Map::Improvement
