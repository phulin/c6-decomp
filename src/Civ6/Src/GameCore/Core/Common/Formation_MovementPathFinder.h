#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Formation { class Instance; }
namespace GameCore::Formation { class Movement; }
namespace GameCore::Pathfinder { class InitializationParameters; }

#include "Civ6/Src/GameCore/Core/Common/Pathfinder_TwoLayer.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Formation {

class MovementPathFinder : public GameCore::Pathfinder::TwoLayer {
    friend class Movement;
protected:
    const GameCore::Formation::Instance * m_pkPathFormation;
    uint m_uiModifiers;
    int m_searchTurns;
    int m_searchMovesRemaining;
    uint m_searchOffset;
public:
    // XP2 declaration 0x294b910
    MovementPathFinder();
    // XP2 declaration 0x294b940
    // XP2 declaration 0x294b950
    virtual ~MovementPathFinder();
    // XP2 declaration 0x294b970
    virtual void Initialize(const GameCore::Pathfinder::InitializationParameters & kParams);
    // XP2 declaration 0x294b980
    virtual void Uninitialize();
};

inline MovementPathFinder::~MovementPathFinder() = default;
}
