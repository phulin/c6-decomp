#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "CivTech/Libs/Platform/Windows/Platform_Math.parts/Math.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerGovernors.parts/PlayerGovernors.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.parts/ICvUnknown.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerGovernors.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerGovernors.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8f740
void PlayerGovernors::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c8f6e0
void * PlayerGovernors::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == GameCore::Interfaces::ICvUnknown::GetInterfaceId() || guidInterface == GameCore::Interfaces::IPlayerGovernors1::GetInterfaceId()) {
        IncrementReference();
        return this;
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8f9e0
unsigned int PlayerGovernors::IncrementReference() {
    m_uiRefCount = m_uiRefCount + 1;
    return m_uiRefCount + 1;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

PlayerGovernors::PlayerGovernors(const GameCore::Player::Governors & governors) : m_uiRefCount(1), m_Governors(governors) {}

int PlayerGovernors::GetMinGovernorPromotionsEarned() const {
    int value = 0;
    for (const auto & governor : m_Governors) {
        if (governor.IsEstablished()) {
            const int titles = governor.GetNumTitles();
            value = value == 0 ? titles : Platform::Min(titles, value);
        }
    }
    return value;
}

int PlayerGovernors::GetMaxGovernorPromotionsEarned() const {
    int value = 0;
    for (const auto & governor : m_Governors) {
        if (governor.IsEstablished()) {
            const int titles = governor.GetNumTitles();
            value = value == 0 ? titles : Platform::Max(titles, value);
        }
    }
    return value;
}

float PlayerGovernors::GetAverageGovernorPromotionsEarned() const {
    int total = 0;
    float count = 0.0f;
    for (const auto & governor : m_Governors) {
        if (governor.IsEstablished()) {
            total += governor.GetNumTitles();
            count += 1.0f;
        }
    }
    if (count == 0.0f) return 0.0f;
    return total / count;
}

} // namespace GameCore::Exports
