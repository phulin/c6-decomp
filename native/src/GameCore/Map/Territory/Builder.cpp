#include "GameCore/Map/Territory/Builder.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Territory/Container.hpp"
#include "GameCore/Map/Territory/Instance.hpp"
#include "GameCore/Pathfinder/Instance.hpp"
#include "GameCore/Pathfinder/WorkingNode.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "Platform/Memory.hpp"

// Linux XP2 RVA 0x2d1a900
void GameCore::Map::Territory::Builder::Reset() {
}

namespace GameCore::Map::Territory {

// Linux XP2 RVA 0x2d1a3b0
GameCore::Map::Territory::Builder * Builder::CreateComponent(GameCore::Map::IInstance * owner) {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/MapGen/Territory_Builder.cpp",
        29, 0x33, 0) Builder(owner);
}

// Linux XP2 RVA 0x2d1a430
Builder::Builder(GameCore::Map::IInstance * owner)
    : IInstance(owner), m_pkTerritoryFinder(nullptr) {}

// Linux XP2 RVA 0x2d1a910
void Builder::Recalculate() {
    Container::Edit(EditParent()).Reset();
    Calculate();
}

} // namespace GameCore::Map::Territory

namespace GameCore::Map {

// Linux XP2 RVA 0x2d1a8f0
void Territory::Builder::Uninitialize() {
    m_MapGenerationCompleteSignal.Unsubscribe();
}

} // namespace GameCore::Map

#include "GameCore/Map/Functions.hpp"

namespace GameCore::Map {

// Linux XP2 RVA 0x2d1a280
const GameCore::Map::Territory::Builder & Territory::Builder::Get() {
    return *static_cast<const Territory::Builder*>(Map::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2d1a2a0
const GameCore::Map::Territory::Builder & Territory::Builder::Get(const GameCore::Map::IInstance * pkParent) {
    return *static_cast<const Territory::Builder*>(pkParent->GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2d1a2c0
const GameCore::Map::Territory::Builder & Territory::Builder::Get(const GameCore::Map::IInstance & kParent) {
    return *static_cast<const Territory::Builder*>(kParent.GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2d1a2e0
GameCore::Map::Territory::Builder & Territory::Builder::Edit() {
    return *static_cast<Territory::Builder*>(Map::EditInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2d1a300
GameCore::Map::Territory::Builder & Territory::Builder::Edit(GameCore::Map::IInstance * pkParent) {
    return *static_cast<Territory::Builder*>(pkParent->EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2d1a320
GameCore::Map::Territory::Builder & Territory::Builder::Edit(GameCore::Map::IInstance & kParent) {
    return *static_cast<Territory::Builder*>(kParent.EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2d1bf00
const GameCore::Map::Instance & Territory::Builder::GetParent() const {
    return *static_cast<Map::Instance*>(m_pkParent);
}

// Linux XP2 RVA 0x2d1bf30
GameCore::Map::Instance & Territory::Builder::EditParent() {
    return *static_cast<Map::Instance*>(m_pkParent);
}

} // namespace GameCore::Map
