#pragma once
#include "GameCore/Player/Eras.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Game/Eras.hpp"
namespace GameCore::Player {
inline GameCore::EraTypes Eras::GetGameEra() const {
    return m_eGameEra.get();
}
}
namespace GameCore::Player {
inline void Eras::Reset() {
    m_eEra = EraTypes::NO_ERA;
}
}
