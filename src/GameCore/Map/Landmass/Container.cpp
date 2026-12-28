#include "GameCore/Map/Landmass/Instance.inl"
#include "GameCore/Map/Landmass/Instance.hpp"
#include "RecycledIDContainer.inl"
#include "ASL/StdLib/Sort.inl"
#include "GameCore/Map/Landmass/Container.inl"
#include "au/GameCore/Map/Landmass/Container.cpp.h"

namespace GameCore::Map {



// Linux XP2 RVA 0x2ceee10
const GameCore::Map::Landmass::Instance * Landmass::Container::Get(int iID) const {
    return m_kLandmasses.Find(iID);
}





// Linux XP2 RVA 0x2ceeef0
void Landmass::Container::Clear() {
    m_kLandmasses.Clear();
}

} // namespace GameCore::Map

namespace GameCore::Map {









} // namespace GameCore::Map

namespace GameCore::Map::Landmass {

// Linux XP2 RVA 0x2ceeb90
Container::Container(Map::Instance* parent) : m_pkParent(parent) {
    m_kLandmasses.Reserve(16);
}



// Linux XP2 RVA 0x2ceee30
GameCore::Map::Landmass::Instance * Container::Add() {
    Instance* entry = nullptr;
    const auto id = m_kLandmasses.Add(&entry);
    entry->SetID(id);
    return entry;
}

} // namespace GameCore::Map::Landmass
