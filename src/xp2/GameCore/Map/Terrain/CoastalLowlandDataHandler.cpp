#include "xp2/GameCore/Map/Terrain/CoastalLowlandDataHandler.hpp"
#include "xp2/GameCore/Player/CityID.hpp"

namespace xp2::GameCore::Map::Terrain {

// XP2 pending 0x2defe80
void CoastalLowlandDataHandler::ClearCoastalFlooding(const GameCore::Player::CityID kCityID) {
    /* XP2 assembly
    0x2defe80: push   rax
    0x2defe81: mov    rdi,rsi
    0x2defe84: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2defe89: mov    rsi,rax
    0x2defe8c: pop    rax
    0x2defe8d: jmp    1f676b0 <GameCore::Map::Terrain::CoastalLowlandDataHandler::ClearCoastalFlooding(GameCore::City::Instance const*)@plt>
    */
    xp2::unimplemented(0x2defe80);
}

// XP2 pending 0x2df22f0
CoastalLowlandDataHandler::CoastalLowlandDataHandler(GameCore::Map::IInstance * pkParent, xp2::Type<"FAutoArchive"> & kParentArchive) {
    /* XP2 assembly
    0x2df22f0: jmp    1fa6e30 <GameCore::Map::Terrain::CoastalLowlandDataModel::CoastalLowlandDataModel(GameCore::Map::IInstance*, FAutoArchive&)@plt>
    */
    xp2::unimplemented(0x2df22f0);
}

} // namespace xp2::GameCore::Map::Terrain
