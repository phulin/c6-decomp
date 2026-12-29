#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/XP2/Common/Player_Operations_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerOperations.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore::Player::Operations {

struct HandlerEntry {
    GameCore::Player::Operations::Types::TypeHash m_uiID;
    ::String::BasicA m_szID;
    GameCore::Player::Operations::CreateHandlerFunc m_kCreator;
};

} // namespace GameCore::Player::Operations
