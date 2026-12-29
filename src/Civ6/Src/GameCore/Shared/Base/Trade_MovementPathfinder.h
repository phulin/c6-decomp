#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Pathfinder { class InitializationParameters; }
namespace GameCore::Trade { class Movement; }

#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Trade {

class MovementPathFinder : public GameCore::Pathfinder::Instance {
    friend class Movement;
protected:
    GameCore::PlayerTypes m_ePlayer;
    uint m_uiModifiers;
public:
    // XP2 declaration 0x26aeba0
    MovementPathFinder();
    // XP2 declaration 0x26aebd0
    // XP2 declaration 0x26aebe0
    virtual ~MovementPathFinder();
    // XP2 declaration 0x26aec00
    virtual void Initialize(const GameCore::Pathfinder::InitializationParameters & kParams);
    // XP2 declaration 0x26aec10
    virtual void Uninitialize();
};

inline MovementPathFinder::~MovementPathFinder() = default;
}
