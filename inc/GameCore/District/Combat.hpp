#pragma once

#include "Libraries.hpp"

namespace GameCore::District { class Instance; }

#include "GameCore/ParentPtr.hpp"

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
