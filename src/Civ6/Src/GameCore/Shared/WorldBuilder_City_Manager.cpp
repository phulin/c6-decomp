#include "Civ6/Src/GameCore/XP2/Common/City_InitializationParameters.parts/InitializationParameters.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_InitializationParameters.h"
#include "Reconstruction/inc/GameCore/City/Functions.hpp"
#include "Reconstruction/inc/Platform/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_City_Manager.h"
#include "Reconstruction/inc/GameCore/WorldBuilder/City/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueEntry.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Instance.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Requirement_Results.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Reconstruction/src/MSVC2012.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_City_Values.parts/PopulationHandler.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_District_Values.parts/PillagedHandler.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueEntry.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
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

// Linux XP2 RVA 0x2d5a470
Manager& Manager::GetInstance() { return WorldBuilder::Manager::GetInstance().GetCityManager(); }

} // namespace GameCore::WorldBuilder::City

namespace GameCore::WorldBuilder::City {
Manager::Manager() = default;
}

namespace GameCore::WorldBuilder::City {

// Linux XP2 RVA 0x2d59870
GameCore::Player::CityID Manager::Create(GameCore::PlayerTypes eOwner, const GameCore::PlotCoord & kLocation) {
    auto& instance = GameCore::Player::Manager::GetInstance();
    if (instance.IsValid(eOwner)) {
        auto& cities = instance.GetPlayer(eOwner).EditCities();
        GameCore::City::InitializationParameters initializationParameters;
        initializationParameters.m_bOriginalCapital = cities.GetCount() == 0 && !cities.GetOriginalCapitalCity();
        auto* create = cities.Create(initializationParameters, kLocation.x, kLocation.y, nullptr);
        if (create) {
            auto* commandCreate = new (Platform::GetMemBlockType(), "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/WorldBuilder_City_Manager.cpp", 724, 51, 0) GameCore::WorldBuilder::City::CommandCreate(create);
            auto& instance2 = GameCore::WorldBuilder::Command::Manager::GetInstance();
            instance2.Add(commandCreate);
            return create->GetComponentID();
        }
        return GameCore::Player::CityID();
    }
    return GameCore::Player::CityID();
}

// Linux XP2 RVA 0x2d599c0
void Manager::Remove(const GameCore::Player::CityID & kCity) {
    if (kCity.IsValid()) {
        auto* city = GameCore::City::CManager::EditCity(kCity);
        if (city) {
            auto* commandRemove = new (Platform::GetMemBlockType(), "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/WorldBuilder_City_Manager.cpp", 742, 51, 0) GameCore::WorldBuilder::City::CommandRemove(city);
            GameCore::WorldBuilder::Command::Manager::GetInstance().Add(commandRemove);
            GameCore::City::Manager::Destroy(city, true);
        }
    }
}

// Linux XP2 RVA 0x2d59ed0
void Manager::SetPlotOwner(const GameCore::PlotCoord & kLocation, const GameCore::Player::CityID & kCity) {
    auto* plot = GameCore::Map::EditInstance().EditPlot(kLocation);
    if (plot) {
        auto owningCity = plot->GetCityAttributes().GetOwningCity();
        if (plot->GetCityAttributes().GetDistrictType() == static_cast<GameCore::DistrictTypes>(-1) && (kCity.GetPlayer() == static_cast<GameCore::PlayerTypes>(-1) || (GameCore::City::CManager::GetCity(kCity) && owningCity != kCity))) {
            auto* commandSetPlotOwner = new (Platform::GetMemBlockType(), "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/WorldBuilder_City_Manager.cpp", 897, 51, 0) GameCore::WorldBuilder::City::CommandSetPlotOwner(owningCity, kCity, plot);
            commandSetPlotOwner->Apply(static_cast<GameCore::WorldBuilder::Command::ApplyTypes>(1));
            GameCore::WorldBuilder::Command::Manager::GetInstance().Add(commandSetPlotOwner);
        }
    }
}

} // namespace GameCore::WorldBuilder::City

namespace GameCore::WorldBuilder::City {

// Linux XP2 RVA 0x2d59de0
void Manager::SetDistrictValue(const GameCore::Player::DistrictID & kDistrict, uint uiType, GameCore::WorldBuilder::ValueEntry && kValue) {
    if (GameCore::City::CManager::EditDistrict(kDistrict)) {
        auto* valueHandler = FindValueHandler(static_cast<GameCore::Player::ComponentID::Type>(3), uiType);
        if (valueHandler) valueHandler->Set(kDistrict, uiType, std::move(kValue));
    }
}

// Linux XP2 RVA 0x2d59d60
void Manager::SetDistrictValue(const GameCore::Player::DistrictID & kDistrict, uint uiType, const char * pszName, ::Data::TypedVariant && kValue) {
    GameCore::WorldBuilder::ValueEntry valueEntry;
    valueEntry.SetName(pszName);
    valueEntry.SetValue(kValue);
    SetDistrictValue(kDistrict, uiType, std::move(valueEntry));
}

} // namespace GameCore::WorldBuilder::City
