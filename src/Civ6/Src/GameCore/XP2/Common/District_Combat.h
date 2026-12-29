#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::District { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

namespace GameCore::District {

class Combat {
    GameCore::ParentPtr<GameCore::District::Instance> m_pkDistrict;
public:
    // XP2 declaration 0x291cb30
    void Initialize(GameCore::District::Instance * pkDistrict);
    // XP2 declaration 0x291cb60
    void Restore();
};

} // namespace GameCore::District
