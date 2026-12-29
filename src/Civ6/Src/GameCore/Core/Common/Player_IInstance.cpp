#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Player_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/AI_PlayerComponent.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/LinearBlock.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b1c650
const GameCore::Player::Component::IInstance * IInstance::GetComponentByIndex(uint index) const {
    return index < static_cast<uint>(m_kComponents.size()) ? m_kComponents[index].get() : nullptr;
}

// Linux XP2 RVA 0x2b1c670
GameCore::Player::Component::IInstance * IInstance::EditComponentByIndex(uint index) {
    return index < static_cast<uint>(m_kComponents.size()) ? m_kComponents[index].get() : nullptr;
}

// Linux XP2 RVA 0x2b1c690
uint IInstance::GetComponentCount() const { return static_cast<unsigned int>(m_kComponents.size()); }

// Linux XP2 RVA 0x2b1c6a0
void IInstance::AddComponent(GameCore::Player::Component::IInstance * entry) {
    m_kComponents.push_back(std::unique_ptr<Component::IInstance>(entry));
}

// Linux XP2 RVA 0x2b1c720
const GameCore::AI::PlayerComponent * IInstance::GetAIComponentByIndex(uint index) const {
    return index < static_cast<uint>(m_kAIComponents.size()) ? m_kAIComponents[index].get() : nullptr;
}

// Linux XP2 RVA 0x2b1c740
GameCore::AI::PlayerComponent * IInstance::EditAIComponentByIndex(uint index) {
    return index < static_cast<uint>(m_kAIComponents.size()) ? m_kAIComponents[index].get() : nullptr;
}

// Linux XP2 RVA 0x2b1c760
uint IInstance::GetAIComponentCount() const { return static_cast<unsigned int>(m_kAIComponents.size()); }

// Linux XP2 RVA 0x2b1c770
void IInstance::AddComponent(GameCore::AI::PlayerComponent * entry) {
    m_kAIComponents.push_back(std::unique_ptr<AI::PlayerComponent>(entry));
}

} // namespace GameCore::Player

namespace GameCore::Player {
IInstance::IInstance() = default;
}

namespace GameCore::Player {
IInstance::~IInstance() = default;
}
