#include "GameCore/WorldBuilder/Mod/LocalizationPair.hpp"
#include "GameCore/WorldBuilder/Map/Manager.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/WorldBuilder/ChangedObjectEntry.hpp"
#include "MSVC2012.inl"
#include "GameCore/WorldBuilder/ValueChangeHandler.hpp"
#include "GameCore/WorldBuilder/ValueChangedEntry.hpp"
#include "GameCore/WorldBuilder/ValueEntry.hpp"
#include "GameCore/WorldBuilder/Manager.hpp"
#include "GameCore/WorldBuilder/Map/PlotFeatureHandler.inl"
#include "GameCore/Player/ComponentID.inl"
#include "Platform/Memory.hpp"
#include "au/GameCore/WorldBuilder/Map/Manager.cpp.h"

static const char* const mapManagerSource = "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/WorldBuilder_Map_Manager.cpp";

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d600a0
void Manager::Uninitialize() {
    ClearValueHandlers();
}

// Linux XP2 RVA 0x2d5ffc0
void Manager::ClearValueHandlers() {
    for (auto it = m_kValueHandlers.begin(); it != m_kValueHandlers.end(); ++it)
        delete it->second;
    m_kValueHandlers.clear();
}

} // namespace GameCore::WorldBuilder::Map

namespace GameCore::WorldBuilder::Map {



// Linux XP2 RVA 0x2d5ff30
void Manager::Initialize() {
    ClearValueHandlers();
    RegisterValueHandler(0x2f95b305u, new (Platform::GetMemBlockType(), mapManagerSource, 921, 51, 0) PlotFeatureHandler(&m_kChangedObjects));
}

// Linux XP2 RVA 0x2d60020
void Manager::RegisterValueHandler(uint uiType, PlotValueHandler* pkHandler) {
    const auto it = m_kValueHandlers.find(uiType);
    if (it != m_kValueHandlers.end()) {
        delete it->second;
        if (pkHandler) {
            it->second = pkHandler;
        } else {
            m_kValueHandlers.erase(it);
            return;
        }
    }
    if (pkHandler) m_kValueHandlers[uiType] = pkHandler;
}

// Linux XP2 RVA 0x2d60d10
Manager& Manager::GetInstance() { return WorldBuilder::Manager::GetInstance().GetMapManager(); }

// Linux XP2 RVA 0x2d60d20
void Manager::SetPlotValue(int iPlotIndex, GameCore::Map::Properties::Types ePropertyType, const char* pszName, Data::TypedVariant&& kValue) {
    ValueEntry entry;
    entry.SetName(pszName);
    entry.SetValue(std::move(kValue));
    SetPlotValue(iPlotIndex, ePropertyType, std::move(entry));
}

// Linux XP2 RVA 0x2d60da0
void Manager::SetPlotValue(int iPlotIndex, GameCore::Map::Properties::Types ePropertyType, ValueEntry&& kValue) {
    const GameCore::Player::ComponentID id(static_cast<GameCore::PlayerTypes>(-1), iPlotIndex, static_cast<GameCore::Player::ComponentID::Type>(78));
    if (PlotValueHandler* handler = FindValueHandler(static_cast<uint>(ePropertyType)))
        handler->Set(id, static_cast<uint>(ePropertyType), std::move(kValue));
}

// Linux XP2 RVA 0x2d60e00
PlotValueHandler* Manager::FindValueHandler(uint uiType) {
    const auto it = m_kValueHandlers.find(uiType);
    if (it != m_kValueHandlers.end()) return static_cast<PlotValueHandler*>(it->second);
    return nullptr;
}

} // namespace GameCore::WorldBuilder::Map

namespace GameCore::WorldBuilder::Map {
Manager::Manager() = default;
}

namespace GameCore::WorldBuilder::Map {
Manager::~Manager() = default;
}
