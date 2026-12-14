#include "xp2/GameCore/Map/InstanceValues.hpp"

namespace xp2::GameCore::Map {

// XP2 pending 0x2a49220
InstanceValues::~InstanceValues() {
    /* XP2 assembly
    0x2a49220: push   rbx
    0x2a49221: mov    rbx,rdi
    0x2a49224: lea    rdi,[rbx+0x3b0]
    0x2a4922b: call   1e98e00 <GameCore::Map::CityContainer::~CityContainer()@plt>
    0x2a49230: lea    rdi,[rbx+0x3a0]
    0x2a49237: call   1efa340 <GameCore::Map::FeaturePlots::~FeaturePlots()@plt>
    0x2a4923c: lea    rdi,[rbx+0x388]
    0x2a49243: call   1e5a520 <GameCore::Map::CityPlots::~CityPlots()@plt>
    0x2a49248: lea    rdi,[rbx+0x368]
    0x2a4924f: call   1f4dce0 <eastl::vector<GameCore::Map::Continent::Instance, eastl::allocator>::~vector()@plt>
    0x2a49254: lea    rdi,[rbx+0x2a8]
    0x2a4925b: call   1e50500 <GameCore::Map::StartPositioner::~StartPositioner()@plt>
    0x2a49260: lea    rdi,[rbx+0x1c0]
    0x2a49267: call   1eb1fb0 <GameCore::Map::Region::Builder::~Builder()@plt>
    0x2a4926c: lea    rdi,[rbx+0x128]
    0x2a49273: call   1f22f30 <GameCore::Map::Region::Container::~Container()@plt>
    0x2a49278: lea    rdi,[rbx+0xc8]
    0x2a4927f: call   1e53c40 <GameCore::Map::Landmass::Container::~Container()@plt>
    0x2a49284: lea    rdi,[rbx+0xb0]
    0x2a4928b: call   1f44010 <GameCore::Map::Area::Builder::~Builder()@plt>
    0x2a49290: lea    rdi,[rbx+0x60]
    0x2a49294: call   1f7c520 <GameCore::Map::Area::Container::~Container()@plt>
    0x2a49299: mov    rdi,rbx
    0x2a4929c: pop    rbx
    0x2a4929d: jmp    1f9ee00 <GameCore::Map::Player::Visibility::Manager::~Manager()@plt>
    */
    xp2::unimplemented(0x2a49220);
}

} // namespace xp2::GameCore::Map
