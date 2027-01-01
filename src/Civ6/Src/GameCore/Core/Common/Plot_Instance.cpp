#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Area_Container.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Appeal.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Landmass_Container.h"

#include "Civ6/Src/GameCore/Core/Common/Map_FeaturePlots.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Region_Container.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"

#include "Civ6/Src/GameCore/Core/Common/Feature_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"

#include "Civ6/Src/GameCore/Core/Common/Improvement_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Map_Reflection.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"

#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"

#include "Civ6/Src/GameCore/Core/Common/Route_Instance.h"

#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"

#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"

#include "Civ6/Src/GameCore/Core/Common/Rules_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Yield.h"

#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

static constexpr const char* kSourceFile = C6_GAME_FILE(R"(Core\Common\Plot_Instance.cpp)", "Core/Common/Plot_Instance.cpp");

namespace Serialization {

 class IStream;

 class OStream;

} // namespace Serialization

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace Serialization {

template<unsigned int BITS>
class Bitfield {
    enum { BITS_PER_BYTE = 8, BYTE_COUNT = (BITS + BITS_PER_BYTE - 1) / BITS_PER_BYTE };
    uchar m_kBits[BYTE_COUNT];
    uint m_uiCount;
public:
    // XP2 declaration 0x2bcab00
    Bitfield();
    // XP2 declaration 0x2bcae90
    void Clear();
    // XP2 declaration 0x2bcab10
    void Add(bool bBit);
    bool GetAt(uint) const;
    // XP2 declaration 0x2bcac20
    bool GetNext();
    // XP2 declaration 0x2bcabb0
    void Read(::Serialization::IStream & loadFrom, uint uiBitsToRead);
    // XP2 declaration 0x2bcab50
    void Write(::Serialization::OStream & saveTo);
};

} // namespace Serialization

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"

#include "Civ6/Src/GameCore/Shared/Utilities.h"

#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"

#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"

#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/Shared/Random.h"

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"

#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"

#include "CivTech/Libs/Types/Types_FastDelegate.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/Types/Types_BlockAllocator.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"

#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"

#include "CivTech/Libs/Database/include/Database_Interfaces.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

namespace Data {

::Serialization::OStream& operator<<(::Serialization::OStream&, const TypedVariantMap&);

::Serialization::IStream& operator>>(::Serialization::IStream&, TypedVariantMap&);

} // namespace Data

// Linux XP2 RVA 0x2bc8450
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Map::Plot::Instance & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace Serialization {

// Linux XP2 RVA 0x2bc84b0
OStream& operator<<(OStream& stream, const GameCore::Map::Plot::Instance& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x2bc8800
IStream& operator>>(IStream& stream, GameCore::Map::Plot::Instance& value) {
    value.Read(stream, 6);
    return stream;
}

// Linux XP2 RVA 0x2bcab00
template<unsigned BITS>
Bitfield<BITS>::Bitfield() : m_uiCount(0) {
    Clear();
}

// Linux XP2 RVA 0x2bcae90
template<unsigned BITS>
void Bitfield<BITS>::Clear() {
    for (auto& byte : m_kBits) byte = 0;
}

// Linux XP2 RVA 0x2bcab10
template<unsigned BITS>
void Bitfield<BITS>::Add(bool bit) {
    auto& byte = m_kBits[m_uiCount / BITS_PER_BYTE];
    const unsigned mask = 1u << (m_uiCount % BITS_PER_BYTE);
    byte = static_cast<uchar>((byte & ~mask) | (bit ? mask : 0u));
    ++m_uiCount;
}

// Linux XP2 RVA 0x2bcac20
template<unsigned BITS>
bool Bitfield<BITS>::GetNext() {
    const unsigned index = m_uiCount++;
    return (m_kBits[index / BITS_PER_BYTE] & (1u << (index % BITS_PER_BYTE))) != 0;
}

// Linux XP2 RVA 0x2bcabb0
template<unsigned BITS>
void Bitfield<BITS>::Read(IStream& stream, uint bitsToRead) {
    Clear();
    const unsigned bytes = (bitsToRead + BITS_PER_BYTE - 1) / BITS_PER_BYTE;
    for (unsigned i = 0; i < bytes; ++i) {
        uchar byte;
        stream.operator>>(byte);
        if (i < BYTE_COUNT) m_kBits[i] = byte;
    }
    m_uiCount = 0;
}

// Linux XP2 RVA 0x2bcab50
template<unsigned BITS>
void Bitfield<BITS>::Write(OStream& stream) {
    for (unsigned i = 0; i < BYTE_COUNT; ++i) stream.operator<<(m_kBits[i]);
}

} // namespace Serialization

namespace GameCore::Map {

// Linux XP2 RVA 0x2bc8c70
Plot::Instance::Instance() : m_pkArea(nullptr), m_pkLandmass(nullptr), m_pkRegion(nullptr), m_pkProperties(nullptr) { Initialize(PlotCoord::INVALID_COORD, PlotCoord::INVALID_COORD); }

} // namespace GameCore::Map

namespace GameCore::Map::Plot {

// Linux XP2 RVA 0x2bc8d20
// Linux XP2 RVA 0x2bc8d50
Instance::~Instance() {
    delete m_pkProperties;
}

} // namespace GameCore::Map::Plot

namespace GameCore::Map {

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
    m_kConstants.m_eContinentType = static_cast<ContinentTypes>(-1);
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

// Linux XP2 RVA 0x2bc8c60
int Plot::Instance::GetSerializationVersion() {
    return 6;
}

} // namespace GameCore::Map

namespace GameCore::Map::Plot {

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

namespace GameCore::Map {

// Linux XP2 RVA 0x2bc8d90
int Plot::Instance::GetIndex() const {
    return Context::Globals::GetMap()->GetPlotIndex(m_kConstants.m_iX, m_kConstants.m_iY);
}

} // namespace GameCore::Map

namespace GameCore::Map::Plot {

// Linux XP2 RVA 0x2bc8db0
void Instance::SetOwner(GameCore::PlayerTypes owner, GameCore::Player::ComponentID::IDType city) {
    GameCore::PlayerTypes newOwner = owner;
    if (newOwner != static_cast<GameCore::PlayerTypes>(-1) && !GameCore::Player::Manager::Get().IsValid(newOwner))
        newOwner = static_cast<GameCore::PlayerTypes>(-1);

    if (GetOwner() != newOwner) {
        GameCore::Map::Instance* pkMap = Context::Globals::EditMap();
        GameCore::Map::Player::Visibility::Manager& kPlayerVisibility = pkMap->GetPlayerVisibility();
        const GameCore::PlayerTypes currentOwner = GetOwner();
        GameCore::Player::CityID kOldCityOwner;
        if (currentOwner != static_cast<GameCore::PlayerTypes>(-1)) {
            kOldCityOwner = GetCityAttributes().GetOwningCity();
            kPlayerVisibility.ChangeVisibilityCount(currentOwner, GetIndex(), -1,
                static_cast<GameCore::HiddenVisibilityTypes>(-1), true, false, -1, 1,
                GameCore::Player::ComponentID());
            for (int iI = 0; iI < 6; ++iI) {
                const auto* pkAdjacentPlot = pkMap->GetAdjacentPlot(GetLocation(), static_cast<DirectionTypes>(iI));
                if (pkAdjacentPlot)
                    kPlayerVisibility.ChangeVisibilityCount(currentOwner, pkAdjacentPlot->GetIndex(), -1,
                        static_cast<GameCore::HiddenVisibilityTypes>(-1), true, false, -1, 1,
                        GameCore::Player::ComponentID());
            }
        }

        const GameCore::PlotCoord kLocation = GetLocation();
        GameCore::Player::CityID kNewCityOwner;
        if (newOwner != static_cast<GameCore::PlayerTypes>(-1)) {
            static_cast<GameCore::Player::ComponentID&>(kNewCityOwner).Set(newOwner, city);
            EditCityAttributes().SetOwningCity(kNewCityOwner);
            GameCore::Reporting::Event::Send(
                0xf4fe1b62u, kLocation, static_cast<int>(currentOwner));
            GameCore::Game::GetInstance().GetSignals().OnPlotCityOwnershipChanged.Dispatch(
                kLocation, kNewCityOwner, kOldCityOwner);

            kPlayerVisibility.ChangeVisibilityCount(newOwner, GetIndex(), 1,
                static_cast<GameCore::HiddenVisibilityTypes>(-1), true, false, -1, 1,
                GameCore::Player::ComponentID());
            for (int iI = 0; iI < 6; ++iI) {
                if (pkMap->GetAdjacentPlot(GetLocation(), static_cast<DirectionTypes>(iI)))
                    kPlayerVisibility.ChangeVisibilityCount(newOwner, pkMap->GetAdjacentPlot(GetLocation(), static_cast<DirectionTypes>(iI))->GetIndex(), 1,
                        static_cast<GameCore::HiddenVisibilityTypes>(-1), true, false, -1, 1,
                        GameCore::Player::ComponentID());
            }
        } else {
            ClearCityAttributes();
            GameCore::Reporting::Event::Send(
                0xf4fe1b62u, GetLocation(), static_cast<int>(currentOwner));
            GameCore::Game::GetInstance().GetSignals().OnPlotCityOwnershipChanged.Dispatch(
                kLocation, kNewCityOwner, kOldCityOwner);
        }
    } else {
        if (newOwner == static_cast<GameCore::PlayerTypes>(-1)) return;
        if (GetCityAttributes().GetOwningCity().GetID() == city) return;
        GameCore::Player::CityID kOldCityOwner = GetCityAttributes().GetOwningCity();
        GameCore::Player::CityID kNewCityOwner(newOwner, city);
        EditCityAttributes().SetOwningCity(kNewCityOwner);
        GameCore::Reporting::Event::Send(
            0xf4fe1b62u, GetLocation(), static_cast<int>(newOwner));
        GameCore::Game::GetInstance().GetSignals().OnPlotCityOwnershipChanged.Dispatch(
            GetLocation(), kNewCityOwner, kOldCityOwner);
    }
}

// Linux XP2 RVA 0x2bc9260
void Instance::SetImprovementOwner(GameCore::PlayerTypes eOwner) {
    if (GetImprovementOwner() == eOwner) return;
    GameCore::Map::Instance* pkMap = Context::Globals::EditMap();
    GameCore::Map::Player::Visibility::Manager& kPlayerVisibility = pkMap->GetPlayerVisibility();
    const GameCore::PlayerTypes currentOwner = GetImprovementOwner();
    if (currentOwner != static_cast<GameCore::PlayerTypes>(-1)) {
        kPlayerVisibility.ChangeVisibilityCount(currentOwner, GetIndex(), -1,
            static_cast<GameCore::HiddenVisibilityTypes>(-1), true, false, -1, 1,
            GameCore::Player::ComponentID());
        for (int iI = 0; iI < 6; ++iI) {
            const auto* pkAdjacentPlot = pkMap->GetAdjacentPlot(GetLocation(), static_cast<DirectionTypes>(iI));
            if (pkAdjacentPlot)
                kPlayerVisibility.ChangeVisibilityCount(currentOwner, pkAdjacentPlot->GetIndex(), -1,
                    static_cast<GameCore::HiddenVisibilityTypes>(-1), true, false, -1, 1,
                    GameCore::Player::ComponentID());
        }
        GameCore::Player::Instance& kPlayer = Context::Globals::GetPlayer(currentOwner);
        GameCore::Player::Improvements& kPlayerImprovements = kPlayer.EditImprovements();
        kPlayerImprovements.RemoveImprovement(GetIndex());
        GameCore::Reporting::Event::Send(0xa625c726u,
            GetLocation(), static_cast<int>(currentOwner));
    }

    if (eOwner != static_cast<GameCore::PlayerTypes>(-1) && !GameCore::Player::Manager::Get().IsValid(eOwner))
        eOwner = static_cast<GameCore::PlayerTypes>(-1);
    m_kVariants.m_eImprovementOwner = static_cast<GameCore::Map::Plot::PackedPlayerType>(eOwner);
    if (eOwner != static_cast<GameCore::PlayerTypes>(-1)) {
        kPlayerVisibility.ChangeVisibilityCount(eOwner, GetIndex(), 1,
            static_cast<GameCore::HiddenVisibilityTypes>(-1), true, false, -1, 1,
            GameCore::Player::ComponentID());
        for (int iI = 0; iI < 6; ++iI) {
            const auto* pkAdjacentPlot = pkMap->GetAdjacentPlot(GetLocation(), static_cast<DirectionTypes>(iI));
            if (pkAdjacentPlot)
                kPlayerVisibility.ChangeVisibilityCount(eOwner, pkAdjacentPlot->GetIndex(), 1,
                    static_cast<GameCore::HiddenVisibilityTypes>(-1), true, false, -1, 1,
                    GameCore::Player::ComponentID());
        }
        GameCore::Player::Instance& kPlayer = Context::Globals::GetPlayer(eOwner);
        GameCore::Player::Improvements& kPlayerImprovements = kPlayer.EditImprovements();
        kPlayerImprovements.AddImprovement(GetIndex());
    }
    GameCore::Reporting::Event::Send(0xa625c726u,
        GetLocation(), static_cast<int>(eOwner));
}

// Linux XP2 RVA 0x2bc9510
int Instance::GetMovementCost() const {
    if (IsCity()) return Context::Globals::GetParameters()->CITY_MOVEMENT_COST();

    int iReturnValue = INT_MAX;

    const auto* pkTerrain = Definitions::GetTerrainDefinitions().At(static_cast<uint>(GetTerrainType()));
    if (pkTerrain) {
        iReturnValue = pkTerrain->GetMovementCost();

        FeatureTypes eFeature = GetFeatureType();
        if (eFeature != FeatureTypes::NO_FEATURE) {
            const auto* pkFeature = Definitions::GetFeatureDefinitions().At(static_cast<uint>(eFeature));
            if (pkFeature) {
                iReturnValue += pkFeature->GetMovementChange();
            }
        }

        ImprovementTypes eImprovement = GetImprovementType();
        if (eImprovement != ImprovementTypes::NO_IMPROVEMENT) {
            const auto* pkImprovement = Definitions::GetImprovementDefinitions().At(static_cast<uint>(eImprovement));
            if (pkImprovement) {
                iReturnValue += pkImprovement->GetMovementChange();
            }
        }
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2bc95d0
int Instance::GetDefenseModifier() const {
    int iDefenseModifier = 0;
    if (GetTerrainType() == GameCore::TerrainTypes::NO_TERRAIN) return iDefenseModifier;

    const auto pkTerrain = Definitions::GetTerrainDefinitions().At(static_cast<uint>(GetTerrainType()));
    int iTerrainMod = pkTerrain->GetDefenseModifier();
    if (iTerrainMod != 0) {
        iDefenseModifier = iTerrainMod;
    }

    FeatureTypes eFeature = GetFeatureType();
    if (eFeature != GameCore::FeatureTypes::NO_FEATURE) {
        const auto pkFeature = Definitions::GetFeatureDefinitions().At(static_cast<uint>(GetFeatureType()));
        int iFeatureMod = pkFeature->GetDefenseModifier();
        if (iFeatureMod != 0) {
            iDefenseModifier += iFeatureMod;
        }
    }
    return iDefenseModifier;
}

} // namespace GameCore::Map::Plot

namespace GameCore::Map {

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
    if (GetOwner() == static_cast<PlayerTypes>(-1)) return Rules::Appeal::Get().GetAppeal(this);
    return m_kVariants.m_iPlotAppeal;
}

// Linux XP2 RVA 0x2bc96f0
int Plot::Instance::GetCachedAppeal() const {
    return m_kVariants.m_iPlotAppeal;
}

// Linux XP2 RVA 0x2bc9700
void Plot::Instance::SetAppeal(int iAppeal) {
    m_kVariants.m_iPlotAppeal = iAppeal;
}

} // namespace GameCore::Map

namespace GameCore::Map::Plot {

// Linux XP2 RVA 0x2bc9710
bool Instance::IsCoastalLand(int iMinWaterSize) const {
    if (IsWater()) return false;
    if (-1 == iMinWaterSize)
        iMinWaterSize = Context::Globals::GetParameters()->OCEAN_MIN_WATER_SIZE();

    const auto* pkMap = Context::Globals::GetMap();
    for (int iI = 0; iI < 6; ++iI) {
        const auto* pAdjacentPlot = pkMap->GetAdjacentPlot(
            m_kConstants.m_iX, m_kConstants.m_iY, static_cast<DirectionTypes>(iI));
        if (!pAdjacentPlot || !pAdjacentPlot->IsWater() || pAdjacentPlot->IsImpassable())
            continue;
        if (iMinWaterSize <= 0) return true;
        const auto* pAdjacentBodyOfWater = pAdjacentPlot->GetLandmass();
        if (pAdjacentBodyOfWater &&
            pAdjacentBodyOfWater->GetPlotCount() >= iMinWaterSize) return true;
    }
    return false;
}

} // namespace GameCore::Map::Plot

namespace GameCore::Map {

// Linux XP2 RVA 0x2bc9820
GameCore::IDType Plot::Instance::GetAreaID() const {
    return GetArea()->GetID();
}

} // namespace GameCore::Map

namespace GameCore::Map::Plot {

// Linux XP2 RVA 0x2bc9830
bool Instance::IsAdjacentToArea(int iAreaID) const {
    const auto* map = Context::Globals::GetMap();
    for (int d = 0; d < 6; ++d) {
        const auto* plot = map->GetAdjacentPlot(
            m_kConstants.m_iX, m_kConstants.m_iY, static_cast<DirectionTypes>(d));
        if (plot && plot->GetArea()->GetID() == iAreaID) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2bc98a0
bool Instance::SharesAdjacentArea(const GameCore::Map::Plot::Instance* pPlot) const {
    int iLastArea = -1;
    const auto* pkMap = Context::Globals::GetMap();
    for (int iI = 0; iI < 6; ++iI) {
        const auto* pAdjacentPlot = pkMap->GetAdjacentPlot(
            m_kConstants.m_iX, m_kConstants.m_iY, static_cast<DirectionTypes>(iI));
        if (pAdjacentPlot) {
            const int iCurrArea = pAdjacentPlot->GetArea()->GetID();
            if (iCurrArea != iLastArea) {
                if (pPlot->IsAdjacentToArea(iCurrArea)) return true;
                iLastArea = iCurrArea;
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2bc9930
bool Instance::IsAdjacent(const GameCore::Map::Plot::Instance* pPlot) const {
    if (!pPlot) return false;

    const auto* pkMap = Context::Globals::GetMap();
    for (int iI = 0; iI < 6; ++iI) {
        const auto* pAdjacentPlot = pkMap->GetAdjacentPlot(
            m_kConstants.m_iX, m_kConstants.m_iY, static_cast<DirectionTypes>(iI));
        if (pAdjacentPlot == pPlot) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2bc9990
bool Instance::IsAdjacentToLand() const {
    const auto* pkMap = Context::Globals::GetMap();
    for (int iI = 0; iI < 6; ++iI) {
        const auto* pAdjacentPlot = pkMap->GetAdjacentPlot(
            m_kConstants.m_iX, m_kConstants.m_iY, static_cast<DirectionTypes>(iI));
        if (pAdjacentPlot && !pAdjacentPlot->IsWater()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2bc97d0
bool Instance::IsWater() const {
    const uint16 eTerrain = static_cast<uint16>(m_kConstants.m_eTerrainType);
    if (static_cast<uint16>(eTerrain - 0x0fu) > 1u) {
        const auto* pkTerrain = Definitions::GetTerrainDefinitions().At(
            static_cast<uint>(GetTerrainType()));
        if (pkTerrain) return pkTerrain->IsWater();
        return false;
    }
    return true;
}

// Linux XP2 RVA 0x2bc99f0
bool Instance::IsShallowWater() const {
    if (!IsWater()) return false;
    const auto* pkTerrain = Definitions::GetTerrainDefinitions().At(
        static_cast<uint>(GetTerrainType()));
    if (pkTerrain) return pkTerrain->IsShallowWater();
    return false;
}

// Linux XP2 RVA 0x2bc9a40
bool Instance::IsHills() const {
    const GameCore::TerrainTypes eTerrain = GetTerrainType();
    const auto* pkTerrain = Definitions::GetTerrainDefinitions().At(
        static_cast<uint>(eTerrain));
    if (pkTerrain) return pkTerrain->IsHills();
    return false;
}

// Linux XP2 RVA 0x2bc9a70
bool Instance::IsAdjacentToShallowWater() const {
    const auto* pkMap = Context::Globals::GetMap();
    for (int iI = 0; iI < 6; ++iI) {
        const auto* plot = pkMap->GetAdjacentPlot(
            m_kConstants.m_iX, m_kConstants.m_iY, static_cast<DirectionTypes>(iI));
        if (plot && plot->IsShallowWater()) return true;
    }
    return false;
}

} // namespace GameCore::Map::Plot

namespace GameCore::Map {

// Linux XP2 RVA 0x2bc9ad0
bool Plot::Instance::IsAllowImpassableMovement() const {
    return false;
}

// Linux XP2 RVA 0x2bc9ae0
bool Plot::Instance::IsLake() const {
    if (m_pkLandmass) return m_pkLandmass->IsLake();
    return false;
}

} // namespace GameCore::Map

namespace GameCore::Map::Plot {

// Linux XP2 RVA 0x2bc9b00
bool Instance::IsFreshWater() const {
    if (IsWater() || IsImpassable() || IsMountain()) return false;
    if (IsRiver()) return true;
    const auto* map = Context::Globals::GetMap();
    for (int dx = -1; 1 >= dx; ++dx) {
        for (int dy = -1; dy <= 1; ++dy) {
            const auto* plot = map->GetPlotFromDeltaWithRangeCheck(GetLocation(), dx, dy, 1);
            if (plot) {
                if (plot->IsLake()) return true;
                const auto feature = plot->GetFeatureType();
                if (feature != FeatureTypes::NO_FEATURE &&
                    Definitions::GetFeatureDefinitions().At(static_cast<uint>(feature))->IsAddsFreshWater())
                    return true;
            }
        }
    }
    return false;
}

} // namespace GameCore::Map::Plot

namespace GameCore::Map {

// Linux XP2 RVA 0x2bc9d40
void Plot::Instance::UpdateRiverCrossing() {
    for (int i = 0; i < 6; ++i) UpdateRiverCrossing(static_cast<DirectionTypes>(i));
}

// Linux XP2 RVA 0x2bc9d30
void Plot::Instance::ChangeRiverCrossingCount(int iChange) {
    m_kConstants.m_iRiverCrossingCount += iChange;
}

} // namespace GameCore::Map

namespace GameCore::Map::Plot {

// Linux XP2 RVA 0x2bc9d70
bool Instance::IsRiverCrossingFlowClockwise(GameCore::DirectionTypes eDirection) const {
    switch (eDirection) {
    case static_cast<DirectionTypes>(0): {
        const auto* pAdjacentPlot = Context::Globals::GetMap()->GetAdjacentPlot(
            m_kConstants.m_iX, m_kConstants.m_iY, static_cast<DirectionTypes>(0));
        if (pAdjacentPlot) return pAdjacentPlot->GetRiverSWFlowDirection() == static_cast<FlowDirectionTypes>(2);
        return false;
    }
    case static_cast<DirectionTypes>(1): return GetRiverEFlowDirection() == static_cast<FlowDirectionTypes>(3);
    case static_cast<DirectionTypes>(2): return GetRiverSEFlowDirection() == static_cast<FlowDirectionTypes>(4);
    case static_cast<DirectionTypes>(3): return GetRiverSWFlowDirection() == static_cast<FlowDirectionTypes>(5);
    case static_cast<DirectionTypes>(4): {
        const auto* pAdjacentPlot = Context::Globals::GetMap()->GetAdjacentPlot(
            m_kConstants.m_iX, m_kConstants.m_iY, static_cast<DirectionTypes>(4));
        if (pAdjacentPlot) return pAdjacentPlot->GetRiverEFlowDirection() == static_cast<FlowDirectionTypes>(0);
        return false;
    }
    case static_cast<DirectionTypes>(5): {
        const auto* pAdjacentPlot = Context::Globals::GetMap()->GetAdjacentPlot(
            m_kConstants.m_iX, m_kConstants.m_iY, static_cast<DirectionTypes>(5));
        if (pAdjacentPlot) return pAdjacentPlot->GetRiverSEFlowDirection() == static_cast<FlowDirectionTypes>(1);
        return false;
    }
    default: return false;
    }
}

} // namespace GameCore::Map::Plot

namespace GameCore::Map {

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

} // namespace GameCore::Map

namespace GameCore::Map::Plot {

// Linux XP2 RVA 0x2bc9e80
bool Instance::IsRiverSide() const {
    const GameCore::PlotCoord kSourceCoord = GetLocation();
    const auto* pkMap = Context::Globals::GetMap();
    for (int iI = 0; iI < 6; ++iI) {
        const auto* pAdjacentPlot = pkMap->GetAdjacentPlot(
            m_kConstants.m_iX, m_kConstants.m_iY, static_cast<DirectionTypes>(iI));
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
            m_kConstants.m_iX, m_kConstants.m_iY, static_cast<DirectionTypes>(iI));
        if (pAdjacentPlot && pAdjacentPlot->IsRiver()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2bc9f80
bool Instance::IsRiverConnection(GameCore::DirectionTypes eDirection) const {
    switch (eDirection) {
    case DirectionTypes::DIRECTION_NORTHEAST:
        return IsRiverCrossing(DirectionTypes::DIRECTION_NORTHWEST) ||
               IsRiverCrossing(DirectionTypes::DIRECTION_EAST);
    case DirectionTypes::DIRECTION_EAST:
        return IsRiverCrossing(DirectionTypes::DIRECTION_NORTHEAST) ||
               IsRiverCrossing(DirectionTypes::DIRECTION_SOUTHEAST);
    case DirectionTypes::DIRECTION_SOUTHEAST:
        return IsRiverCrossing(DirectionTypes::DIRECTION_EAST) ||
               IsRiverCrossing(DirectionTypes::DIRECTION_SOUTHWEST);
    case DirectionTypes::DIRECTION_SOUTHWEST:
        return IsRiverCrossing(DirectionTypes::DIRECTION_SOUTHEAST) ||
               IsRiverCrossing(DirectionTypes::DIRECTION_WEST);
    case DirectionTypes::DIRECTION_WEST:
        return IsRiverCrossing(DirectionTypes::DIRECTION_NORTHWEST) ||
               IsRiverCrossing(DirectionTypes::DIRECTION_SOUTHWEST);
    case DirectionTypes::DIRECTION_NORTHWEST:
        return IsRiverCrossing(DirectionTypes::DIRECTION_NORTHEAST) ||
               IsRiverCrossing(DirectionTypes::DIRECTION_WEST);
    default:
        return false;
    }
}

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

} // namespace GameCore::Map::Plot

namespace GameCore::Map {

// Linux XP2 RVA 0x2bca190
void Plot::Instance::UpdateCliffCrossing() {
    for (int i = 0; i < 6; ++i) UpdateCliffCrossing(static_cast<DirectionTypes>(i));
}

// Linux XP2 RVA 0x2bca1c0
const GameCore::Map::Area::Instance * Plot::Instance::GetNearestLandArea() const {
    const auto* plot = GetNearestLandPlot();
    return plot ? plot->GetArea() : nullptr;
}

// Linux XP2 RVA 0x2bca1e0
const GameCore::Map::Plot::Instance * Plot::Instance::GetNearestLandPlot() const {
    return GetNearestLandPlot(0);
}

} // namespace GameCore::Map

namespace GameCore::Map::Plot {

// Linux XP2 RVA 0x2bca1f0
const GameCore::Map::Plot::Instance* Instance::GetNearestLandPlot(int iDistance) const {
    const auto* pkMap = Context::Globals::GetMap();
    if (iDistance > pkMap->GetGridHeight() && iDistance > pkMap->GetGridWidth()) return nullptr;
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

// Linux XP2 RVA 0x2bca350
bool Instance::IsAdjacentOwned() const {
    const auto* map = Context::Globals::GetMap();
    for (int d = 0; d < 6; ++d) {
        const auto* plot = map->GetAdjacentPlot(
            m_kConstants.m_iX, m_kConstants.m_iY, static_cast<DirectionTypes>(d));
        if (plot && plot->GetOwner() != static_cast<PlayerTypes>(-1)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2bca3b0
bool Instance::IsAdjacentPlayer(GameCore::PlayerTypes ePlayer, bool bLandOnly) const {
    const auto* pkMap = Context::Globals::GetMap();
    for (int iI = 0; iI < 6; ++iI) {
        const auto* pAdjacentPlot = pkMap->GetAdjacentPlot(
            m_kConstants.m_iX, m_kConstants.m_iY, static_cast<DirectionTypes>(iI));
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
            m_kConstants.m_iX, m_kConstants.m_iY, static_cast<DirectionTypes>(iI));
        if (pAdjacentPlot && pAdjacentPlot->GetOwner() != static_cast<PlayerTypes>(-1) &&
            pAdjacentPlot->GetOwner() != ePlayer) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2bca4a0
bool Instance::IsAdjacentNotOwnedByPlayer(GameCore::PlayerTypes ePlayer) const {
    const auto* pkMap = Context::Globals::GetMap();
    for (int iI = 0; iI < 6; ++iI) {
        const auto* pAdjacentPlot = pkMap->GetAdjacentPlot(
            m_kConstants.m_iX, m_kConstants.m_iY, static_cast<DirectionTypes>(iI));
        if (pAdjacentPlot && pAdjacentPlot->GetOwner() != ePlayer) return true;
    }
    return false;
}

} // namespace GameCore::Map::Plot

namespace GameCore::Map {

// Linux XP2 RVA 0x2bca500
bool Plot::Instance::HasSpecialImprovement() const {
    return false;
}

} // namespace GameCore::Map

namespace GameCore::Map::Plot {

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
        const auto* plot = pkMap->GetAdjacentPlot(
            m_kConstants.m_iX, m_kConstants.m_iY, static_cast<DirectionTypes>(iI));
        if (plot && plot->GetImprovementType() == eImprovement) ++iReturnValue;
    }
    return iReturnValue;
}

} // namespace GameCore::Map::Plot

namespace GameCore::Map {

// Linux XP2 RVA 0x2bca600
void Plot::Instance::SetResourceCount(int iAmount) {
    m_kVariants.m_iResourceNum = iAmount;
}

// Linux XP2 RVA 0x2bca610
void Plot::Instance::ChangeResourceCount(int iChange) {
    SetResourceCount(GetResourceCount() + iChange);
}

} // namespace GameCore::Map

namespace GameCore::Map::Plot {

// Linux XP2 RVA 0x2bca640
bool Instance::IsNaturalWonder() const {
    const GameCore::FeatureTypes eFeature = GetFeatureType();
    if (eFeature == GameCore::FeatureTypes::NO_FEATURE) return false;
    const auto* pkFeature = Definitions::GetFeatureDefinitions().At(static_cast<uint>(eFeature));
    if (pkFeature) return pkFeature->IsNaturalWonder();
    return false;
}

// Linux XP2 RVA 0x2bca670
bool Instance::IsForcedWorkedState() const {
    if (GetImprovementType() == GameCore::ImprovementTypes::NO_IMPROVEMENT) return false;
    const auto& properties = GetImprovement().GetProperties();
    const Data::TypedVariant* pProp = properties.FindVariant(0xd4c291d2u);
    const int value = pProp ? static_cast<int>(*pProp) : 0;
    return value != 0;
}

// Linux XP2 RVA 0x2bca6f0
int Instance::GetWorkerCount() const {
    GameCore::Player::CityID kEntry = GetCityAttributes().GetWorkingCity();
    if (!kEntry.IsValid()) return 0;
    const GameCore::Player::Instance& kPlayer = Context::Globals::GetPlayer(kEntry.GetOwner());
    const GameCore::City::Instance* pWorkingCity = kPlayer.GetCities().Find(kEntry.GetID());
    return pWorkingCity ? pWorkingCity->GetCitizens().GetPlotWorkers(this) : 0;
}

} // namespace GameCore::Map::Plot

namespace GameCore::Map {

// Linux XP2 RVA 0x2bca780
const GameCore::Map::Plot::CityAttributes & Plot::Instance::GetCityAttributes() const {
    return CityPlots::GetAttributes(m_iCityAttributeIndex);
}

// Linux XP2 RVA 0x2bca790
GameCore::Map::Plot::CityAttributes & Plot::Instance::EditCityAttributes() {
    if (!m_iCityAttributeIndex) m_iCityAttributeIndex = CityPlots::AllocateAttributes();
    return CityPlots::EditAttributes(m_iCityAttributeIndex);
}

// Linux XP2 RVA 0x2bca7b0
bool Plot::Instance::HasCityAttributes() const {
    return m_iCityAttributeIndex != 0;
}

// Linux XP2 RVA 0x2bca7c0
void Plot::Instance::ClearCityAttributes() {
    CityPlots::DeallocateAttributes(m_iCityAttributeIndex);
    m_iCityAttributeIndex = 0;
}

// Linux XP2 RVA 0x2bca7e0
void Plot::Instance::InitializeCityAttributes() {
    m_iCityAttributeIndex = 0;
}

// The shared fallback for plots without a property map (XP2 0x3c066e0).
static Data::TypedVariantMap ms_kEmptyMap;

} // namespace GameCore::Map

namespace GameCore::Map::Plot {

// Linux XP2 RVA 0x2bca7f0
const Instance::PropertyMap& Instance::GetDynamicProperties() const {
    if (m_pkProperties) return *m_pkProperties;
    return GameCore::Map::ms_kEmptyMap;
}

// Linux XP2 RVA 0x2bca810
const Instance::PropertyMap& Instance::GetDynamicProperties(GameCore::Map::Properties::Types eType) const {
    if (eType == Properties::Dynamic) {
        return GetDynamicProperties();
    } else {
        const Data::TypedVariant& kValue = GetDynamicProperties().GetVariant(static_cast<uint>(eType));
        const PropertyMap* pkProperties = kValue;
        if (pkProperties != nullptr) {
            return *pkProperties;
        }
    }
    return ms_kEmptyMap;
}

// Linux XP2 RVA 0x2bca850
Instance::PropertyMap& Instance::EditDynamicProperties() {
    if (!m_pkProperties) {
        m_pkProperties = new (Platform::GetMemBlockType(),
            kSourceFile,
            0x659, 0x33, 0) Data::TypedVariantMap();
    }
    return *m_pkProperties;
}

// Linux XP2 RVA 0x2bca8d0
Instance::PropertyMap& Instance::EditDynamicProperties(GameCore::Map::Properties::Types eType) {
    Data::TypedVariant* pkPropertiesValue =
        EditDynamicProperties().FindVariant(static_cast<uint>(eType));
    if (!pkPropertiesValue) {
        pkPropertiesValue = EditDynamicProperties().SetVariant(static_cast<uint>(eType),
            new (Platform::GetMemBlockType(),
                 kSourceFile,
                 0x666, 0x33, 0) Data::TypedVariantMap(
                     GameCore::Map::GetInstance().GetPropertyValueManager()));
    }
    return *static_cast<Data::TypedVariantKeyedContainer*>(*pkPropertiesValue);
}

} // namespace GameCore::Map::Plot

namespace GameCore::Map {

// Linux XP2 RVA 0x2bca9a0
GameCore::TerrainClassTypes Plot::Instance::GetTerrainClassType() const {
    return Map::GetTerrainClassType(GetTerrainType());
}

// Linux XP2 RVA 0x2bca9b0
const GameCore::Map::FeatureLayout * Plot::Instance::GetFeatureLayout() const {
    return Map::GetInstance().GetFeaturePlots().GetLayoutIndex(GetFeatureLayoutIndex());
}

} // namespace GameCore::Map

namespace GameCore::Map::Plot {

// Linux XP2 RVA 0x2bc84a0
AutoVariableString Instance::toString() const {
    AutoVariableString text;
    return text;
}

} // namespace GameCore::Map::Plot

namespace GameCore::Map {

// Linux XP2 RVA 0x2bca9f0
const GameCore::Map::Feature::Instance Plot::Instance::GetFeature() const {
    return Feature::Instance(const_cast<Instance*>(this));
}

// Linux XP2 RVA 0x2bcaa10
GameCore::Map::Feature::Instance Plot::Instance::EditFeature() {
    return Feature::Instance(this);
}

} // namespace GameCore::Map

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

// Linux XP2 RVA 0x2bcaa90
int Instance::GetAdjacencyYield(GameCore::PlayerTypes ePlayer, GameCore::IDType cityID,
                                GameCore::DistrictTypes eDistrict, GameCore::YieldTypes eYield) const {
    return Rules::Yields::Get().GetAdjacencyYield(this, ePlayer, cityID, eDistrict, eYield);
}

} // namespace GameCore::Map::Plot

namespace GameCore::Map {

// Linux XP2 RVA 0x2bc9c00
bool Plot::Instance::IsCanyon() const {
    return false;
}

// Linux XP2 RVA 0x2bcaad0
const GameCore::Map::IInstance & Plot::Instance::GetMap() const {
    return Map::GetInstance();
}

// Linux XP2 RVA 0x2bcaae0
GameCore::Map::IInstance & Plot::Instance::EditMap() {
    return Map::EditInstance();
}

} // namespace GameCore::Map

namespace GameCore::Map::Plot {

void Instance::UpdateRiverCrossing(GameCore::DirectionTypes eIndex) {
    const auto* pPlot = Context::Globals::GetMap()->GetAdjacentPlot(
        m_kConstants.m_iX, m_kConstants.m_iY, eIndex);
    bool bValid = false;
    if (!pPlot || (!pPlot->IsWater() && !IsWater())) {
        switch (eIndex) {
        case static_cast<DirectionTypes>(0):
            if (pPlot) bValid = pPlot->IsNEOfRiver();
            break;
        case static_cast<DirectionTypes>(1): bValid = IsWOfRiver(); break;
        case static_cast<DirectionTypes>(2): bValid = IsNWOfRiver(); break;
        case static_cast<DirectionTypes>(3): bValid = IsNEOfRiver(); break;
        case static_cast<DirectionTypes>(4):
            if (pPlot) bValid = pPlot->IsWOfRiver();
            break;
        case static_cast<DirectionTypes>(5):
            if (pPlot) bValid = pPlot->IsNWOfRiver();
            break;
        default: break;
        }
    }
    if (bValid != IsRiverCrossing(eIndex)) {
        const char iFlowMask = static_cast<char>(1u << static_cast<uint>(eIndex));
        if (bValid) {
            m_kConstants.m_cRiverCrossing |= iFlowMask;
            ChangeRiverCrossingCount(1);
        } else {
            m_kConstants.m_cRiverCrossing &= ~iFlowMask;
            ChangeRiverCrossingCount(-1);
        }
    }
}

void Instance::UpdateCliffCrossing(GameCore::DirectionTypes eIndex) {
    bool bValid = false;
    const auto* pPlot = Context::Globals::GetMap()->GetAdjacentPlot(
        m_kConstants.m_iX, m_kConstants.m_iY, eIndex);
    if (pPlot) {
        if (pPlot->IsWater() != IsWater()) {
            switch (eIndex) {
            case static_cast<DirectionTypes>(0): bValid = pPlot->IsNEOfCliff(); break;
            case static_cast<DirectionTypes>(1): bValid = IsWOfCliff(); break;
            case static_cast<DirectionTypes>(2): bValid = IsNWOfCliff(); break;
            case static_cast<DirectionTypes>(3): bValid = IsNEOfCliff(); break;
            case static_cast<DirectionTypes>(4): bValid = pPlot->IsWOfCliff(); break;
            case static_cast<DirectionTypes>(5): bValid = pPlot->IsNWOfCliff(); break;
            default: break;
            }
        }
        if (IsCliffCrossing(eIndex) != bValid) {
            const char iCliffMask = static_cast<char>(1u << static_cast<uint>(eIndex));
            if (bValid) m_kConstants.m_cCliffCrossing |= iCliffMask;
            else m_kConstants.m_cCliffCrossing &= static_cast<char>(~iCliffMask);
        }
    }
}

} // namespace GameCore::Map::Plot

template class Serialization::Bitfield<24>;

template class Serialization::Bitfield<9>;
