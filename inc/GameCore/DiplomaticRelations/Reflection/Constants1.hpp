#pragma once

#include "Libraries.hpp"

#include "GameCore/AllianceTypes.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"

namespace GameCore::DiplomaticRelations::Reflection {

struct Constants1 {
    GameCore::AllianceTypes m_eAlliance;
    int m_iLevel;
    ::String::Basic m_sAllEffectsText;
    ::String::Basic m_sSingleEffectsText;
};

} // namespace GameCore::DiplomaticRelations::Reflection
