#pragma once

#include "Libraries.hpp"

#include "GameCore/BeliefTypes.hpp"
#include "GameCore/GameReligion/BeliefList.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/ReligionTypes.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"

namespace GameCore::GameReligion::Reflection {

struct ReligionEntry1 {
    GameCore::ReligionTypes m_eReligion;
    GameCore::PlayerTypes m_eFounder;
    int m_iTurnFounded;
    ::String::Basic m_szCustomName;
    GameCore::GameReligion::BeliefList m_Beliefs;
};

} // namespace GameCore::GameReligion::Reflection
