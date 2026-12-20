#include "GameCore/Player/HeroDiscoverySourceData.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x24245a0
HeroDiscoverySourceData::HeroDiscoverySourceData() : eSource(HeroDiscoverySources(0)), iSourceID(-1) {
}

HeroDiscoverySourceData::HeroDiscoverySourceData(int source, int id) : HeroDiscoverySourceData() {
    eSource = HeroDiscoverySources(source);
    iSourceID = id;
}

// Linux XP2 RVA 0x24245c0
HeroDiscoverySourceData::~HeroDiscoverySourceData() = default;

} // namespace GameCore::Player
