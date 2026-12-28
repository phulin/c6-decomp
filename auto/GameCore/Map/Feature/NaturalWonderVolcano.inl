#pragma once
#include "GameCore/Map/Feature/NaturalWonderVolcano.hpp"
#include "AutoVariableString.hpp"
namespace GameCore::Map::Feature {
inline AutoVariableString NaturalWonderVolcano::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eNaturalWonderVolcano=%i", m_eNaturalWonderVolcano);
    return text;
}
}
