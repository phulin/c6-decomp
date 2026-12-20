#include "GameCore/Map/Territory/Container.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Map/Feature/Volcano.hpp"
#include "GameCore/Map/Generator.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Map/Territory/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/PlotCoord.hpp"
#include "RecycledIDContainer.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::Map::Territory {

// Linux XP2 RVA 0x2d1e300
GameCore::Map::Territory::Container * Container::CreateComponent(GameCore::Map::IInstance * owner) {
    return new Container(owner);
}

// Linux XP2 RVA 0x2d1e380
Container::Container(GameCore::Map::IInstance * owner)
    : IInstance(owner) {}

} // namespace GameCore::Map::Territory

namespace GameCore::Map::Territory {

// Linux XP2 RVA 0x2d1e3e0
// Linux XP2 RVA 0x2d1e410
Container::~Container() = default;

} // namespace GameCore::Map::Territory

namespace GameCore::Map {

// Linux XP2 RVA 0x2ccef60
int Territory::Container::GetCount() const {
    return m_kTerritories.Size();
}

// Linux XP2 RVA 0x2d1e5c0
const GameCore::Map::Territory::Instance * Territory::Container::Get(GameCore::Map::Territory::IDType iID) const {
    return m_kTerritories.Find(iID);
}

// Linux XP2 RVA 0x2d1e5d0
GameCore::Map::Territory::Instance * Territory::Container::Get(GameCore::Map::Territory::IDType iID) {
    return m_kTerritories.Find(iID);
}

// Linux XP2 RVA 0x2d1e610
void Territory::Container::Remove(GameCore::Map::Territory::IDType iID) {
    m_kTerritories.Remove(iID);
}

} // namespace GameCore::Map

#include "GameCore/Map/Functions.hpp"

namespace GameCore::Map {

// Linux XP2 RVA 0x2d1e1d0
const GameCore::Map::Territory::Container & Territory::Container::Get() {
    return *static_cast<const Territory::Container*>(Map::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2d1e1f0
const GameCore::Map::Territory::Container & Territory::Container::Get(const GameCore::Map::IInstance * pkParent) {
    return *static_cast<const Territory::Container*>(pkParent->GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2d1e210
const GameCore::Map::Territory::Container & Territory::Container::Get(const GameCore::Map::IInstance & kParent) {
    return *static_cast<const Territory::Container*>(kParent.GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2d1e230
GameCore::Map::Territory::Container & Territory::Container::Edit() {
    return *static_cast<Territory::Container*>(Map::EditInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2d1e250
GameCore::Map::Territory::Container & Territory::Container::Edit(GameCore::Map::IInstance * pkParent) {
    return *static_cast<Territory::Container*>(pkParent->EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2d1e270
GameCore::Map::Territory::Container & Territory::Container::Edit(GameCore::Map::IInstance & kParent) {
    return *static_cast<Territory::Container*>(kParent.EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2d1fee0
const GameCore::Map::Instance & Territory::Container::GetParent() const {
    return *static_cast<Map::Instance*>(m_pkParent);
}

// Linux XP2 RVA 0x2d1e620
const GameCore::Map::Territory::Instance * Territory::Container::First(int * pIterIdx, bool bRev) const {
    return bRev ? m_kTerritories.EndIndex(pIterIdx) : m_kTerritories.BeginIndex(pIterIdx);
}

// Linux XP2 RVA 0x2d1e640
GameCore::Map::Territory::Instance * Territory::Container::First(int * pIterIdx, bool bRev) {
    return bRev ? m_kTerritories.EndIndex(pIterIdx) : m_kTerritories.BeginIndex(pIterIdx);
}

// Linux XP2 RVA 0x2d1e660
const GameCore::Map::Territory::Instance * Territory::Container::Next(int * pIterIdx, bool bRev) const {
    return bRev ? m_kTerritories.PrevIndex(pIterIdx) : m_kTerritories.NextIndex(pIterIdx);
}

// Linux XP2 RVA 0x2d1e680
GameCore::Map::Territory::Instance * Territory::Container::Next(int * pIterIdx, bool bRev) {
    return bRev ? m_kTerritories.PrevIndex(pIterIdx) : m_kTerritories.NextIndex(pIterIdx);
}

} // namespace GameCore::Map
