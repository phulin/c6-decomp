#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameEras.parts/GameEras.auto.inl"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.parts/ICvUnknown.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IGameEras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameEras.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c88280
int GameEras::GetPlayerCurrentScore(GameCore::PlayerTypes ePlayer) const {
    return m_Eras.GetPlayerCurrentScore(ePlayer);
}

// Linux XP2 RVA 0x2c882a0
bool GameEras::HasDarkAge(GameCore::PlayerTypes ePlayer) const {
    return m_Eras.HasDarkAge(ePlayer);
}

// Linux XP2 RVA 0x2c88290
bool GameEras::HasGoldenAge(GameCore::PlayerTypes ePlayer) const {
    return m_Eras.HasGoldenAge(ePlayer);
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c88270
void GameEras::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c88210
void * GameEras::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == GameCore::Interfaces::ICvUnknown::GetInterfaceId() || guidInterface == GameCore::Interfaces::IGameEras1::GetInterfaceId()) {
        IncrementReference();
        return this;
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c882d0
unsigned int GameEras::IncrementReference() {
    m_uiRefCount = m_uiRefCount + 1;
    return m_uiRefCount + 1;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c881e0
GameEras::GameEras(const GameCore::Game::Eras & eras) : m_Eras(eras) {
    m_uiRefCount = 1;
#ifndef _MSC_VER
    const_cast<GameCore::Game::Eras &>(m_Eras) = eras;
#endif
}

} // namespace GameCore::Exports
