#include "GameCore/Map/Terrain/Manager.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Map/Feature/Volcano.hpp"
#include "GameCore/Map/Generator.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Reflection/CoastalLowLand1.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Map/Terrain/CoastalLowlandDataModel.hpp"
#include "GameCore/Map/Territory/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/XP2/Map/Instance.hpp"
#include "RecycledIDContainer.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2df0110
void GameCore::Map::Terrain::Manager::Uninitialize() {
}

namespace GameCore::Map::Terrain {

// Linux XP2 RVA 0x21d5420
const GameCore::Map::Terrain::CoastalLowlandDataModel & Manager::GetCoastalLowlands() const {
    return m_kCoastalLowlandData;
}

// Linux XP2 RVA 0x285fb80
bool Manager::IsFlooded(int plot) const {
    return GetCoastalLowlands().IsFlooded(plot);
}

// Linux XP2 RVA 0x285fc60
GameCore::Map::Terrain::CoastalLowlandDataHandler & Manager::EditCoastalLowlands() {
    return m_kCoastalLowlandData;
}

// Linux XP2 RVA 0x2861e60
GameCore::CoastalLowlandTypes Manager::GetCoastalLowlandType(int plot) const {
    return GetCoastalLowlands().GetCoastalLowlandType(plot);
}

// Linux XP2 RVA 0x2861e80
bool Manager::IsSubmerged(int plot) const {
    return GetCoastalLowlands().IsSubmerged(plot);
}

// Linux XP2 RVA 0x2dedb50
GameCore::Map::Terrain::Manager * Manager::CreateComponent(GameCore::Map::IInstance * parent) {
    return new Manager(parent);
}

// Linux XP2 RVA 0x2df0120
void Manager::Reset() {
    m_aDeserts.edit().clear();
    m_aMountainRanges.edit().clear();
    m_aNamedLakes.edit().clear();
    m_aNamedOceans.edit().clear();
    m_aNamedSeas.edit().clear();
}

} // namespace GameCore::Map::Terrain
