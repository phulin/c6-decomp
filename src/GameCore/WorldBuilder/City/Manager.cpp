#include "GameCore/WorldBuilder/Mod/LocalizationPair.hpp"
#include "GameCore/WorldBuilder/City/Manager.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Requirements/Results.hpp"
#include "GameCore/WorldBuilder/ChangedObjectEntry.hpp"
#include "MSVC2012.inl"
#include "GameCore/WorldBuilder/ValueChangeHandler.hpp"
#include "GameCore/WorldBuilder/ValueChangedEntry.hpp"
#include "GameCore/WorldBuilder/ValueEntry.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/WorldBuilder/City/PopulationHandler.inl"
#include "GameCore/WorldBuilder/District/PillagedHandler.inl"
#include "GameCore/WorldBuilder/Manager.hpp"
#include "GameCore/WorldBuilder/ValueEntry.inl"
#include "Platform/Memory.hpp"
#include "au/GameCore/WorldBuilder/City/Manager.cpp.h"

static const char* const source = "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/WorldBuilder_City_Manager.cpp";

namespace GameCore::WorldBuilder::City {

// Linux XP2 RVA 0x2d595e0
Manager::~Manager() {
    Uninitialize();
}

// Linux XP2 RVA 0x2d59640
void Manager::Uninitialize() {
    ClearValueHandlers();
    m_kChangedObjects.Clear();
}

// Linux XP2 RVA 0x2d59750
void Manager::ClearValueHandlers() {
    for (auto it = m_kCityValueHandlers.begin(); it != m_kCityValueHandlers.end(); ++it)
        delete it->second;
    for (auto it = m_kDistrictValueHandlers.begin(); it != m_kDistrictValueHandlers.end(); ++it)
        delete it->second;
    m_kCityValueHandlers.clear();
    m_kDistrictValueHandlers.clear();
}

} // namespace GameCore::WorldBuilder::City

namespace GameCore::WorldBuilder::City {


// Linux XP2 RVA 0x2d59660
void Manager::Initialize() {
    ClearValueHandlers();
    RegisterValueHandler(GameCore::Player::ComponentID::Type(2), 0x4eb5c27u, new (Platform::GetMemBlockType(), source, 698, 51, 0) PopulationHandler(&m_kChangedObjects));
    RegisterValueHandler(GameCore::Player::ComponentID::Type(3), 0x6e76f86bu, new (Platform::GetMemBlockType(), source, 699, 51, 0) District::PillagedHandler(&m_kChangedObjects));
}

// Linux XP2 RVA 0x2d597f0
void Manager::RegisterValueHandler(GameCore::Player::ComponentID::Type eComponentType, uint uiType, ValueChangeHandler* pkHandler) {
    ValueHandlerMap* handlers = GetValueHandlerMap(eComponentType);
    if (!handlers) return;
    const auto it = handlers->find(uiType);
    if (it != handlers->end()) {
        delete it->second;
        if (pkHandler) {
            it->second = pkHandler;
        } else {
            handlers->erase(it);
            return;
        }
    }
    if (pkHandler) (*handlers)[uiType] = pkHandler;
}

// Linux XP2 RVA 0x2d59ba0
void Manager::SetCityValue(const GameCore::Player::CityID& kCity, uint uiType, const char* pszName, Data::TypedVariant&& kValue) {
    ValueEntry entry;
    entry.SetName(pszName);
    entry.SetValue(std::move(kValue));
    SetCityValue(kCity, uiType, std::move(entry));
}

// Linux XP2 RVA 0x2d59c20
void Manager::SetCityValue(const GameCore::Player::CityID& kCity, uint uiType, ValueEntry&& kValue) {
    if (GameCore::City::CManager::EditCity(kCity)) {
        if (ValueChangeHandler* handler = FindValueHandler(GameCore::Player::ComponentID::Type(2), uiType))
            handler->Set(kCity, uiType, std::move(kValue));
    }
}

// Linux XP2 RVA 0x2d59c80
ValueChangeHandler* Manager::FindValueHandler(GameCore::Player::ComponentID::Type eComponentType, uint uiType) {
    if (ValueHandlerMap* handlers = GetValueHandlerMap(eComponentType)) {
        const auto it = handlers->find(uiType);
        if (it != handlers->end()) return it->second;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2d5a450
Manager::ValueHandlerMap* Manager::GetValueHandlerMap(GameCore::Player::ComponentID::Type eComponentType) {
    switch (static_cast<int>(eComponentType)) {
    case 2: return &m_kCityValueHandlers;
    case 3: return &m_kDistrictValueHandlers;
    default: return nullptr;
    }
}

// Linux XP2 RVA 0x2d5a470
Manager& Manager::GetInstance() { return WorldBuilder::Manager::GetInstance().GetCityManager(); }

} // namespace GameCore::WorldBuilder::City

namespace GameCore::WorldBuilder::City {
Manager::Manager() = default;
}
