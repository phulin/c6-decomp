#include "GameCore/Player/IInstance.hpp"

#include <utility>

namespace GameCore::Player {

// Linux XP2 RVA 0x2b1c5e0
IInstance::IInstance() = default;

// Linux XP2 RVA 0x2b1c600
// Linux XP2 RVA 0x2b1c630
IInstance::~IInstance() { Clear(); }

// Release the two arrays in XP2 order, including reverse element destruction
// within each array. Reused simulator slots remain constructed after release.
void IInstance::Clear() {
    while (!m_kAIComponents.empty()) m_kAIComponents.pop_back();
    while (!m_kComponents.empty()) m_kComponents.pop_back();
}

IInstance& IInstance::operator=(IInstance&& source) noexcept {
    if (this != &source) {
        Clear();
        m_kComponents = std::move(source.m_kComponents);
        m_kAIComponents = std::move(source.m_kAIComponents);
    }
    return *this;
}

// Linux XP2 RVA 0x2b1c650
const Component::IInstance* IInstance::GetComponentByIndex(unsigned int index) const {
    return index < m_kComponents.size() ? m_kComponents[index].get() : nullptr;
}

// Linux XP2 RVA 0x2b1c670
Component::IInstance* IInstance::EditComponentByIndex(unsigned int index) {
    return index < m_kComponents.size() ? m_kComponents[index].get() : nullptr;
}

// Linux XP2 RVA 0x2b1c690
unsigned int IInstance::GetComponentCount() const { return static_cast<unsigned int>(m_kComponents.size()); }

// Linux XP2 RVA 0x2b1c6a0
void IInstance::AddComponent(Component::IInstance* entry) {
    m_kComponents.push_back(std::unique_ptr<Component::IInstance>(entry));
}

// Linux XP2 RVA 0x2b1c720
const AI::PlayerComponent* IInstance::GetAIComponentByIndex(unsigned int index) const {
    return index < m_kAIComponents.size() ? m_kAIComponents[index].get() : nullptr;
}

// Linux XP2 RVA 0x2b1c740
AI::PlayerComponent* IInstance::EditAIComponentByIndex(unsigned int index) {
    return index < m_kAIComponents.size() ? m_kAIComponents[index].get() : nullptr;
}

// Linux XP2 RVA 0x2b1c760
unsigned int IInstance::GetAIComponentCount() const { return static_cast<unsigned int>(m_kAIComponents.size()); }

// Linux XP2 RVA 0x2b1c770
void IInstance::AddComponent(AI::PlayerComponent* entry) {
    m_kAIComponents.push_back(std::unique_ptr<AI::PlayerComponent>(entry));
}

} // namespace GameCore::Player
