#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore::DiplomaticRelations::Reflection {

struct Constants1 {
    GameCore::AllianceTypes m_eAlliance;
    int m_iLevel;
    ::String::Basic m_sAllEffectsText;
    ::String::Basic m_sSingleEffectsText;
};

} // namespace GameCore::DiplomaticRelations::Reflection

namespace GameCore::DiplomaticRelations::Reflection {

struct GameSpeed_Constants1 {
    int m_iMin_War_or_Peace;
    int m_iDenounce;
};

} // namespace GameCore::DiplomaticRelations::Reflection
