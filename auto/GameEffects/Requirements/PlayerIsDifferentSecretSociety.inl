#pragma once
#include "GameEffects/Requirements/PlayerIsDifferentSecretSociety.hpp"
namespace GameEffects::Requirements {
inline PlayerIsDifferentSecretSociety::~PlayerIsDifferentSecretSociety() {
    m_OnPlayerDiscoveredSecretSocietyHandle.Unsubscribe();
    m_OnPlayerJoinedSecretSocietyHandle.Unsubscribe();
    m_OnPlayerLeftSecretSocietyHandle.Unsubscribe();
}
}
