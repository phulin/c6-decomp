#pragma once

#include "Civ6/Src/GameCore/XP2/Target/Target_Map_Instance.h"

#include <EASTL/functional.h>
#include <EASTL/map.h>
#include <EASTL/vector.h>

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Map::Feature {

using NamedVolcanoTypesVector = eastl::vector<GameCore::NamedVolcanoTypes, eastl::allocator>;

using PlotIndexVector = eastl::vector<int, eastl::allocator>;

struct ExtraYield {
    GameCore::YieldTypes m_eYield;
    int m_iAmount;
};

} // namespace GameCore::Map::Feature

namespace GameCore::Map::Feature { struct ExtraYield; }

namespace GameCore::Map::Feature {

using ExtraYieldList = eastl::vector<GameCore::Map::Feature::ExtraYield, eastl::allocator>;

} // namespace GameCore::Map::Feature

class AutoVariableString;

namespace GameCore::Map::Feature {

class FeatureYields {
public:
    int m_iPlotIndex;
    GameCore::Map::Feature::ExtraYieldList m_aExtraYields;
    // XP2 declaration 0x2dd9890
    AutoVariableString toString() const;
};

} // namespace GameCore::Map::Feature

namespace GameCore::Map::Feature { class FeatureYields; }

namespace GameCore::Map::Feature {

using PlotYieldList = eastl::vector<GameCore::Map::Feature::FeatureYields, eastl::allocator>;

} // namespace GameCore::Map::Feature

namespace GameCore::Definition { class Yield; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

namespace GameCore::Map::Feature {

using ExtraYieldIndexList = GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>;

} // namespace GameCore::Map::Feature

class AutoVariableString;

namespace GameCore::Map::Feature {

struct Ice {
    int m_iPlotIndex;
    GameCore::RandomEventTypes m_eIceLossEvent;
    // XP2 declaration 0x2dd98e0
    AutoVariableString toString() const;
    // XP2 declaration 0x2dd9840
    Ice();
};

struct Eruption {
    int m_iTurn;
    int m_iDuration;
    GameCore::RandomEventSeverityTypes m_eSeverity;
    // XP2 declaration 0x2dd9750
    Eruption();
};

} // namespace GameCore::Map::Feature

namespace GameCore::Map::Feature { struct Eruption; }

namespace GameCore::Map::Feature {

using EruptionList = eastl::vector<GameCore::Map::Feature::Eruption, eastl::allocator>;

class IVolcano {
public:
    // XP2 declaration 0x2dd9c20
    // XP2 declaration 0x2dd9c30
    virtual ~IVolcano() = default;
    virtual bool IsNaturalWonder() const = 0;
    virtual bool IsActive() const = 0;
    virtual bool IsErupting(GameCore::RandomEventSeverityTypes *, int *) const = 0;
    virtual int GetEruptions(GameCore::RandomEventSeverityTypes) const = 0;
};

} // namespace GameCore::Map::Feature

class AutoVariableString;
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Map::Feature { class Volcano; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Map::Feature::Volcano &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Map::Feature::Volcano &);
}

namespace GameCore::Map::Feature {

class Volcano : public GameCore::Map::Feature::IVolcano {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Map::Feature::Volcano &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Map::Feature::Volcano &);
public:
    GameCore::NamedVolcanoTypes m_eVolcano;
    int m_iPlotIndex;
    uint m_uiDiscoveringCivHash;
    int m_iTurnActive;
    ::String::Basic m_szCustomName;
    GameCore::Map::Feature::EruptionList m_aEruptions;
private:
    GameCore::Map::Feature::PlotIndexVector m_affectedPlots;
    eastl::vector<FixedPointT<8>, eastl::allocator> m_eruptionPeriodsBySeverity;
    eastl::vector<FixedPointT<8>, eastl::allocator> m_eruptionChanceBySeverity;
public:
    // XP2 declaration 0x2dd9a40
    virtual bool IsNaturalWonder() const;
    // XP2 declaration 0x2dd9a50
    virtual bool IsActive() const;
    // XP2 declaration 0x2dd2670
    virtual bool IsErupting(GameCore::RandomEventSeverityTypes * pSeverityOut, int * piRemainingTurns) const;
    // XP2 declaration 0x2dd2150
    virtual int GetEruptions(GameCore::RandomEventSeverityTypes eSeverity) const;
    // XP2 declaration 0x2dd1e90
    void StoreVolcanoData();
    // XP2 declaration 0x2a13670
    const GameCore::Map::Feature::PlotIndexVector & GetAffectedPlots() const;
    // XP2 declaration 0x2dd9610
    const eastl::vector<FixedPointT<8>, eastl::allocator> & GetEruptionPeriods() const;
    // XP2 declaration 0x2dd21a0
    void SetErupting(const GameCore::Map::Feature::Eruption & kEruption);
    // XP2 declaration 0x2dd2410
    void DoTurn(int iCurrentTurn);
    // XP2 declaration 0x2dd9940
    AutoVariableString toString() const;
};

} // namespace GameCore::Map::Feature

class AutoVariableString;

namespace GameCore::Map::Feature {

class NaturalWonderVolcano : public GameCore::Map::Feature::IVolcano {
public:
    GameCore::FeatureTypes m_eNaturalWonderVolcano;
    GameCore::Map::Feature::PlotIndexVector m_aPlotIndices;
    GameCore::Map::Feature::EruptionList m_aEruptions;
    // XP2 declaration 0x2dd9a80
    virtual bool IsNaturalWonder() const;
    // XP2 declaration 0x2dd9a90
    virtual bool IsActive() const;
    // XP2 declaration 0x2dd29e0
    virtual bool IsErupting(GameCore::RandomEventSeverityTypes * pSeverityOut, int * piRemainingTurns) const;
    // XP2 declaration 0x2dd26e0
    virtual int GetEruptions(GameCore::RandomEventSeverityTypes eSeverity) const;
    // XP2 declaration 0x2dd2730
    void SetErupting(const GameCore::Map::Feature::Eruption & kEruption);
    // XP2 declaration 0x2dd2880
    void DoTurn(int iCurrentTurn);
    // XP2 declaration 0x2dd99d0
    AutoVariableString toString() const;
};

} // namespace GameCore::Map::Feature

namespace GameCore::Map::Feature { class IVolcano; }
namespace GameCore { struct PlotCoord; }
namespace Localization { class String; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"

namespace GameCore::Map::Feature {

class IManager {
public:
    virtual bool IsVolcano(int) const = 0;
    virtual uint GetNumVolcanoes() const = 0;
    virtual uint GetNumNaturalWonderVolcanoes() const = 0;
    virtual GameCore::NamedVolcanoTypes GetVolcanoTypeAtIndex(uint) const = 0;
    virtual GameCore::NamedVolcanoTypes GetVolcanoType(int) const = 0;
    virtual GameCore::Map::Feature::NamedVolcanoTypesVector GetVolcanosEffecting(int) const = 0;
    virtual Localization::String GetVolcanoName(int) const = 0;
    virtual Localization::String GetVolcanoName(GameCore::NamedVolcanoTypes) const = 0;
    virtual GameCore::PlotCoord GetVolcanoLocation(GameCore::NamedVolcanoTypes) const = 0;
    virtual const GameCore::Map::Feature::IVolcano * GetVolcanoAt(int) const = 0;
    virtual int GetPercentVolcanoesActive() const = 0;
    virtual int GetNumActiveVolcanoes() const = 0;
    virtual int GetTotalVolcanoes() const = 0;
    virtual int GetNumNormalVolcanoes(bool) const = 0;
    virtual int GetNumEruptions() const = 0;
    virtual bool CanSufferEruption(int) const = 0;
    virtual bool IsActive(int) const = 0;
    virtual bool IsErupting(int, GameCore::RandomEventSeverityTypes *, int *) const = 0;
    virtual bool IsAffectedByEruption(int, GameCore::RandomEventSeverityTypes *, int *) const = 0;
    virtual GameCore::FixedPoint GetVolcanicPeriod(int, int) const = 0;
};

} // namespace GameCore::Map::Feature

namespace GameCore::Definition { class Yield; }
namespace GameCore::Game { struct HistoricalEvent; }
namespace GameCore::Game { struct PossibleEvent; }
namespace GameCore::Map::Feature { class IVolcano; }
namespace GameCore::Map { class IInstance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::XP2::Map { class Instance; }
namespace Localization { class String; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Map_ComponentAccessor.h"

#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.h"

#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Map::Feature {

class Manager : public GameCore::Map::Component::IInstance, public GameCore::Map::Feature::IManager {
    using VolcanoIdList = eastl::vector<int, eastl::allocator>;
    using VolcanoPlotToIndexMap = eastl::map<int, unsigned int, eastl::less<int>, eastl::allocator>;
protected:
    static uint ms_uiComponentIndex;
    FAutoArchiveClassContainer<GameCore::Map::Feature::Manager> m_syncArchive;
    FAutoVariable<GameCore::Map::SparsePlotData<GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> >, GameCore::Map::Feature::Manager> m_aPlotExtraYields;
    FAutoVariable<eastl::vector<GameCore::Map::Feature::Volcano, eastl::allocator>, GameCore::Map::Feature::Manager> m_aVolcanoes;
    FAutoVariable<eastl::vector<GameCore::Map::Feature::NaturalWonderVolcano, eastl::allocator>, GameCore::Map::Feature::Manager> m_aNaturalWonderVolcanoes;
    FAutoVariable<GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >, GameCore::Map::Feature::Manager> m_aVolcanoPlots;
    FAutoVariable<eastl::vector<GameCore::Map::Feature::Ice, eastl::allocator>, GameCore::Map::Feature::Manager> m_aIcePlots;
    const uint NW_VOLCANO_FLAG;
    GameCore::Map::Feature::Manager::VolcanoPlotToIndexMap m_mVolcanoes;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_VolcanoAdjacentTiles;
public:
    // XP2 declaration 0x2dd2a50
    static const GameCore::Map::Feature::Manager & Get();
    // XP2 declaration 0x2dd2a70
    static const GameCore::Map::Feature::Manager & Get(const GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2dd2a90
    static const GameCore::Map::Feature::Manager & Get(const GameCore::Map::IInstance & kParent);
    // XP2 declaration 0x2dd2ab0
    static GameCore::Map::Feature::Manager & Edit();
    // XP2 declaration 0x2dd2ad0
    static GameCore::Map::Feature::Manager & Edit(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2dd2af0
    static GameCore::Map::Feature::Manager & Edit(GameCore::Map::IInstance & kParent);
    // XP2 declaration 0x2dd2b10
    static void RegisterComponent(const char * pszComponentID, GameCore::Map::CreateComponentFunc kFunc);
    // XP2 declaration 0x2dd2b80
    static GameCore::Map::Feature::Manager * CreateComponent(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2dd2c00
    Manager(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2dd2ea0
    virtual void Initialize(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2dd2eb0
    virtual void Uninitialize();
    // XP2 declaration 0x2dd2ec0
    virtual void Reset();
    // XP2 declaration 0x2dd3610
    virtual void DoTurn();
    // XP2 declaration 0x2dd91a0
    const GameCore::XP2::Map::Instance & GetParent() const;
    GameCore::XP2::Map::Instance & EditParent();
    // XP2 declaration 0x2dd2fd0
    virtual bool Read(::Serialization::IStream & loadFrom, uint uiBlockSize);
    // XP2 declaration 0x2dd35a0
    virtual bool Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2dd36f0
    void AddPlotYield(int iPlotIndex, GameCore::YieldTypes eYield, int iAmount);
    // XP2 declaration 0x2dd39b0
    int GetPlotYield(int iPlotIndex, GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2dd39d0
    void RemovePlotYield(int iPlotIndex, GameCore::YieldTypes eYield, int iReductionAmount);
    // XP2 declaration 0x2dd3c90
    int ComputePlotYieldDrop(int iPlotIndex, GameCore::YieldTypes eYield, int iPercentChance);
    // XP2 declaration 0x2dd3d50
    int DropAllYields(int iPlotIndex, int iPercentChance);
    // XP2 declaration 0x2dd3dd0
    void AddVolcano(int iPlotIndex);
    // XP2 declaration 0x2dd3eb0
    void DiscoverVolcano(int iPlotIndex, GameCore::CivilizationTypes eDiscoveringCiv);
    // XP2 declaration 0x2dd4200
    void SetVolcanoActive(bool bMustBeNamed);
    // XP2 declaration 0x2dd45d0
    void SetVolcanoInactive(bool bMustBeNamed);
    // XP2 declaration 0x2dd4990
    int PopulatePossibleEvents(GameCore::RealismSettingTypes eRealism, GameCore::RandomEventTypes eEvent, float fOccurrences, GameCore::Game::PossibleEventList * pkEventList, GameCore::Utilities::WeightedVector<int, 1> * pkWeightedList, int & iClimateIncreasedWeight);
    // XP2 declaration 0x2dd4bd0
    void TriggerEvent(GameCore::Game::PossibleEvent & kEvent, GameCore::Game::HistoricalEvent & kThisTurnEvent);
    // XP2 declaration 0x2dd4d20
    void EruptVolcano(GameCore::NamedVolcanoTypes eVolcano, GameCore::RandomEventTypes eEvent, int & iTilesDamaged, int & iPopLost, int & iUnitsLost);
    // XP2 declaration 0x2dd5260
    void SpreadYields(GameCore::NamedVolcanoTypes eVolcano, GameCore::RandomEventTypes eEvent, int & iFertilityAdded);
    // XP2 declaration 0x2dd54e0
    void SendNotification(GameCore::NamedVolcanoTypes eVolcano, GameCore::RandomEventTypes eEvent, int iTilesDamaged, int iPopLost, int iUnitsLost, int iFertilityAdded);
    // XP2 declaration 0x2dd5dd0
    virtual bool IsVolcano(int iPlotIndex) const;
    // XP2 declaration 0x2dd9b50
    virtual uint GetNumVolcanoes() const;
    // XP2 declaration 0x2dd5e00
    virtual GameCore::NamedVolcanoTypes GetVolcanoTypeAtIndex(uint uiIndex) const;
    // XP2 declaration 0x2dd5e50
    virtual GameCore::NamedVolcanoTypes GetVolcanoType(int iPlotIndex) const;
    // XP2 declaration 0x2dd5f60
    virtual GameCore::Map::Feature::NamedVolcanoTypesVector GetVolcanosEffecting(int iPlotIndex) const;
    // XP2 declaration 0x2dd6060
    virtual Localization::String GetVolcanoName(int iPlotIndex) const;
    // XP2 declaration 0x2dd61b0
    virtual Localization::String GetVolcanoName(GameCore::NamedVolcanoTypes eVolcano) const;
    // XP2 declaration 0x2dd6300
    virtual GameCore::PlotCoord GetVolcanoLocation(GameCore::NamedVolcanoTypes eVolcano) const;
    // XP2 declaration 0x2dd5ea0
    virtual const GameCore::Map::Feature::IVolcano * GetVolcanoAt(int iPlotIndex) const;
    // XP2 declaration 0x2dd63a0
    virtual int GetPercentVolcanoesActive() const;
    // XP2 declaration 0x2dd6490
    virtual int GetNumActiveVolcanoes() const;
    // XP2 declaration 0x2dd6510
    virtual int GetTotalVolcanoes() const;
    // XP2 declaration 0x2dd6550
    virtual int GetNumNormalVolcanoes(bool bMustBeNamed) const;
    // XP2 declaration 0x2dd65d0
    virtual int GetNumEruptions() const;
    // XP2 declaration 0x2dd6680
    virtual bool CanSufferEruption(int iPlotIndex) const;
    // XP2 declaration 0x2dd6760
    virtual bool IsActive(int iPlotIndex) const;
    // XP2 declaration 0x2dd6790
    virtual bool IsErupting(int iPlotIndex, GameCore::RandomEventSeverityTypes * pSeverityOut, int * piRemainingTurns) const;
    // XP2 declaration 0x2dd67e0
    virtual bool IsAffectedByEruption(int iPlotIndex, GameCore::RandomEventSeverityTypes * pSeverityOut, int * piRemainingTurns) const;
    // XP2 declaration 0x2dd68f0
    void GetEruptionSusceptibleTiles(GameCore::PlayerTypes player, ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & possibleLocations) const;
    // XP2 declaration 0x2dd69a0
    bool IsTileEruptionSusceptible(int iPlotIndex) const;
    // XP2 declaration 0x2dd6a70
    virtual GameCore::FixedPoint GetVolcanicPeriod(int plotIndex, int minSeverity) const;
    // XP2 declaration 0x2dd5d50
    const GameCore::Map::Feature::Volcano * GetVolcano(GameCore::NamedVolcanoTypes volcano) const;
    // XP2 declaration 0x2dd6dc0
    void AddNaturalWonderVolcano(const GameCore::Map::Feature::PlotIndexVector & aPlotIndices, GameCore::FeatureTypes eFeature);
    // XP2 declaration 0x2dd6ea0
    int PopulatePossibleEventsNaturalWonders(GameCore::RealismSettingTypes eRealism, GameCore::RandomEventTypes eEvent, float fOccurrences, GameCore::Game::PossibleEventList * pkEventList, GameCore::Utilities::WeightedVector<int, 1> * pkWeightedList, GameCore::FeatureTypes eFeature, int & iClimateIncreasedWeight);
    // XP2 declaration 0x2dd70a0
    void TriggerNaturalWonderEvent(GameCore::Game::PossibleEvent & kEvent, GameCore::Game::HistoricalEvent & kThisTurnEvent);
    // XP2 declaration 0x2dd71a0
    void EruptVolcanoNaturalWonders(GameCore::FeatureTypes eFeature, GameCore::RandomEventTypes eEvent, int & iTilesDamaged, int & iPopLost, int & iUnitsLost);
    // XP2 declaration 0x2dd7620
    void SpreadNaturalWondersYields(GameCore::FeatureTypes eFeature, GameCore::RandomEventTypes eEvent, int & iFertilityAdded);
    // XP2 declaration 0x2dd78e0
    void SendNaturalWonderNotification(GameCore::FeatureTypes eFeature, GameCore::RandomEventTypes eEvent, int iTilesDamaged, int iPopLost, int iUnitsLost, int iFertilityAdded);
    // XP2 declaration 0x2dd6cb0
    GameCore::Map::Feature::PlotIndexVector GetAffectedNaturalWonderPlots(GameCore::FeatureTypes eFeature);
    // XP2 declaration 0x2dd9b60
    virtual uint GetNumNaturalWonderVolcanoes() const;
    // XP2 declaration 0x2dd7f90
    const GameCore::Map::Feature::PlotIndexVector & GetNaturalWonderVolcanoLocation(GameCore::FeatureTypes eFeature) const;
    // XP2 declaration 0x2dd8110
    int GetNumNaturalWondersEruptions() const;
    const GameCore::Map::Feature::NaturalWonderVolcano * GetNaturalWonderVolcanoAt(int) const;
    // XP2 declaration 0x2dd8170
    void AddIce(int iPlotIndex, GameCore::RandomEventTypes eIceLossEvent);
    // XP2 declaration 0x2dd81f0
    void MeltIce(GameCore::RandomEventTypes eIceLossEvent);
    // XP2 declaration 0x2dd82c0
    GameCore::RandomEventTypes GetIceLossEvent(int iPlotIndex) const;
    // XP2 declaration 0x2dd8310
    void OnFeatureChanged(int iPlotIndex, GameCore::FeatureTypes eNewFeature, GameCore::FeatureTypes eOldFeature);
    // XP2 declaration 0x2dd8400
    void OnFeatureChanged(const eastl::vector<int, eastl::allocator> & aPlots, GameCore::FeatureTypes eNewFeature, GameCore::FeatureTypes eOldFeature);
protected:
    // XP2 declaration 0x2dd32b0
    void RebuildVolcanoMap();
    // XP2 declaration 0x2dd3f30
    GameCore::NamedVolcanoTypes ChooseVolcanoName(GameCore::CivilizationTypes eDiscoveringCiv);
    // XP2 declaration 0x2dd6c30
    bool IsVolcanoInGame(GameCore::NamedVolcanoTypes eVolcano) const;
    // XP2 declaration 0x2dd5c30
    void MarkErupted(GameCore::NamedVolcanoTypes eVolcano, int iSeverity, int iTurn);
    // XP2 declaration 0x2dd8060
    void MarkEruptedNaturalWonder(GameCore::FeatureTypes eFeature, int iSeverity, int iTurn);
    // XP2 declaration 0x2dd3630
    void UpdateVolcanoes();
    // XP2 declaration 0x2dd5ce0
    void RemoveBonusResource(int iPlotIndex);
    // XP2 declaration 0x2dd6c90
    int GetDefaultEruptionDuration(GameCore::RandomEventSeverityTypes eSeverity);
    // XP2 declaration 0x2dd33f0
    void CalculateSusceptibleTiles();
};

inline Ice::Ice()
    : m_iPlotIndex(-1), m_eIceLossEvent(static_cast<decltype(m_eIceLossEvent)>(-1)) {}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Map::Feature {
inline AutoVariableString Ice::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_iPlotIndex=%i, m_eIceLossEvent=%i", m_iPlotIndex, m_eIceLossEvent);
    return text;
}
}

namespace GameCore::Map::Feature {
inline Eruption::Eruption()
    : m_iTurn(0), m_iDuration(0), m_eSeverity(static_cast<decltype(m_eSeverity)>(-1)) {}
}

namespace GameCore::Map {
inline bool Feature::Volcano::IsActive() const {
    return m_iTurnActive > 0;
}
}
namespace GameCore::Map::Feature {
inline AutoVariableString Volcano::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eVolcano=%i, m_iPlotIndex=%i, m_uiDiscoveringCivHash=%i , m_iTurnActive=%i, m_szCustomName=%i",
        m_eVolcano, m_iPlotIndex, m_uiDiscoveringCivHash, m_iTurnActive, m_szCustomName.c_str());
    return text;
}
}

namespace GameCore::Map::Feature {

// Linux XP2 RVA 0x2a13670
inline const GameCore::Map::Feature::PlotIndexVector & Volcano::GetAffectedPlots() const {
    return m_affectedPlots;
}

// Linux XP2 RVA 0x2dd9610
inline const eastl::vector<FixedPointT<8>, eastl::allocator> & Volcano::GetEruptionPeriods() const {
    return m_eruptionPeriodsBySeverity;
}

inline AutoVariableString NaturalWonderVolcano::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eNaturalWonderVolcano=%i", m_eNaturalWonderVolcano);
    return text;
}
}

namespace GameCore::Map {

inline uint Feature::Manager::GetNumVolcanoes() const {
    return m_aVolcanoes.get().size();
}

inline uint Feature::Manager::GetNumNaturalWonderVolcanoes() const {
    return m_aNaturalWonderVolcanoes.get().size();
}

} // namespace GameCore::Map

namespace GameCore::Map::Feature {

inline const XP2::Map::Instance & Manager::GetParent() const {
    return *static_cast<const XP2::Map::Instance*>(m_pkParent);
}

} // namespace GameCore::Map::Feature

// Linux XP2 RVA 0x2dd9a40
inline bool GameCore::Map::Feature::Volcano::IsNaturalWonder() const {
    return false;
}

// Linux XP2 RVA 0x2dd9a80
inline bool GameCore::Map::Feature::NaturalWonderVolcano::IsNaturalWonder() const {
    return true;
}

// Linux XP2 RVA 0x2dd9a90
inline bool GameCore::Map::Feature::NaturalWonderVolcano::IsActive() const {
    return true;
}
