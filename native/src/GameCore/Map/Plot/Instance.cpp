#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/CityPlots.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Area/Container.hpp"
#include "GameCore/Rules/Appeal/Functions.hpp"
#include "GameCore/Rules/Appeal/Instance.hpp"
#include "GameCore/Rules/Yields/Functions.hpp"
#include "GameCore/Map/Landmass/Container.hpp"
#include "GameCore/Map/FeaturePlots.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Map/Region/Container.hpp"
#include "AutoVariableString.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantKeyedContainer.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Area/Instance.hpp"
#include "GameCore/Map/Feature/Instance.hpp"
#include "GameCore/Map/FeatureLayout.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Improvement/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Landmass/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Reflection/CityAttributes1.hpp"
#include "GameCore/Map/Reflection/RiverInfo1.hpp"
#include "GameCore/Map/Region/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Map/Route/Instance.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Player/Improvements.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Rules/Yields/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "Platform/Memory.hpp"
#include "Serialization/Bitfield.hpp"
#include "Serialization/Functions.hpp"
#include "Serialization/FieldStreams.inl"
#include "Serialization/IStream.hpp"
#include "Serialization/IStream.inl"
#include "Serialization/OStream.hpp"
#include "Serialization/OStream.inl"
#include "GameCore/Message/Signal.inl"

namespace Data {
::Serialization::OStream& operator<<(::Serialization::OStream&, const TypedVariantMap&);
::Serialization::IStream& operator>>(::Serialization::IStream&, TypedVariantMap&);
}

namespace GameCore::Map::Plot {

// Linux XP2 RVA 0x2bca6d0
const GameCore::Map::Improvement::Instance Instance::GetImprovement() const {
    return Improvement::Instance(const_cast<Instance*>(this));
}

// Linux XP2 RVA 0x2bcaa30
GameCore::Map::Improvement::Instance Instance::EditImprovement() {
    return Improvement::Instance(this);
}

// Linux XP2 RVA 0x2bcaa50
const GameCore::Map::Route::Instance Instance::GetRoute() const {
    return Route::Instance(const_cast<Instance*>(this));
}

// Linux XP2 RVA 0x2bcaa70
GameCore::Map::Route::Instance Instance::EditRoute() {
    return Route::Instance(this);
}

} // namespace GameCore::Map::Plot

namespace GameCore::Map::Plot {

// Linux XP2 RVA 0x26b11b0
GameCore::Player::ComponentID Instance::GetImprovementID() const {
    return GameCore::Player::ComponentID(GetImprovementOwner(), GetIndex(),
        static_cast<GameCore::Player::ComponentID::Type>(0x46));
}

// Linux XP2 RVA 0x2bc8d20
// Linux XP2 RVA 0x2bc8d50
Instance::~Instance() {
    delete m_pkProperties;
}

// Linux XP2 RVA 0x2bc8db0
void Instance::SetOwner(GameCore::PlayerTypes owner, GameCore::Player::ComponentID::IDType city) {
    GameCore::PlayerTypes newOwner = owner;
    if (newOwner != GameCore::PlayerTypes{-1} && !GameCore::Player::Manager::Get().IsValid(newOwner))
        newOwner = GameCore::PlayerTypes{-1};

    if (GetOwner() == newOwner) {
        if (newOwner == GameCore::PlayerTypes{-1}) return;
        GameCore::Player::CityID kOldCityOwner = GetCityAttributes().GetOwningCity();
        if (kOldCityOwner.GetID() == city) return;
        GameCore::Player::CityID kNewCityOwner(newOwner, city);
        EditCityAttributes().SetOwningCity(kNewCityOwner);
        const GameCore::PlotCoord kLocation = GetLocation();
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0xf4fe1b62u), kLocation, static_cast<int>(newOwner));
        GameCore::Game::GetInstance().GetSignals().OnPlotCityOwnershipChanged.Dispatch(
            kLocation, kNewCityOwner, kOldCityOwner);
        return;
    }

    GameCore::Map::Instance* pkMap = Context::Globals::EditMap();
    GameCore::Map::Player::Visibility::Manager& kPlayerVisibility = pkMap->GetPlayerVisibility();
    const GameCore::PlayerTypes currentOwner = GetOwner();
    GameCore::Player::CityID kOldCityOwner;
    if (currentOwner != GameCore::PlayerTypes{-1})
        kOldCityOwner = GetCityAttributes().GetOwningCity();

    if (currentOwner != GameCore::PlayerTypes{-1}) {
        kPlayerVisibility.ChangeVisibilityCount(currentOwner, GetIndex(), -1,
            static_cast<GameCore::HiddenVisibilityTypes>(-1), true, false, -1, 1,
            GameCore::Player::ComponentID());
        for (int iI = 0; iI < 6; ++iI) {
            const GameCore::PlotCoord kAdjacentLocation = GetLocation();
            const auto* pkAdjacentPlot = pkMap->GetAdjacentPlot(kAdjacentLocation, DirectionTypes{iI});
            if (pkAdjacentPlot)
                kPlayerVisibility.ChangeVisibilityCount(currentOwner, pkAdjacentPlot->GetIndex(), -1,
                    static_cast<GameCore::HiddenVisibilityTypes>(-1), true, false, -1, 1,
                    GameCore::Player::ComponentID());
        }
    }

    const GameCore::PlotCoord kLocation = GetLocation();
    GameCore::Player::CityID kNewCityOwner;
    if (newOwner != GameCore::PlayerTypes{-1}) {
        static_cast<GameCore::Player::ComponentID&>(kNewCityOwner).Set(newOwner, city);
        EditCityAttributes().SetOwningCity(kNewCityOwner);
    } else {
        ClearCityAttributes();
    }

    if (newOwner != GameCore::PlayerTypes{-1}) {
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0xf4fe1b62u), kLocation, static_cast<int>(newOwner));
    } else {
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0xf4fe1b62u), kLocation, static_cast<int>(currentOwner));
    }
    GameCore::Game::GetInstance().GetSignals().OnPlotCityOwnershipChanged.Dispatch(
        kLocation, kNewCityOwner, kOldCityOwner);

    if (newOwner != GameCore::PlayerTypes{-1}) {
        kPlayerVisibility.ChangeVisibilityCount(newOwner, GetIndex(), 1,
            static_cast<GameCore::HiddenVisibilityTypes>(1), true, false, -1, 1,
            GameCore::Player::ComponentID());
        for (int iI = 0; iI < 6; ++iI) {
            const GameCore::PlotCoord kAdjacentLocation = GetLocation();
            const auto* pkAdjacentPlot = pkMap->GetAdjacentPlot(kAdjacentLocation, DirectionTypes{iI});
            if (pkAdjacentPlot)
                kPlayerVisibility.ChangeVisibilityCount(newOwner, pkAdjacentPlot->GetIndex(), 1,
                    static_cast<GameCore::HiddenVisibilityTypes>(1), true, false, -1, 1,
                    GameCore::Player::ComponentID());
        }
    }
}

// Linux XP2 RVA 0x2bc9260
void Instance::SetImprovementOwner(GameCore::PlayerTypes eOwner) {
    if (GetImprovementOwner() == eOwner) return;
    GameCore::Map::Instance* pkMap = Context::Globals::EditMap();
    GameCore::Map::Player::Visibility::Manager& kPlayerVisibility = pkMap->GetPlayerVisibility();
    const GameCore::PlayerTypes currentOwner = GetImprovementOwner();
    if (currentOwner != GameCore::PlayerTypes{-1}) {
        const int iIndex = GetIndex();
        kPlayerVisibility.ChangeVisibilityCount(currentOwner, iIndex, -1,
            static_cast<GameCore::HiddenVisibilityTypes>(-1), true, false, -1, 1,
            GameCore::Player::ComponentID());
        for (int iI = 0; iI < 6; ++iI) {
            const auto* pkAdjacentPlot = pkMap->GetAdjacentPlot(GetLocation(), DirectionTypes{iI});
            if (pkAdjacentPlot)
                kPlayerVisibility.ChangeVisibilityCount(currentOwner, pkAdjacentPlot->GetIndex(), -1,
                    static_cast<GameCore::HiddenVisibilityTypes>(-1), true, false, -1, 1,
                    GameCore::Player::ComponentID());
        }
        GameCore::Player::Instance& kPlayer = Context::Globals::GetPlayer(currentOwner);
        GameCore::Player::Improvements& kPlayerImprovements = kPlayer.EditImprovements();
        kPlayerImprovements.RemoveImprovement(GetIndex());
        GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0xa625c726u),
            GetLocation(), static_cast<int>(currentOwner));
    }

    if (eOwner != GameCore::PlayerTypes{-1} && GameCore::Player::Manager::Get().IsValid(eOwner)) {
        m_kVariants.m_eImprovementOwner = static_cast<GameCore::Map::Plot::PackedPlayerType>(eOwner);
        kPlayerVisibility.ChangeVisibilityCount(eOwner, GetIndex(), 1,
            static_cast<GameCore::HiddenVisibilityTypes>(-1), true, false, -1, 1,
            GameCore::Player::ComponentID());
        for (int iI = 0; iI < 6; ++iI) {
            const auto* pkAdjacentPlot = pkMap->GetAdjacentPlot(GetLocation(), DirectionTypes{iI});
            if (pkAdjacentPlot)
                kPlayerVisibility.ChangeVisibilityCount(eOwner, pkAdjacentPlot->GetIndex(), 1,
                    static_cast<GameCore::HiddenVisibilityTypes>(-1), true, false, -1, 1,
                    GameCore::Player::ComponentID());
        }
        GameCore::Player::Instance& kPlayer = Context::Globals::GetPlayer(eOwner);
        GameCore::Player::Improvements& kPlayerImprovements = kPlayer.EditImprovements();
        kPlayerImprovements.AddImprovement(GetIndex());
    } else {
        m_kVariants.m_eImprovementOwner = static_cast<GameCore::Map::Plot::PackedPlayerType>(-1);
        eOwner = GameCore::PlayerTypes{-1};
    }
    GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0xa625c726u),
        GetLocation(), static_cast<int>(eOwner));
}

// Linux XP2 RVA 0x2bc84d0
bool Instance::Write(::Serialization::OStream& saveTo) const {
    {
        int iAreaID = m_pkArea->GetID();
        saveTo << iAreaID;
    }
    {
        int iLandmassID = m_pkLandmass->GetID();
        saveTo << iLandmassID;
    }
    {
        const uint32 uiRegionID = m_pkRegion ? m_pkRegion->GetID() : 0xffffffffu;
        saveTo << uiRegionID;
    }
    saveTo << static_cast<GameCore::TerrainTypes>(m_kConstants.m_eTerrainType);
    saveTo << static_cast<GameCore::FeatureTypes>(m_kVariants.m_eFeatureType);
    saveTo << m_kVariants.m_uiFeatureLayoutIndex;
    saveTo << m_kConstants.m_eContinentType;
    saveTo << m_kVariants.m_cUnitCount;
    saveTo << static_cast<GameCore::ResourceTypes>(m_kVariants.m_eResourceType);
    saveTo << m_kVariants.m_iResourceNum;
    saveTo << static_cast<GameCore::ImprovementTypes>(m_kVariants.m_eImprovementType);
    saveTo << m_kVariants.m_eImprovementOwner;
    saveTo << m_kVariants.m_eRouteType;
    saveTo << m_kVariants.m_eRouteEra;
    saveTo << m_kVariants.m_iPlotAppeal;
    saveTo << m_kConstants.m_eRiverEFlowDirection;
    saveTo << m_kConstants.m_eRiverSEFlowDirection;
    saveTo << m_kConstants.m_eRiverSWFlowDirection;
    saveTo << m_kConstants.m_iRiverCrossingCount;
    saveTo << m_kConstants.m_cRiverCrossing;
    saveTo << m_kConstants.m_cCliffCrossing;

    Serialization::Bitfield<24> kBitFields;
    kBitFields.Add(m_kVariants.m_bImprovementPillaged);
    kBitFields.Add(m_kVariants.m_bRoutePillaged);
    kBitFields.Add(m_kVariants.m_bRouteIsBridgey);
    kBitFields.Add(m_kVariants.m_bStartingPlot);
    kBitFields.Add(m_kConstants.m_bHills);
    kBitFields.Add(m_kConstants.m_bNEOfRiver);
    kBitFields.Add(m_kConstants.m_bWOfRiver);
    kBitFields.Add(m_kConstants.m_bNWOfRiver);
    kBitFields.Add(m_kConstants.m_bNEOfCliff);
    kBitFields.Add(m_kConstants.m_bWOfCliff);
    kBitFields.Add(m_kConstants.m_bNWOfCliff);
    kBitFields.Add(m_kConstants.m_bRoughFeature);
    kBitFields.Add(m_kConstants.m_bIsAdjacentToLand);
    kBitFields.Add(m_kConstants.m_bIsImpassable);
    const bool bHasCityAttributes = m_iCityAttributeIndex != 0;
    kBitFields.Add(bHasCityAttributes);
    kBitFields.Add(m_kVariants.m_bFeatureAdded);
    kBitFields.Add(m_kVariants.m_bIsFeatureVolatile);
    kBitFields.Write(saveTo);

    if (m_pkProperties && m_pkProperties->GetSize()) {
        const uint32 uiPropertiesSize = m_pkProperties->GetSize();
        saveTo << uiPropertiesSize;
        Data::operator<<(saveTo, *m_pkProperties);
    } else {
        const uint32 uiPropertiesSize = 0;
        saveTo << uiPropertiesSize;
    }
    if (bHasCityAttributes) GetCityAttributes().Write(saveTo);
    return true;
}

// Linux XP2 RVA 0x2bc8820
bool Instance::Read(::Serialization::IStream& loadFrom, int iVersion) {
    int iAreaID;
    loadFrom >> iAreaID;
    m_pkArea = const_cast<GameCore::Map::Area::Instance*>(
        Context::Globals::GetMap()->GetAreas().Get(iAreaID));
    int iLandmassID;
    loadFrom >> iLandmassID;
    m_pkLandmass = const_cast<GameCore::Map::Landmass::Instance*>(
        Context::Globals::GetMap()->GetLandmasses().Get(iLandmassID));
    int iRegionID;
    loadFrom >> iRegionID;
    m_pkRegion = iRegionID == -1 ? nullptr : const_cast<GameCore::Map::Region::Instance*>(
        Context::Globals::GetMap()->GetRegions().Get(iRegionID));

    {
        GameCore::TerrainTypes eTemp;
        loadFrom >> eTemp;
        m_kConstants.m_eTerrainType = static_cast<int16>(eTemp);
    }
    {
        GameCore::FeatureTypes eTemp;
        loadFrom >> eTemp;
        m_kVariants.m_eFeatureType = static_cast<int16>(eTemp);
    }
    if (iVersion >= 2) loadFrom >> m_kVariants.m_uiFeatureLayoutIndex;
    else m_kVariants.m_uiFeatureLayoutIndex = 0;
    loadFrom >> m_kConstants.m_eContinentType;
    loadFrom >> m_kVariants.m_cUnitCount;
    {
        GameCore::ResourceTypes eTemp;
        loadFrom >> eTemp;
        m_kVariants.m_eResourceType = static_cast<int16>(eTemp);
    }
    loadFrom >> m_kVariants.m_iResourceNum;
    {
        GameCore::ImprovementTypes eTemp;
        loadFrom >> eTemp;
        m_kVariants.m_eImprovementType = static_cast<int16>(eTemp);
    }
    loadFrom >> m_kVariants.m_eImprovementOwner;
    loadFrom >> m_kVariants.m_eRouteType;
    loadFrom >> m_kVariants.m_eRouteEra;
    Serialization::ReadVersioned(loadFrom, m_kVariants.m_iPlotAppeal, iVersion,
        4, static_cast<int16>(0));
    loadFrom >> m_kConstants.m_eRiverEFlowDirection;
    loadFrom >> m_kConstants.m_eRiverSEFlowDirection;
    loadFrom >> m_kConstants.m_eRiverSWFlowDirection;
    loadFrom >> m_kConstants.m_iRiverCrossingCount;
    loadFrom >> m_kConstants.m_cRiverCrossing;
    loadFrom >> m_kConstants.m_cCliffCrossing;

    Serialization::Bitfield<24> kBitFields;
    kBitFields.Read(loadFrom, iVersion > 4 ? 24u : 16u);
    m_kVariants.m_bImprovementPillaged = kBitFields.GetNext();
    m_kVariants.m_bRoutePillaged = kBitFields.GetNext();
    m_kVariants.m_bRouteIsBridgey = kBitFields.GetNext();
    m_kVariants.m_bStartingPlot = kBitFields.GetNext();
    m_kConstants.m_bHills = kBitFields.GetNext();
    m_kConstants.m_bNEOfRiver = kBitFields.GetNext();
    m_kConstants.m_bWOfRiver = kBitFields.GetNext();
    m_kConstants.m_bNWOfRiver = kBitFields.GetNext();
    m_kConstants.m_bNEOfCliff = kBitFields.GetNext();
    m_kConstants.m_bWOfCliff = kBitFields.GetNext();
    m_kConstants.m_bNWOfCliff = kBitFields.GetNext();
    m_kConstants.m_bRoughFeature = kBitFields.GetNext();
    m_kConstants.m_bIsAdjacentToLand = kBitFields.GetNext();
    m_kConstants.m_bIsImpassable = kBitFields.GetNext();
    const bool bHasCityAttributes = kBitFields.GetNext();
    m_kVariants.m_bFeatureAdded = kBitFields.GetNext();
    m_kVariants.m_bIsFeatureVolatile = kBitFields.GetNext();
    if (iVersion == 3 || iVersion == 4) {
        bool bTemp;
        loadFrom >> bTemp;
        m_kVariants.m_bFeatureAdded = bTemp;
    }
    if (iVersion <= 5) m_kVariants.m_bIsFeatureVolatile = false;

    uint32 uiPropertiesSize;
    loadFrom >> uiPropertiesSize;
    if (uiPropertiesSize) {
        Data::operator>>(loadFrom, static_cast<Data::TypedVariantMap&>(EditDynamicProperties()));
    }
    m_iCityAttributeIndex = 0;
    if (bHasCityAttributes) EditCityAttributes().Read(loadFrom, iVersion);
    return true;
}

} // namespace GameCore::Map::Plot

// Linux XP2 RVA 0x2002a50
const GameCore::Map::Region::Instance* GameCore::Map::Plot::Instance::GetRegion() const {
    return m_pkRegion;
}

#include "GameCore/Map/Functions.hpp"

namespace GameCore::Map {

// Linux XP2 RVA 0x20f31b0
int Plot::Instance::GetX() const {
    return m_kConstants.m_iX;
}

// Linux XP2 RVA 0x20f31c0
int Plot::Instance::GetY() const {
    return m_kConstants.m_iY;
}

// Linux XP2 RVA 0x2cc9d30
bool Plot::Instance::IsAt(int x, int y) const {
    return m_kConstants.m_iX == x && m_kConstants.m_iY == y;
}

// Linux XP2 RVA 0x2bca9a0
GameCore::TerrainClassTypes Plot::Instance::GetTerrainClassType() const {
    return Map::GetTerrainClassType(GetTerrainType());
}

// Linux XP2 RVA 0x1fe2430
GameCore::ImprovementTypes Plot::Instance::GetImprovementType() const {
    return static_cast<GameCore::ImprovementTypes>(m_kVariants.m_eImprovementType);
}

// Linux XP2 RVA 0x242e6d0
GameCore::PlayerTypes Plot::Instance::GetImprovementOwner() const {
    return static_cast<GameCore::PlayerTypes>(m_kVariants.m_eImprovementOwner);
}

// Linux XP2 RVA 0x2cc9eb0
bool Plot::Instance::IsStartingPlot() const {
    return m_kVariants.m_bStartingPlot;
}

// Linux XP2 RVA 0x1fe2440
bool Plot::Instance::IsImprovementPillaged() const {
    return m_kVariants.m_bImprovementPillaged;
}

// Linux XP2 RVA 0x21d5a10
GameCore::DistrictTypes Plot::Instance::GetDistrictType() const {
    return GetCityAttributes().GetDistrictType();
}

// Linux XP2 RVA 0x294af40
bool Plot::Instance::IsUnit() const {
    return m_kVariants.m_cUnitCount > 0;
}

// Linux XP2 RVA 0x2d66fb0
GameCore::EraTypes Plot::Instance::GetRouteEra() const {
    return static_cast<GameCore::EraTypes>(m_kVariants.m_eRouteEra);
}

// Linux XP2 RVA 0x20ded90
bool Plot::Instance::IsRiver() const {
    return m_kConstants.m_iRiverCrossingCount > 0;
}

// Linux XP2 RVA 0x2bcadf0
bool Plot::Instance::IsNEOfRiver() const {
    return m_kConstants.m_bNEOfRiver;
}

// Linux XP2 RVA 0x2bcae00
bool Plot::Instance::IsWOfRiver() const {
    return m_kConstants.m_bWOfRiver;
}

// Linux XP2 RVA 0x2bcae10
bool Plot::Instance::IsNWOfRiver() const {
    return m_kConstants.m_bNWOfRiver;
}

// Linux XP2 RVA 0x2bcae20
bool Plot::Instance::IsNEOfCliff() const {
    return m_kConstants.m_bNEOfCliff;
}

// Linux XP2 RVA 0x2bcae30
bool Plot::Instance::IsWOfCliff() const {
    return m_kConstants.m_bWOfCliff;
}

// Linux XP2 RVA 0x2bcae40
bool Plot::Instance::IsNWOfCliff() const {
    return m_kConstants.m_bNWOfCliff;
}

// Linux XP2 RVA 0x2c929e0
int Plot::Instance::GetRiverCrossingCount() const {
    return m_kConstants.m_iRiverCrossingCount;
}

// Linux XP2 RVA 0x2bc9e60
GameCore::FlowDirectionTypes Plot::Instance::GetRiverEFlowDirection() const {
    return static_cast<GameCore::FlowDirectionTypes>(m_kConstants.m_eRiverEFlowDirection);
}

// Linux XP2 RVA 0x2bc9e70
GameCore::FlowDirectionTypes Plot::Instance::GetRiverSEFlowDirection() const {
    return static_cast<GameCore::FlowDirectionTypes>(m_kConstants.m_eRiverSEFlowDirection);
}

// Linux XP2 RVA 0x2bc9e50
GameCore::FlowDirectionTypes Plot::Instance::GetRiverSWFlowDirection() const {
    return static_cast<GameCore::FlowDirectionTypes>(m_kConstants.m_eRiverSWFlowDirection);
}

// Linux XP2 RVA 0x2bca1e0
const GameCore::Map::Plot::Instance * Plot::Instance::GetNearestLandPlot() const {
    return GetNearestLandPlot(0);
}

// Linux XP2 RVA 0x2bca7b0
bool Plot::Instance::HasCityAttributes() const {
    return m_iCityAttributeIndex != 0;
}

// Linux XP2 RVA 0x2003560
const GameCore::Map::Area::Instance * Plot::Instance::GetArea() const {
    return m_pkArea;
}

// Linux XP2 RVA 0x2bc9820
GameCore::IDType Plot::Instance::GetAreaID() const {
    return GetArea()->GetID();
}

// Linux XP2 RVA 0x28bdf40
const GameCore::Map::Landmass::Instance * Plot::Instance::GetLandmass() const {
    return m_pkLandmass;
}

// Linux XP2 RVA 0x2bca9f0
const GameCore::Map::Feature::Instance Plot::Instance::GetFeature() const {
    return Feature::Instance(const_cast<Instance*>(this));
}

// Linux XP2 RVA 0x2bcaa10
GameCore::Map::Feature::Instance Plot::Instance::EditFeature() {
    return Feature::Instance(this);
}

// Linux XP2 RVA 0x2bc8c60
int Plot::Instance::GetSerializationVersion() {
    return 6;
}

// Linux XP2 RVA 0x2bcaad0
const GameCore::Map::IInstance & Plot::Instance::GetMap() const {
    return Map::GetInstance();
}

// Linux XP2 RVA 0x2bcaae0
GameCore::Map::IInstance & Plot::Instance::EditMap() {
    return Map::EditInstance();
}

// Linux XP2 RVA 0x2bca7e0
void Plot::Instance::InitializeCityAttributes() {
    m_iCityAttributeIndex = 0;
}

// Linux XP2 RVA 0x2a3ddd0
GameCore::Map::Area::Instance * Plot::Instance::GetArea() {
    return m_pkArea;
}

// Linux XP2 RVA 0x2d06400
GameCore::Map::Region::Instance * Plot::Instance::GetRegion() {
    return m_pkRegion;
}

// Linux XP2 RVA 0x2bc9d30
void Plot::Instance::ChangeRiverCrossingCount(int iChange) {
    m_kConstants.m_iRiverCrossingCount += iChange;
}

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2cc9890
GameCore::Map::Plot::PlotID Plot::Instance::GetComponentID() const {
    return PlotID(PlayerTypes{-1}, GetIndex(), GameCore::Player::ComponentID::MAP_PLOT);
}

// Linux XP2 RVA 0x1fe2230
GameCore::PlotCoord Plot::Instance::GetLocation() const {
    return PlotCoord(m_kConstants.m_iX, m_kConstants.m_iY);
}

// Linux XP2 RVA 0x2bc8d90
int Plot::Instance::GetIndex() const {
    return Context::Globals::GetMap()->GetPlotIndex(m_kConstants.m_iX, m_kConstants.m_iY);
}

// Linux XP2 RVA 0x2bca9b0
const GameCore::Map::FeatureLayout * Plot::Instance::GetFeatureLayout() const {
    return Map::GetInstance().GetFeaturePlots().GetLayoutIndex(GetFeatureLayoutIndex());
}

// Linux XP2 RVA 0x2bc9650
int Plot::Instance::GetYield(GameCore::YieldTypes eYield, GameCore::PlayerTypes eObservingPlayer, bool natureOnly) const {
    return Rules::Yields::Get().GetYield(this, eYield, eObservingPlayer, natureOnly);
}

// Linux XP2 RVA 0x2bc9690
int Plot::Instance::GetYield(GameCore::YieldTypes eYield) const {
    return GetYield(eYield, Context::Globals::GetLocalObserver(), false);
}

// Linux XP2 RVA 0x2bc96c0
int Plot::Instance::GetAppeal() const {
    if (GetOwner() != PlayerTypes{-1}) return m_kVariants.m_iPlotAppeal;
    return Rules::Appeal::Get().GetAppeal(this);
}

// Linux XP2 RVA 0x28bdf20
bool Plot::Instance::IsDistrict() const {
    return GetCityAttributes().GetDistrictType() != DistrictTypes{-1};
}

// Linux XP2 RVA 0x2bca1c0
const GameCore::Map::Area::Instance * Plot::Instance::GetNearestLandArea() const {
    const auto* plot = GetNearestLandPlot();
    return plot ? plot->GetArea() : nullptr;
}

// Linux XP2 RVA 0x2bc9d40
void Plot::Instance::UpdateRiverCrossing() {
    for (int i = 0; i < 6; ++i) UpdateRiverCrossing(DirectionTypes{i});
}

// Linux XP2 RVA 0x2bca190
void Plot::Instance::UpdateCliffCrossing() {
    for (int i = 0; i < 6; ++i) UpdateCliffCrossing(DirectionTypes{i});
}

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2bc8c70
Plot::Instance::Instance() : m_pkArea(nullptr), m_pkLandmass(nullptr), m_pkRegion(nullptr), m_pkProperties(nullptr) { Initialize(PlotCoord::INVALID_COORD, PlotCoord::INVALID_COORD); }

// Linux XP2 RVA 0x2bc8d70
bool Plot::Instance::IsKindOf(uint uiType) const {
    return uiType == 0;
}

// Linux XP2 RVA 0x2bc8d80
bool Plot::Instance::IsFinalKindOf(uint uiType) const {
    return uiType == 0;
}

// Linux XP2 RVA 0x2bc8cb0
void Plot::Instance::Initialize(int iX, int iY) {
    m_pkArea = nullptr;
    m_pkLandmass = nullptr;
    m_pkRegion = nullptr;
    m_pkProperties = nullptr;
    m_kConstants.m_iX = iX;
    m_kConstants.m_iY = iY;
    m_iCityAttributeIndex = 0;
    m_kConstants.m_eTerrainType = -1;
    m_kVariants.m_eFeatureType = -1;
    m_kVariants.m_uiFeatureLayoutIndex = 0;
    m_kVariants.m_eResourceType = -1;
    m_kVariants.m_iResourceNum = 0;
    m_kConstants.m_eContinentType = ContinentTypes{-1};
    m_kConstants.m_eRiverEFlowDirection = -1;
    m_kConstants.m_eRiverSEFlowDirection = -1;
    m_kConstants.m_eRiverSWFlowDirection = -1;
    m_kConstants.m_iRiverCrossingCount = 0;
    m_kVariants.m_cUnitCount = 0;
    m_kVariants.m_eRouteEra = -1;
    m_kVariants.m_eImprovementType = -1;
    m_kVariants.m_eImprovementOwner = -1;
    m_kVariants.m_eRouteType = -1;
    m_kConstants.m_cRiverCrossing = 0;
    m_kConstants.m_cCliffCrossing = 0;
    m_kConstants.m_bHills = false;
    m_kConstants.m_bRoughFeature = false;
    m_kConstants.m_bIsAdjacentToLand = false;
    m_kConstants.m_bIsImpassable = false;
    m_kConstants.m_bNEOfRiver = false;
    m_kConstants.m_bWOfRiver = false;
    m_kConstants.m_bNWOfRiver = false;
    m_kConstants.m_bNEOfCliff = false;
    m_kConstants.m_bWOfCliff = false;
    m_kConstants.m_bNWOfCliff = false;
    // The native mask preserves the valid-found-location flag.
    m_kVariants.m_bImprovementPillaged = false;
    m_kVariants.m_bRoutePillaged = false;
    m_kVariants.m_bRouteIsBridgey = false;
    m_kVariants.m_bStartingPlot = false;
    m_kVariants.m_bFeatureAdded = false;
    m_kVariants.m_bIsFeatureVolatile = false;
    m_kVariants.m_iPlotAppeal = 0;
}

// Linux XP2 RVA 0x1fe23d0
GameCore::PlayerTypes Plot::Instance::GetOwner() const {
    return GetCityAttributes().GetOwningCity().GetOwner();
}

// Linux XP2 RVA 0x213d1f0
bool Plot::Instance::IsOwned() const {
    return GetCityAttributes().GetOwningCity().GetOwner() != PlayerTypes{-1};
}

// Linux XP2 RVA 0x20e35a0
GameCore::TerrainTypes Plot::Instance::GetTerrainType() const {
    return static_cast<TerrainTypes>(m_kConstants.m_eTerrainType);
}

// Linux XP2 RVA 0x1fe2410
GameCore::FeatureTypes Plot::Instance::GetFeatureType() const {
    return static_cast<FeatureTypes>(m_kVariants.m_eFeatureType);
}

// Linux XP2 RVA 0x20f3320
GameCore::ContinentTypes Plot::Instance::GetContinentType() const {
    return m_kConstants.m_eContinentType;
}

// Linux XP2 RVA 0x1fcd1a0
GameCore::ResourceTypes Plot::Instance::GetResourceType() const {
    return static_cast<ResourceTypes>(m_kVariants.m_eResourceType);
}

// Linux XP2 RVA 0x212a1c0
int Plot::Instance::GetResourceCount() const {
    return m_kVariants.m_iResourceNum;
}

// Linux XP2 RVA 0x2bc96f0
int Plot::Instance::GetCachedAppeal() const {
    return m_kVariants.m_iPlotAppeal;
}

// Linux XP2 RVA 0x2bc9700
void Plot::Instance::SetAppeal(int iAppeal) {
    m_kVariants.m_iPlotAppeal = iAppeal;
}

// Linux XP2 RVA 0x2cc9e30
bool Plot::Instance::IsOpenGround() const {
    return !IsHills() && !IsMountain() && !IsCanyon() && !m_kConstants.m_bRoughFeature;
}

// Linux XP2 RVA 0x2cc9e70
bool Plot::Instance::IsRoughGround() const {
    return IsHills() || IsMountain() || IsCanyon() || m_kConstants.m_bRoughFeature;
}

// Linux XP2 RVA 0x2bc9c00
bool Plot::Instance::IsCanyon() const {
    return false;
}

// Linux XP2 RVA 0x1fe24c0
bool Plot::Instance::IsImpassable() const {
    return m_kConstants.m_bIsImpassable;
}

// Linux XP2 RVA 0x2bc9ad0
bool Plot::Instance::IsAllowImpassableMovement() const {
    return false;
}

// Linux XP2 RVA 0x2bd3d10
bool Plot::Instance::HasFeatureBeenAdded() const {
    return m_kVariants.m_bFeatureAdded;
}

// Linux XP2 RVA 0x2da6680
void Plot::Instance::SetFeatureHasBeenAdded(bool bNewValue) {
    m_kVariants.m_bFeatureAdded = bNewValue;
}

// Linux XP2 RVA 0x2dd90f0
void Plot::Instance::SetFeatureAsVolatile(bool bNewValue) {
    m_kVariants.m_bIsFeatureVolatile = bNewValue;
}

// Linux XP2 RVA 0x2bc9ae0
bool Plot::Instance::IsLake() const {
    return m_pkLandmass && m_pkLandmass->IsLake();
}

// Linux XP2 RVA 0x2d13480
void Plot::Instance::SetStartingPlot(bool bNewValue) {
    m_kVariants.m_bStartingPlot = bNewValue;
}

// Linux XP2 RVA 0x1fe2400
bool Plot::Instance::IsBeingWorked() const {
    return GetWorkerCount() > 0;
}

// Linux XP2 RVA 0x2bca500
bool Plot::Instance::HasSpecialImprovement() const {
    return false;
}

// Linux XP2 RVA 0x1fe25b0
bool Plot::Instance::IsCity() const {
    return GetCityAttributes().IsCity();
}

// Linux XP2 RVA 0x213d220
int Plot::Instance::GetUnitCount() const {
    return m_kVariants.m_cUnitCount;
}

// Linux XP2 RVA 0x20e3570
bool Plot::Instance::IsRoute() const {
    return m_kVariants.m_eRouteType != -1;
}

// Linux XP2 RVA 0x242d6a0
GameCore::RouteTypes Plot::Instance::GetRouteType() const {
    return static_cast<RouteTypes>(m_kVariants.m_eRouteType);
}

// Linux XP2 RVA 0x2bcea10
bool Plot::Instance::IsRoutePillaged() const {
    return m_kVariants.m_bRoutePillaged;
}

// Linux XP2 RVA 0x2beef70
bool Plot::Instance::IsRouteBridged() const {
    return m_kVariants.m_bRouteIsBridgey;
}

// Linux XP2 RVA 0x26b0f80
bool Plot::Instance::IsRiverCrossing(GameCore::DirectionTypes eIndex) const {
    return eIndex != DirectionTypes::NO_DIRECTION && (m_kConstants.m_cRiverCrossing & (1u << static_cast<uint>(eIndex)));
}

// Linux XP2 RVA 0x2424370
bool Plot::Instance::IsCliffCrossing(GameCore::DirectionTypes eIndex) const {
    return eIndex != DirectionTypes::NO_DIRECTION && (m_kConstants.m_cCliffCrossing & (1u << static_cast<uint>(eIndex)));
}

// Linux XP2 RVA 0x2bca780
const GameCore::Map::Plot::CityAttributes & Plot::Instance::GetCityAttributes() const {
    return CityPlots::GetAttributes(m_iCityAttributeIndex);
}

// Linux XP2 RVA 0x2bca790
GameCore::Map::Plot::CityAttributes & Plot::Instance::EditCityAttributes() {
    if (!m_iCityAttributeIndex) m_iCityAttributeIndex = CityPlots::AllocateAttributes();
    return CityPlots::EditAttributes(m_iCityAttributeIndex);
}

// Linux XP2 RVA 0x2bca7c0
void Plot::Instance::ClearCityAttributes() {
    CityPlots::DeallocateAttributes(m_iCityAttributeIndex);
    m_iCityAttributeIndex = 0;
}

// Linux XP2 RVA 0x2bca600
void Plot::Instance::SetResourceCount(int iAmount) {
    m_kVariants.m_iResourceNum = iAmount;
}

// Linux XP2 RVA 0x2bca610
void Plot::Instance::ChangeResourceCount(int iChange) {
    SetResourceCount(GetResourceCount() + iChange);
}

// Linux XP2 RVA 0x2a43030
uint16 Plot::Instance::GetFeatureLayoutIndex() const {
    return m_kVariants.m_uiFeatureLayoutIndex;
}

// Linux XP2 RVA 0x2a43070
void Plot::Instance::SetFeatureLayoutIndex(int iIndex) {
    m_kVariants.m_uiFeatureLayoutIndex = iIndex;
}

} // namespace GameCore::Map

namespace GameCore::Map::Plot {

// Linux XP2 RVA 0x2bca020
void Instance::GetRiverInfo(GameCore::Map::Reflection::RiverInfo1 * pkDest) const {
    if (!pkDest) return;
    pkDest->m_eRiverEFlowDirection = m_kConstants.m_eRiverEFlowDirection;
    pkDest->m_eRiverSEFlowDirection = m_kConstants.m_eRiverSEFlowDirection;
    pkDest->m_eRiverSWFlowDirection = m_kConstants.m_eRiverSWFlowDirection;
    pkDest->m_eRiverWFlowDirection = -1;
    pkDest->m_eRiverNWFlowDirection = -1;
    pkDest->m_eRiverNEFlowDirection = -1;
    pkDest->m_iRiverCrossingCount = m_kConstants.m_iRiverCrossingCount;
    pkDest->m_cRiverCrossing = m_kConstants.m_cRiverCrossing;
    pkDest->m_bWOfRiver = m_kConstants.m_bWOfRiver;
    pkDest->m_bNWOfRiver = m_kConstants.m_bNWOfRiver;
    pkDest->m_bNEOfRiver = m_kConstants.m_bNEOfRiver;
    pkDest->m_bEOfRiver = false;
    pkDest->m_bSEOfRiver = false;
    pkDest->m_bSWOfRiver = false;
}

// Linux XP2 RVA 0x2bc9830
bool Instance::IsAdjacentToArea(int iAreaID) const {
    const auto* map = Context::Globals::GetMap();
    for (int d = 0; d < 6; ++d) {
        const auto* plot = map->GetAdjacentPlot(
            m_kConstants.m_iX, m_kConstants.m_iY, DirectionTypes{d});
        if (plot && plot->GetArea()->GetID() == iAreaID) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2bca350
bool Instance::IsAdjacentOwned() const {
    const auto* map = Context::Globals::GetMap();
    for (int d = 0; d < 6; ++d) {
        const auto* plot = map->GetAdjacentPlot(
            m_kConstants.m_iX, m_kConstants.m_iY, DirectionTypes{d});
        if (plot && plot->GetOwner() != PlayerTypes{-1}) return true;
    }
    return false;
}

} // namespace GameCore::Map::Plot

namespace GameCore::Map::Plot {

// Linux XP2 RVA 0x2bc9b00
bool Instance::IsFreshWater() const {
    if (IsWater() || IsImpassable() || IsMountain()) return false;
    if (IsRiver()) return true;
    const auto* map = Context::Globals::GetMap();
    for (int dx = -1; dx <= 1; ++dx) {
        for (int dy = -1; dy <= 1; ++dy) {
            const auto* plot = map->GetPlotFromDeltaWithRangeCheck(GetLocation(), dx, dy, 1);
            if (!plot) continue;
            if (plot->IsLake()) return true;
            const auto feature = plot->GetFeatureType();
            if (feature != FeatureTypes::NO_FEATURE &&
                Definitions::GetFeatureDefinitions().At(static_cast<uint>(feature))->IsAddsFreshWater())
                return true;
        }
    }
    return false;
}

} // namespace GameCore::Map::Plot

namespace GameCore::Map {
static Data::TypedVariantMap ms_kEmptyMap;
}

namespace GameCore::Map::Plot {

// Linux XP2 RVA 0x20e3580
bool Instance::IsMountain() const {
    const uint16 index = static_cast<uint16>(m_kConstants.m_eTerrainType - 2);
    return index <= 12u && ((0x1249u >> index) & 1u) != 0;
}

// Linux XP2 RVA 0x2bc9510
int Instance::GetMovementCost() const {
    if (IsCity()) return Context::Globals::GetParameters()->CITY_MOVEMENT_COST();

    const auto* pkTerrain = Definitions::GetTerrainDefinitions().At(
        static_cast<uint>(GetTerrainType()));
    if (!pkTerrain) return INT_MAX;
    int iReturnValue = pkTerrain->GetMovementCost();

    const GameCore::FeatureTypes eFeature = GetFeatureType();
    if (eFeature != GameCore::FeatureTypes::NO_FEATURE) {
        const auto* pkFeature = Definitions::GetFeatureDefinitions().At(
            static_cast<uint>(eFeature));
        if (pkFeature) iReturnValue += pkFeature->GetMovementChange();
    }

    const GameCore::ImprovementTypes eImprovement = GetImprovementType();
    if (eImprovement != GameCore::ImprovementTypes::NO_IMPROVEMENT) {
        const auto* pkImprovement = Definitions::GetImprovementDefinitions().At(
            static_cast<uint>(eImprovement));
        if (pkImprovement) iReturnValue += pkImprovement->GetMovementChange();
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2bc95d0
int Instance::GetDefenseModifier() const {
    if (GetTerrainType() == GameCore::TerrainTypes::NO_TERRAIN) return 0;
    const auto* pkTerrain = Definitions::GetTerrainDefinitions().At(
        static_cast<uint>(GetTerrainType()));
    int iDefenseModifier = pkTerrain->GetDefenseModifier();
    if (GetFeatureType() != GameCore::FeatureTypes::NO_FEATURE) {
        const auto* pkFeature = Definitions::GetFeatureDefinitions().At(
            static_cast<uint>(GetFeatureType()));
        iDefenseModifier += pkFeature->GetDefenseModifier();
    }
    return iDefenseModifier;
}

// Linux XP2 RVA 0x2bc9710
bool Instance::IsCoastalLand(int iMinWaterSize) const {
    if (IsWater()) return false;
    if (iMinWaterSize == -1)
        iMinWaterSize = Context::Globals::GetParameters()->OCEAN_MIN_WATER_SIZE();

    const auto* pkMap = Context::Globals::GetMap();
    for (int iI = 0; iI < 6; ++iI) {
        const auto* pAdjacentPlot = pkMap->GetAdjacentPlot(
            m_kConstants.m_iX, m_kConstants.m_iY, DirectionTypes{iI});
        if (!pAdjacentPlot || !pAdjacentPlot->IsWater() || pAdjacentPlot->IsImpassable())
            continue;
        if (iMinWaterSize <= 0) return true;
        const auto* pAdjacentBodyOfWater = pAdjacentPlot->GetLandmass();
        if (pAdjacentBodyOfWater &&
            pAdjacentBodyOfWater->GetPlotCount() >= iMinWaterSize) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2bc97d0
bool Instance::IsWater() const {
    const uint16 eTerrain = static_cast<uint16>(m_kConstants.m_eTerrainType);
    if (static_cast<uint16>(eTerrain - 0x0fu) < 2u) return true;
    const auto* pkTerrain = Definitions::GetTerrainDefinitions().At(
        static_cast<uint>(GetTerrainType()));
    return pkTerrain && pkTerrain->IsWater();
}

// Linux XP2 RVA 0x2bc99f0
bool Instance::IsShallowWater() const {
    if (!IsWater()) return false;
    const auto* pkTerrain = Definitions::GetTerrainDefinitions().At(
        static_cast<uint>(GetTerrainType()));
    return pkTerrain && pkTerrain->IsShallowWater();
}

// Linux XP2 RVA 0x2bc9a40
bool Instance::IsHills() const {
    const GameCore::TerrainTypes eTerrain = GetTerrainType();
    const auto* pkTerrain = Definitions::GetTerrainDefinitions().At(
        static_cast<uint>(eTerrain));
    return pkTerrain && pkTerrain->IsHills();
}

// Linux XP2 RVA 0x2bc98a0
bool Instance::SharesAdjacentArea(const GameCore::Map::Plot::Instance* pPlot) const {
    int iLastArea = -1;
    const auto* pkMap = Context::Globals::GetMap();
    for (int iI = 0; iI < 6; ++iI) {
        const auto* pAdjacentPlot = pkMap->GetAdjacentPlot(
            m_kConstants.m_iX, m_kConstants.m_iY, DirectionTypes{iI});
        if (!pAdjacentPlot) continue;
        const int iCurrArea = pAdjacentPlot->GetArea()->GetID();
        if (iCurrArea == iLastArea) continue;
        if (pPlot->IsAdjacentToArea(iCurrArea)) return true;
        iLastArea = iCurrArea;
    }
    return false;
}

// Linux XP2 RVA 0x2bc9930
bool Instance::IsAdjacent(const GameCore::Map::Plot::Instance* pPlot) const {
    if (pPlot) {
        const auto* pkMap = Context::Globals::GetMap();
        for (int iI = 0; iI < 6; ++iI) {
            const auto* pAdjacentPlot = pkMap->GetAdjacentPlot(
                m_kConstants.m_iX, m_kConstants.m_iY, DirectionTypes{iI});
            if (pAdjacentPlot == pPlot) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2bc9990
bool Instance::IsAdjacentToLand() const {
    const auto* pkMap = Context::Globals::GetMap();
    for (int iI = 0; iI < 6; ++iI) {
        const auto* pAdjacentPlot = pkMap->GetAdjacentPlot(
            m_kConstants.m_iX, m_kConstants.m_iY, DirectionTypes{iI});
        if (pAdjacentPlot && !pAdjacentPlot->IsWater()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2bc9a70
bool Instance::IsAdjacentToShallowWater() const {
    const auto* pkMap = Context::Globals::GetMap();
    for (int iI = 0; iI < 6; ++iI) {
        const auto* pAdjacentPlot = pkMap->GetAdjacentPlot(
            m_kConstants.m_iX, m_kConstants.m_iY, DirectionTypes{iI});
        if (pAdjacentPlot && pAdjacentPlot->IsShallowWater()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2bc9d70
bool Instance::IsRiverCrossingFlowClockwise(GameCore::DirectionTypes eDirection) const {
    switch (eDirection) {
    case DirectionTypes{0}: {
        const auto* pAdjacentPlot = Context::Globals::GetMap()->GetAdjacentPlot(
            m_kConstants.m_iX, m_kConstants.m_iY, DirectionTypes{0});
        return pAdjacentPlot && pAdjacentPlot->GetRiverSWFlowDirection() == FlowDirectionTypes{2};
    }
    case DirectionTypes{1}: return GetRiverEFlowDirection() == FlowDirectionTypes{3};
    case DirectionTypes{2}: return GetRiverSEFlowDirection() == FlowDirectionTypes{4};
    case DirectionTypes{3}: return GetRiverSWFlowDirection() == FlowDirectionTypes{5};
    case DirectionTypes{4}: {
        const auto* pAdjacentPlot = Context::Globals::GetMap()->GetAdjacentPlot(
            m_kConstants.m_iX, m_kConstants.m_iY, DirectionTypes{4});
        return pAdjacentPlot && pAdjacentPlot->GetRiverEFlowDirection() == FlowDirectionTypes{0};
    }
    case DirectionTypes{5}: {
        const auto* pAdjacentPlot = Context::Globals::GetMap()->GetAdjacentPlot(
            m_kConstants.m_iX, m_kConstants.m_iY, DirectionTypes{5});
        return pAdjacentPlot && pAdjacentPlot->GetRiverSEFlowDirection() == FlowDirectionTypes{1};
    }
    default: return false;
    }
}

// Linux XP2 RVA 0x2bc9f80
bool Instance::IsRiverConnection(GameCore::DirectionTypes eDirection) const {
    switch (eDirection) {
    case DirectionTypes{0}: return IsRiverCrossing(DirectionTypes{5}) || IsRiverCrossing(DirectionTypes{1});
    case DirectionTypes{1}: return IsRiverCrossing(DirectionTypes{0}) || IsRiverCrossing(DirectionTypes{2});
    case DirectionTypes{2}: return IsRiverCrossing(DirectionTypes{1}) || IsRiverCrossing(DirectionTypes{3});
    case DirectionTypes{3}: return IsRiverCrossing(DirectionTypes{2}) || IsRiverCrossing(DirectionTypes{4});
    case DirectionTypes{4}: return IsRiverCrossing(DirectionTypes{3}) || IsRiverCrossing(DirectionTypes{5});
    case DirectionTypes{5}: return IsRiverCrossing(DirectionTypes{4}) || IsRiverCrossing(DirectionTypes{0});
    default: return false;
    }
}

// Linux XP2 RVA 0x2bc9e80
bool Instance::IsRiverSide() const {
    const GameCore::PlotCoord kSourceCoord = GetLocation();
    const auto* pkMap = Context::Globals::GetMap();
    for (int iI = 0; iI < 6; ++iI) {
        const auto* pAdjacentPlot = pkMap->GetAdjacentPlot(
            m_kConstants.m_iX, m_kConstants.m_iY, DirectionTypes{iI});
        if (pAdjacentPlot && IsRiverCrossing(
                pkMap->GetDirectionToPlot(kSourceCoord, pAdjacentPlot->GetLocation()))) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2bc9f10
bool Instance::IsRiverAdjacent() const {
    const GameCore::PlotCoord kSourceCoord = GetLocation();
    const auto* pkMap = Context::Globals::GetMap();
    for (int iI = 0; iI < 6; ++iI) {
        const auto* pAdjacentPlot = pkMap->GetAdjacentPlot(
            m_kConstants.m_iX, m_kConstants.m_iY, DirectionTypes{iI});
        if (pAdjacentPlot && pAdjacentPlot->IsRiver()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2bc9c10
void Instance::UpdateRiverCrossing(GameCore::DirectionTypes eIndex) {
    const auto* pPlot = Context::Globals::GetMap()->GetAdjacentPlot(
        m_kConstants.m_iX, m_kConstants.m_iY, eIndex);
    if (!pPlot) return;
    if (pPlot->IsWater()) return;
    if (IsWater()) return;
    bool bValid;
    switch (eIndex) {
    case DirectionTypes{0}: bValid = pPlot->IsNEOfRiver(); break;
    case DirectionTypes{1}: bValid = IsWOfRiver(); break;
    case DirectionTypes{2}: bValid = IsNWOfRiver(); break;
    case DirectionTypes{3}: bValid = IsNEOfRiver(); break;
    case DirectionTypes{4}: bValid = pPlot->IsWOfRiver(); break;
    case DirectionTypes{5}: bValid = pPlot->IsNWOfRiver(); break;
    default: return;
    }
    if (bValid != IsRiverCrossing(eIndex)) {
        const char iFlowMask = static_cast<char>(1u << static_cast<uint>(eIndex));
        if (bValid) {
            m_kConstants.m_cRiverCrossing |= iFlowMask;
            ChangeRiverCrossingCount(1);
        } else if (IsRiverCrossing(eIndex)) {
            m_kConstants.m_cRiverCrossing &= ~iFlowMask;
            ChangeRiverCrossingCount(-1);
        }
    }
}

// Linux XP2 RVA 0x2bca080
void Instance::UpdateCliffCrossing(GameCore::DirectionTypes eIndex) {
    const auto* pPlot = Context::Globals::GetMap()->GetAdjacentPlot(
        m_kConstants.m_iX, m_kConstants.m_iY, eIndex);
    if (!pPlot) return;
    const bool bAdjacentWater = pPlot->IsWater();
    const bool bWater = IsWater();
    if (bAdjacentWater == bWater) return;
    bool bValid;
    switch (eIndex) {
    case DirectionTypes{0}: bValid = pPlot->IsNEOfCliff(); break;
    case DirectionTypes{1}: bValid = IsWOfCliff(); break;
    case DirectionTypes{2}: bValid = IsNWOfCliff(); break;
    case DirectionTypes{3}: bValid = IsNEOfCliff(); break;
    case DirectionTypes{4}: bValid = pPlot->IsWOfCliff(); break;
    case DirectionTypes{5}: bValid = pPlot->IsNWOfCliff(); break;
    default: return;
    }
    const bool bCrossing = IsCliffCrossing(eIndex);
    if (bValid != bCrossing) {
        const char iCliffMask = static_cast<char>(1u << static_cast<uint>(eIndex));
        if (bValid) m_kConstants.m_cCliffCrossing |= iCliffMask;
        else m_kConstants.m_cCliffCrossing &= static_cast<char>(~iCliffMask);
    }
}

// Linux XP2 RVA 0x2bca1f0
const GameCore::Map::Plot::Instance* Instance::GetNearestLandPlot(int iDistance) const {
    const auto* pkMap = Context::Globals::GetMap();
    if (pkMap->GetGridHeight() < iDistance && pkMap->GetGridWidth() < iDistance) return nullptr;
    for (int iDX = -iDistance; iDX <= iDistance; ++iDX) {
        for (int iDY = -iDistance; iDY <= iDistance; ++iDY) {
            const GameCore::PlotCoord kLoc(m_kConstants.m_iX, m_kConstants.m_iY);
            const auto* pPlot = pkMap->GetPlotFromDelta(kLoc, iDX, iDY);
            if (pPlot && !pPlot->IsWater() &&
                pkMap->GetPlotDistance(m_kConstants.m_iX, m_kConstants.m_iY,
                    pPlot->GetX(), pPlot->GetY()) == iDistance) return pPlot;
        }
    }
    return GetNearestLandPlot(iDistance + 1);
}

// Linux XP2 RVA 0x2bca3b0
bool Instance::IsAdjacentPlayer(GameCore::PlayerTypes ePlayer, bool bLandOnly) const {
    const auto* pkMap = Context::Globals::GetMap();
    for (int iI = 0; iI < 6; ++iI) {
        const auto* pAdjacentPlot = pkMap->GetAdjacentPlot(
            m_kConstants.m_iX, m_kConstants.m_iY, DirectionTypes{iI});
        if (pAdjacentPlot && pAdjacentPlot->GetOwner() == ePlayer &&
            (!bLandOnly || !pAdjacentPlot->IsWater())) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2bca430
bool Instance::IsAdjacentOwnedByOtherPlayer(GameCore::PlayerTypes ePlayer) const {
    const auto* pkMap = Context::Globals::GetMap();
    for (int iI = 0; iI < 6; ++iI) {
        const auto* pAdjacentPlot = pkMap->GetAdjacentPlot(
            m_kConstants.m_iX, m_kConstants.m_iY, DirectionTypes{iI});
        if (pAdjacentPlot && pAdjacentPlot->GetOwner() != PlayerTypes{-1} &&
            pAdjacentPlot->GetOwner() != ePlayer) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2bca4a0
bool Instance::IsAdjacentNotOwnedByPlayer(GameCore::PlayerTypes ePlayer) const {
    const auto* pkMap = Context::Globals::GetMap();
    for (int iI = 0; iI < 6; ++iI) {
        const auto* pAdjacentPlot = pkMap->GetAdjacentPlot(
            m_kConstants.m_iX, m_kConstants.m_iY, DirectionTypes{iI});
        if (pAdjacentPlot && pAdjacentPlot->GetOwner() != ePlayer) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2bca510
bool Instance::IsGoodyHut() const {
    const GameCore::ImprovementTypes eImprovement = GetImprovementType();
    if (eImprovement == GameCore::ImprovementTypes::NO_IMPROVEMENT) return false;
    const auto* pkImprovement = Definitions::GetImprovementDefinitions().At(
        static_cast<uint>(eImprovement));
    if (pkImprovement && pkImprovement->IsGoody()) return true;
    return false;
}

// Linux XP2 RVA 0x2bca550
bool Instance::IsGoodyNotify() const {
    const GameCore::ImprovementTypes eImprovement = GetImprovementType();
    if (eImprovement == GameCore::ImprovementTypes::NO_IMPROVEMENT) return false;
    const auto* pkImprovement = Definitions::GetImprovementDefinitions().At(
        static_cast<uint>(eImprovement));
    if (pkImprovement && pkImprovement->IsGoody() && pkImprovement->IsGoodyNotify()) return true;
    return false;
}

// Linux XP2 RVA 0x2bca5a0
int Instance::GetCountImprovementsAdjacent(GameCore::ImprovementTypes eImprovement) const {
    int iReturnValue = 0;
    const auto* pkMap = Context::Globals::GetMap();
    for (int iI = 0; iI < 6; ++iI) {
        const auto* pAdjacentPlot = pkMap->GetAdjacentPlot(
            m_kConstants.m_iX, m_kConstants.m_iY, DirectionTypes{iI});
        if (pAdjacentPlot && pAdjacentPlot->GetImprovementType() == eImprovement) ++iReturnValue;
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2bca640
bool Instance::IsNaturalWonder() const {
    const GameCore::FeatureTypes eFeature = GetFeatureType();
    if (eFeature == GameCore::FeatureTypes::NO_FEATURE) return false;
    const auto* pkFeature = Definitions::GetFeatureDefinitions().At(static_cast<uint>(eFeature));
    return pkFeature && pkFeature->IsNaturalWonder();
}

// Linux XP2 RVA 0x2bca670
bool Instance::IsForcedWorkedState() const {
    if (GetImprovementType() == GameCore::ImprovementTypes::NO_IMPROVEMENT) return false;
    const auto& properties = GetImprovement().GetProperties();
    const Data::TypedVariant* pProp = properties.FindVariant(0xd4c291d2u);
    return pProp && static_cast<int>(*pProp) != 0;
}

// Linux XP2 RVA 0x2bca6f0
int Instance::GetWorkerCount() const {
    GameCore::Player::CityID kEntry = GetCityAttributes().GetWorkingCity();
    if (!kEntry.IsValid()) return 0;
    const GameCore::Player::Instance& kPlayer = Context::Globals::GetPlayer(kEntry.GetOwner());
    const GameCore::City::Instance* pWorkingCity = kPlayer.GetCities().Find(kEntry.GetID());
    return pWorkingCity ? pWorkingCity->GetCitizens().GetPlotWorkers(this) : 0;
}

// Linux XP2 RVA 0x2bca7f0
const Instance::PropertyMap& Instance::GetDynamicProperties() const {
    return m_pkProperties ? *m_pkProperties : GameCore::Map::ms_kEmptyMap;
}

// Linux XP2 RVA 0x2bca810
const Instance::PropertyMap& Instance::GetDynamicProperties(GameCore::Map::Properties::Types eType) const {
    const auto& properties = GetDynamicProperties();
    if (eType == GameCore::Map::Properties::Dynamic) return properties;
    const Data::TypedVariant& kValue = properties.GetVariant(static_cast<uint>(eType));
    const auto* pkProperties = static_cast<const Data::TypedVariantKeyedContainer*>(kValue);
    if (!pkProperties) pkProperties = &GameCore::Map::ms_kEmptyMap;
    return *pkProperties;
}

// Linux XP2 RVA 0x2bca850
Instance::PropertyMap& Instance::EditDynamicProperties() {
    if (!m_pkProperties) {
        m_pkProperties = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Plot_Instance.cpp",
            0x659, 0x33, 0) Data::TypedVariantMap();
    }
    return *m_pkProperties;
}

// Linux XP2 RVA 0x2bca8d0
Instance::PropertyMap& Instance::EditDynamicProperties(GameCore::Map::Properties::Types eType) {
    Data::TypedVariant* pkPropertiesValue =
        EditDynamicProperties().FindVariant(static_cast<uint>(eType));
    if (!pkPropertiesValue) {
        auto& properties = EditDynamicProperties();
        auto* pkProperties = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Plot_Instance.cpp",
            0x666, 0x33, 0) Data::TypedVariantMap(GameCore::Map::GetInstance().GetPropertyValueManager());
        pkPropertiesValue = properties.SetVariant(static_cast<uint>(eType), pkProperties);
    }
    return *static_cast<Data::TypedVariantKeyedContainer*>(*pkPropertiesValue);
}

// Linux XP2 RVA 0x2bcaa90
int Instance::GetAdjacencyYield(GameCore::PlayerTypes ePlayer, GameCore::IDType cityID,
                                GameCore::DistrictTypes eDistrict, GameCore::YieldTypes eYield) const {
    return Rules::Yields::Get().GetAdjacencyYield(this, ePlayer, cityID, eDistrict, eYield);
}

// Linux XP2 RVA 0x2cc9e00
bool Instance::IsFlatlands() const {
    return !IsWater() && !IsHills() && !IsMountain();
}

} // namespace GameCore::Map::Plot
