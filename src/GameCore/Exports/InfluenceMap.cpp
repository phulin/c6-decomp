#include "GameCore/Exports/InfluenceMap.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/Cache/AI/InfluenceMap.hpp"
#include "GameCore/PlotCoord.hpp"
#include "au/GameCore/Exports/InfluenceMap.cpp.h"

namespace GameCore::Exports {


} // namespace GameCore::Exports

namespace GameCore::Exports {
InfluenceMap::~InfluenceMap() = default;
}

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c89860
int InfluenceMap::Find(int plot) const {
    if (m_pkInfluenceMap) return m_pkInfluenceMap->GetInfluence(plot);
    return m_pkCacheInfluenceMap->Find(plot);
}

// Linux XP2 RVA 0x2c89820
int InfluenceMap::Find(GameCore::PlotCoord plot) const {
    if (m_pkInfluenceMap) return m_pkInfluenceMap->GetInfluence(plot);
    return m_pkCacheInfluenceMap->Find(plot);
}

// Linux XP2 RVA 0x2c89760
int InfluenceMap::NumCells() const {
    if (m_pkInfluenceMap) return m_pkInfluenceMap->NumCells();
    return m_pkCacheInfluenceMap->NumCells();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c89750
void InfluenceMap::Destroy() {
    DecrementReference();
}

} // namespace GameCore::Exports
