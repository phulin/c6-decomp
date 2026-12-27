#include "GameCore/Unit/Sight/PlotEntry.hpp"
#include "AutoVariableString.hpp"
#include "FixedPointT.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Sight/Manager.hpp"
#include "au/GameCore/Unit/Sight/PlotEntry.cpp.h"

namespace GameCore::Unit::Sight {

// Linux XP2 RVA 0x2c38670
PlotEntry::PlotEntry() = default;

// Linux XP2 RVA 0x2c482c0
PlotEntry::PlotEntry(uint uiIndex, int iRing) : m_uiIndex(uiIndex), m_iRing(iRing) {}

// Linux XP2 RVA 0x2c45990
AutoVariableString PlotEntry::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("Plot %d, ring %d", m_uiIndex, m_iRing);
    return text;
}

} // namespace GameCore::Unit::Sight

// Linux XP2 RVA 0x2c45940
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::Sight::PlotEntry & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
