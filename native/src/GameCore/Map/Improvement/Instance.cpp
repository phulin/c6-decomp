#include "GameCore/Map/Improvement/Instance.hpp"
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

// Linux XP2 RVA 0x2a3e7d0
const GameCore::Map::Improvement::Instance::PropertyMap & Improvement::Instance::GetProperties() const {
    return m_pkOwner->GetDynamicProperties(Properties::Improvement);
}

// Linux XP2 RVA 0x2a3e8c0
GameCore::Map::Improvement::Instance::PropertyMap & Improvement::Instance::EditProperties() {
    return m_pkOwner->EditDynamicProperties(Properties::Improvement);
}

} // namespace GameCore::Map
