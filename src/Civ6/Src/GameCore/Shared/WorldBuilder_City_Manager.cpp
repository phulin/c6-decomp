#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Reconstruction/inc/GameCore/City/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_City_Manager.h"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.auto.inl"
#include "Reconstruction/inc/GameCore/WorldBuilder/City/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_City_Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.auto.inl"
#include "Reconstruction/inc/GameCore/Definitions/GetBuildingDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Requirement_Results.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Instance.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Requirement_Results.h"
#include "Civ6/Src/GameCore/XP2/Common/City_InitializationParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/City_InitializationParameters.h"
#include "Reconstruction/inc/Platform/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueEntry.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Reconstruction/src/MSVC2012.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_City_Values.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_District_Values.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueEntry.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ChangedObjectEntry.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangedEntry.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/DistrictID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangeHandler.inl"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/CommonData.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/MapSettings.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/MetaData.auto.inl"
#include "Reconstruction/inc/GameCore/Definitions/GetDistrictDefinitions.hpp"

namespace GameCore::WorldBuilder::City {

// Linux XP2 RVA 0x2d58720
GameCore::City::Instance * BaseCommand::GetCity() {
    auto* playerCities = GetPlayerCities();
    if (playerCities) return playerCities->Find(m_eID.GetID());
    return nullptr;
}

// Linux XP2 RVA 0x2d58620
bool BaseCommand::IsValidID() const {
    const auto valid = m_eID.IsValid();
    auto& instance = GameCore::Player::Manager::GetInstance();
    if (!valid || !instance.IsValid(m_eID.GetPlayer()) || !GameCore::City::CManager::GetCity(m_eID)) return false;
    return true;
}

// Linux XP2 RVA 0x2d58680
bool BaseCommand::IsValidPlayer() const {
    auto& instance = GameCore::Player::Manager::GetInstance();
    return instance.IsValid(m_eID.GetPlayer());
}

// Linux XP2 RVA 0x2d587f0
const char * CommandCreate::GetName() const {
    return "Create City";
}

// Linux XP2 RVA 0x2d58800
bool CommandCreate::CanRedo() const {
    return IsValidPlayer();
}

// Linux XP2 RVA 0x2d588f0
bool CommandCreate::CanUndo() const {
    return IsValidID();
}

// Linux XP2 RVA 0x2d58900
bool CommandCreate::Undo() {
    auto* city = GetCity();
    if (city) {
        GameCore::City::Manager::Destroy(city, true);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d58760
CommandCreate::CommandCreate(GameCore::City::Instance * pkCity) : GameCore::WorldBuilder::City::BaseCommand(pkCity) {
    if (pkCity) {
        m_kLocation = pkCity->GetLocation();
        m_szName = pkCity->GetName();
    }
}

// Linux XP2 RVA 0x2d58a10
const char * CommandRemove::GetName() const {
    return "Remove City";
}

// Linux XP2 RVA 0x2d58a20
bool CommandRemove::CanRedo() const {
    return IsValidPlayer();
}

// Linux XP2 RVA 0x2d58a50
bool CommandRemove::CanUndo() const {
    return IsValidPlayer();
}

// Linux XP2 RVA 0x2d58a30
bool CommandRemove::Redo() {
    auto* city = GetCity();
    if (city) {
        GameCore::City::Manager::Destroy(city, true);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d58b90
const char * CommandSetPlotOwner::GetName() const {
    return "City Plot Owner";
}

// Linux XP2 RVA 0x2d58bb0
bool CommandSetPlotOwner::Redo() {
    return Apply(static_cast<GameCore::WorldBuilder::Command::ApplyTypes>(1));
}

// Linux XP2 RVA 0x2d58ce0
bool CommandSetPlotOwner::Undo() {
    return Apply(static_cast<GameCore::WorldBuilder::Command::ApplyTypes>(0));
}

// Linux XP2 RVA 0x2d58cd0
bool CommandSetPlotOwner::CanUndo() const {
    return IsValidPlayer();
}

// Linux XP2 RVA 0x2d58d90
const char * CommandCreateBuilding::GetName() const {
    return "City Create Building";
}

// Linux XP2 RVA 0x2d58de0
bool CommandCreateBuilding::Apply(GameCore::WorldBuilder::Command::ApplyTypes eType, GameCore::Requirements::Results & kResults) {
    auto* city = GetCity();
    if (city && GameCore::Definitions::GetBuildingDefinitions().Find(static_cast<unsigned int>(m_eBuilding))) {
        if (eType == GameCore::WorldBuilder::Command::REDO) {
            if (city->GetBuildQueue().CanConstruct(m_eBuilding, kResults, false, false, false, false, false)) return city->EditBuildQueue().CreateBuilding(m_eBuilding, m_kLocation, m_uiConstructionPercent, false, false);
            return false;
        }
        city->EditBuildings().RemoveBuilding(m_eBuilding);
        city->EditBuildQueue().RemoveBuilding(m_eBuilding);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d58eb0
bool CommandCreateBuilding::CanUndo() const {
    return IsValidPlayer();
}

// Linux XP2 RVA 0x2d58db0
bool CommandCreateBuilding::Redo() {
    GameCore::Requirements::Results results{};
    return Apply(GameCore::WorldBuilder::Command::REDO, results);
}

// Linux XP2 RVA 0x2d58ec0
bool CommandCreateBuilding::Undo() {
    GameCore::Requirements::Results results{};
    return Apply(GameCore::WorldBuilder::Command::UNDO, results);
}

// Linux XP2 RVA 0x2d59020
const char * CommandRemoveBuilding::GetName() const {
    return "City Remove Building";
}

// Linux XP2 RVA 0x2d59040
bool CommandRemoveBuilding::Redo() {
    return Apply(static_cast<GameCore::WorldBuilder::Command::ApplyTypes>(1));
}

// Linux XP2 RVA 0x2d59140
bool CommandRemoveBuilding::Undo() {
    return Apply(static_cast<GameCore::WorldBuilder::Command::ApplyTypes>(0));
}

// Linux XP2 RVA 0x2d59050
bool CommandRemoveBuilding::Apply(GameCore::WorldBuilder::Command::ApplyTypes eType) {
    auto* city = GetCity();
    if (city && GameCore::Definitions::GetBuildingDefinitions().Find(static_cast<unsigned int>(m_eBuilding))) {
        if (eType == static_cast<GameCore::WorldBuilder::Command::ApplyTypes>(1)) {
            city->EditBuildings().RemoveBuilding(m_eBuilding);
            city->EditBuildQueue().RemoveBuilding(m_eBuilding);
            return true;
        }
        GameCore::Requirements::Results results;
        auto& buildQueue = city->GetBuildQueue();
        if (buildQueue.CanConstruct(m_eBuilding, results, false, false, false, false, false)) return city->EditBuildQueue().CreateBuilding(m_eBuilding, m_kPrevLocation, m_uiPrevConstructionPercent, false, false);
        return false;
    }
    return false;
}

// Linux XP2 RVA 0x2d59130
bool CommandRemoveBuilding::CanUndo() const {
    return IsValidPlayer();
}

// Linux XP2 RVA 0x2d59470
const char * CommandRemoveDistrict::GetName() const {
    return "City Remove District";
}

// Linux XP2 RVA 0x2d59490
bool CommandRemoveDistrict::Redo() {
    return Apply(static_cast<GameCore::WorldBuilder::Command::ApplyTypes>(1));
}

// Linux XP2 RVA 0x2d59580
bool CommandRemoveDistrict::Undo() {
    return Apply(static_cast<GameCore::WorldBuilder::Command::ApplyTypes>(0));
}

// Linux XP2 RVA 0x2d594a0
bool CommandRemoveDistrict::Apply(GameCore::WorldBuilder::Command::ApplyTypes eType) {
    auto* city = GetCity();
    if (city && GameCore::Definitions::GetDistrictDefinitions().Find(static_cast<unsigned int>(m_eDistrict))) {
        if (eType == static_cast<GameCore::WorldBuilder::Command::ApplyTypes>(1)) {
            city->EditDistricts().RemoveDistrict(m_eDistrict);
            city->EditBuildQueue().RemoveDistrict(m_eDistrict);
            return true;
        }
        GameCore::Requirements::Results results;
        auto& buildQueue = city->GetBuildQueue();
        if (buildQueue.CanZone(m_eDistrict, m_kPrevLocation, results, false, false, false)) return city->EditBuildQueue().CreateDistrict(m_eDistrict, m_kPrevLocation, m_uiPrevConstructionPercent);
        return false;
    }
    return false;
}

// Linux XP2 RVA 0x2d59570
bool CommandRemoveDistrict::CanUndo() const {
    return IsValidPlayer();
}

} // namespace GameCore::WorldBuilder::City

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

// Linux XP2 RVA 0x2d591f0
const char * CommandCreateDistrict::GetName() const {
    return "City Create District";
}

// Linux XP2 RVA 0x2d59240
bool CommandCreateDistrict::Apply(GameCore::WorldBuilder::Command::ApplyTypes eType, GameCore::Requirements::Results & kResults) {
    auto* city = GetCity();
    if (city && GameCore::Definitions::GetDistrictDefinitions().Find(static_cast<unsigned int>(m_eDistrict))) {
        if (eType == GameCore::WorldBuilder::Command::REDO) {
            if (city->GetBuildQueue().CanZone(m_eDistrict, m_kLocation, kResults, false, false, false)) return city->EditBuildQueue().CreateDistrict(m_eDistrict, m_kLocation, m_uiConstructionPercent);
            return false;
        }
        city->EditDistricts().RemoveDistrict(m_eDistrict);
        city->EditBuildQueue().RemoveDistrict(m_eDistrict);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d59310
bool CommandCreateDistrict::CanUndo() const {
    return IsValidPlayer();
}

// Linux XP2 RVA 0x2d59210
bool CommandCreateDistrict::Redo() {
    GameCore::Requirements::Results results{};
    return Apply(GameCore::WorldBuilder::Command::REDO, results);
}

// Linux XP2 RVA 0x2d59320
bool CommandCreateDistrict::Undo() {
    GameCore::Requirements::Results results{};
    return Apply(GameCore::WorldBuilder::Command::UNDO, results);
}

// Linux XP2 RVA 0x2d5a450
Manager::ValueHandlerMap* Manager::GetValueHandlerMap(GameCore::Player::ComponentID::Type eComponentType) {
    switch (static_cast<int>(eComponentType)) {
    case 2: return &m_kCityValueHandlers;
    case 3: return &m_kDistrictValueHandlers;
    default: return nullptr;
    }
}

} // namespace GameCore::WorldBuilder::City
