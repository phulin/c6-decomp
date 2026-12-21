#include "GameCore/Map/Improvement/Instance.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantKeyedContainer.hpp"
#include "GameCore/Map/Plot/Instance.hpp"

namespace GameCore::Map::Improvement {

// Linux XP2 RVA 0x2421440
bool Instance::IsValid() const { return m_pkOwner != nullptr; }

// Linux XP2 RVA 0x2a3e750
GameCore::ImprovementTypes Instance::GetType() const { return m_pkOwner->GetImprovementType(); }

// Linux XP2 RVA 0x2a3e760
GameCore::PlayerTypes Instance::GetOwner() const { return m_pkOwner->GetImprovementOwner(); }

// Linux XP2 RVA 0x2a3e790
bool Instance::IsPillaged() const { return m_pkOwner->IsImprovementPillaged(); }

// Linux XP2 RVA 0x2bcae70
Instance::Instance(GameCore::Map::Plot::Instance * pkOwner)
    : m_pkOwner(pkOwner) {}

} // namespace GameCore::Map::Improvement

namespace GameCore::Map {

// Linux XP2 RVA 0x2a3e770
GameCore::Map::Improvement::IDType Improvement::Instance::GetID() const {
    return m_pkOwner->GetImprovementID();
}

// Linux XP2 RVA 0x2a3e7a0
bool Improvement::Instance::HasDirection(GameCore::DirectionTypes eDirection) const {
    const auto* value = GetProperties().FindVariant(0xf9fa9bc3u);
    return value && ((static_cast<uint>(*value) >> (static_cast<uint>(eDirection) & 31u)) & 1u) != 0;
}

// Linux XP2 RVA 0x2a3e7f0
uint Improvement::Instance::GetDirections() const {
    const auto* value = GetProperties().FindVariant(0xf9fa9bc3u);
    return value ? static_cast<uint>(*value) : 0;
}

// Linux XP2 RVA 0x2a3e820
void Improvement::Instance::SetDirection(GameCore::DirectionTypes eDirection, bool bExclusive) {
    if (eDirection != GameCore::DirectionTypes::NO_DIRECTION) {
        auto& properties = EditProperties();
        if (bExclusive) {
            properties.SetVariant(0xf9fa9bc3u, 1u << (static_cast<uint>(eDirection) & 31u));
        } else {
            properties.SetVariant(0xf9fa9bc3u, GetDirections() | (1u << (static_cast<uint>(eDirection) & 31u)));
        }
    } else if (bExclusive) {
        EditProperties().RemoveVariant(0xf9fa9bc3u);
    }
}

// Linux XP2 RVA 0x2a3e7d0
const GameCore::Map::Improvement::Instance::PropertyMap & Improvement::Instance::GetProperties() const {
    return m_pkOwner->GetDynamicProperties(Properties::Improvement);
}

// Linux XP2 RVA 0x2a3e8c0
GameCore::Map::Improvement::Instance::PropertyMap & Improvement::Instance::EditProperties() {
    return m_pkOwner->EditDynamicProperties(Properties::Improvement);
}

} // namespace GameCore::Map
