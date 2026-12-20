#include "GameCore/Map/Instance.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Map/Terrain/CoastalLowlandDataHandler.hpp"

namespace GameCore::Map {

// Linux XP2 RVA 0x2df22f0
Terrain::CoastalLowlandDataHandler::CoastalLowlandDataHandler(GameCore::Map::IInstance * pkParent, FAutoArchive & kParentArchive) : CoastalLowlandDataModel(pkParent, kParentArchive) {}

// Linux XP2 RVA 0x2df2660
GameCore::Map::Terrain::CoastalLowlandList & Terrain::CoastalLowlandDataHandler::EditList() {
    return m_aCoastalLowlands.edit();
}

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2df1f50
const GameCore::Map::Terrain::CoastalLowlandDataHandler::HandlerParentType & Terrain::CoastalLowlandDataHandler::GetParent() const {
    return *static_cast<HandlerParentType*>(m_pkParent);
}

// Linux XP2 RVA 0x2df1f70
GameCore::Map::Terrain::CoastalLowlandDataHandler::HandlerParentType & Terrain::CoastalLowlandDataHandler::EditParent() {
    return *static_cast<HandlerParentType*>(m_pkParent);
}

} // namespace GameCore::Map
