#pragma once
#include "GameCore/Map/Feature/Volcano.hpp"
#include "AutoVariableString.hpp"
namespace GameCore::Map {
inline bool Feature::Volcano::IsActive() const {
    return m_iTurnActive > 0;
}
}
namespace GameCore::Map::Feature {
inline AutoVariableString Volcano::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eVolcano=%i, m_iPlotIndex=%i, m_uiDiscoveringCivHash=%i , m_iTurnActive=%i, m_szCustomName=%i",
        m_eVolcano, m_iPlotIndex, m_uiDiscoveringCivHash, m_iTurnActive, m_szCustomName.c_str());
    return text;
}
}
