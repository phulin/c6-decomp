#pragma once
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Map::Feature {
inline AutoVariableString NaturalWonderVolcano::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eNaturalWonderVolcano=%i", m_eNaturalWonderVolcano);
    return text;
}
}
