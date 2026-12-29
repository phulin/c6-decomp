#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::GameReligion {

using BeliefList = eastl::vector<GameCore::BeliefTypes, eastl::allocator>;

} // namespace GameCore::GameReligion

#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore::GameReligion::Reflection {

struct ReligionEntry1 {
    GameCore::ReligionTypes m_eReligion;
    GameCore::PlayerTypes m_eFounder;
    int m_iTurnFounded;
    ::String::Basic m_szCustomName;
    GameCore::GameReligion::BeliefList m_Beliefs;
};

} // namespace GameCore::GameReligion::Reflection
