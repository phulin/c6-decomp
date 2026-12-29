#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game::Economic {

using ResourceArray = eastl::vector<int, eastl::allocator>;

using PlayerResourceArray = eastl::vector<eastl::vector<int, eastl::allocator>, eastl::allocator>;

} // namespace GameCore::Game::Economic

class AutoVariableString;

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::Economic {

struct ResourceMonopolySummary {
    GameCore::PlayerTypes m_ePlayer;
    int m_iResourceAmount;
    // XP2 declaration 0x264d060
    AutoVariableString toString() const;
    // XP2 declaration 0x264f800
    ResourceMonopolySummary();
};

} // namespace GameCore::Game::Economic

class AutoVariableString;

namespace GameCore::Game::Economic {

struct PlayerIndustry {
    GameCore::PlayerTypes m_ePlayer;
    GameCore::ResourceTypes m_eResource;
    bool m_bDisabled;
    // XP2 declaration 0x264d0c0
    AutoVariableString toString() const;
    // XP2 declaration 0x264cb80
    PlayerIndustry();
};

} // namespace GameCore::Game::Economic

class AutoVariableString;

#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore::Game::Economic {

struct PlayerCorporation {
    GameCore::PlayerTypes m_ePlayer;
    GameCore::ResourceTypes m_eResource;
    bool m_bDisabled;
    GameCore::PlotCoord m_kLocation;
    ::String::BasicU8 m_sName;
    // XP2 declaration 0x264d140
    AutoVariableString toString() const;
    // XP2 declaration 0x264cc20
    PlayerCorporation();
};

} // namespace GameCore::Game::Economic

class AutoVariableString;
namespace GameCore::City { class Instance; }
namespace GameCore::Game::Economic { struct ResourceMonopolySummary; }
namespace GameCore::Game { class IInstance; }
namespace GameCore::Game { class Instance; }
namespace GameCore { struct ImprovementInitializationParameters; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"

#include "Civ6/Src/GameCore/Core/Common/Game_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Component_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Game_ComponentAccessor.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Game::Economic { class Manager; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Game::Economic::Manager &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Game::Economic::Manager &);
}

namespace GameCore::Game::Economic {

class Manager : public GameCore::Game::Component::IInstance {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Game::Economic::Manager &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Game::Economic::Manager &);
    using PlayerIndustryArray = eastl::vector<GameCore::Game::Economic::PlayerIndustry, eastl::allocator>;
    using PlayerCorporationArray = eastl::vector<GameCore::Game::Economic::PlayerCorporation, eastl::allocator>;
protected:
    static uint ms_uiComponentIndex;
    static uint ms_uiComponentID;
public:
    static const uint GAME_ECONOMIC_LOGGING = 979755392;
private:
    FAutoArchiveClassContainer<GameCore::Game::Economic::Manager> m_syncArchive;
    FAutoVariable<::Types::Vector<GameCore::Game::Economic::ResourceMonopolySummary, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Game::Economic::Manager> m_aResourceMonopolies;
    FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Game::Economic::Manager> m_aMapResources;
    FAutoVariable<eastl::vector<eastl::vector<int, eastl::allocator>, eastl::allocator>, GameCore::Game::Economic::Manager> m_aPlayerControlledResources;
    FAutoVariable<eastl::vector<GameCore::Game::Economic::PlayerIndustry, eastl::allocator>, GameCore::Game::Economic::Manager> m_aPlayerIndustries;
    FAutoVariable<eastl::vector<GameCore::Game::Economic::PlayerCorporation, eastl::allocator>, GameCore::Game::Economic::Manager> m_aPlayerCorporations;
    int m_iNumResources;
    GameCore::Message::Handle m_kOnImprovementConstructedHandle;
    GameCore::Message::Handle m_kOnImprovementPillagedHandle;
    GameCore::Message::Handle m_kOnImprovementRepairedHandle;
    GameCore::Message::Handle m_kOnImprovementDestroyedHandle;
    GameCore::Message::Handle m_kOnImprovementDestroyedByUnitHandle;
    GameCore::Message::Handle m_kOnTechResearchedHandle;
    GameCore::Message::Handle m_kOnCityTransferredHandle;
    GameCore::Message::Handle m_kOnResourceVisibilityChanged;
public:
    // XP2 declaration 0x2646460
    static const GameCore::Game::Economic::Manager & Get();
    // XP2 declaration 0x2646480
    static GameCore::Game::Economic::Manager & Edit();
    // XP2 declaration 0x26464a0
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x2646520
    static GameCore::Game::Economic::Manager * CreateComponent();
    const GameCore::Game::Instance & GetParent() const;
    GameCore::Game::Instance & EditParent();
    // XP2 declaration 0x2646590
    Manager();
    // XP2 declaration 0x26468d0
    // XP2 declaration 0x2646990
    virtual ~Manager();
    Manager(const GameCore::Game::Economic::Manager &);
    GameCore::Game::Economic::Manager & operator=(const GameCore::Game::Economic::Manager &);
    // XP2 declaration 0x26469b0
    virtual void Initialize(GameCore::Game::IInstance * pkParent);
    // XP2 declaration 0x2646e50
    virtual void Uninitialize();
    // XP2 declaration 0x2646f40
    virtual void Reset();
    // XP2 declaration 0x26472b0
    virtual void DoTurn();
    // XP2 declaration 0x2647070
    virtual bool InitializeVisualState(GameCore::Game::Component::VisualStateSequence eSequence);
    // XP2 declaration 0x2647080
    virtual bool RestoreVisualState(GameCore::Game::Component::VisualStateSequence eSequence);
    // XP2 declaration 0x26472c0
    void RecalculateValues();
    // XP2 declaration 0x2646a50
    void SubscribeToSignals();
    // XP2 declaration 0x2646ed0
    void UnsubscribeFromSignals();
    // XP2 declaration 0x2647b60
    void OnImprovementConstructed(GameCore::Map::Plot::Instance * plot, const GameCore::ImprovementInitializationParameters & params);
    // XP2 declaration 0x26481c0
    void OnImprovementPillaged(GameCore::Map::Plot::Instance * plot, GameCore::ImprovementTypes eImprovement);
    // XP2 declaration 0x2648290
    void OnImprovementRepaired(GameCore::Map::Plot::Instance * plot, GameCore::ImprovementTypes eImprovement);
    // XP2 declaration 0x2648360
    void OnImprovementDestroyed(GameCore::Map::Plot::Instance * plot, GameCore::PlayerTypes ePreviousOwner, GameCore::ImprovementTypes eImprovement, bool bTrue);
    // XP2 declaration 0x2648440
    void OnImprovementDestroyedByUnit(GameCore::ImprovementTypes eImprovement, const GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2648580
    void OnTechResearched(GameCore::Player::Instance * pkPlayer, GameCore::TechTypes eTech);
    // XP2 declaration 0x2648a80
    void OnCityTransferred(const GameCore::City::Instance * pkCity, GameCore::PlayerTypes eNewOwner, GameCore::CityTransferTypes eTransferType);
    // XP2 declaration 0x2649e50
    void OnPlotAnnexed(GameCore::PlayerTypes ePlayer, GameCore::City::Instance * pkCity, GameCore::Map::Plot::Instance * pkPlot, GameCore::Player::CityID cityID);
    // XP2 declaration 0x2648c00
    void OnResourceVisibilityChanged(GameCore::Player::Instance * pkPlayer, GameCore::ResourceTypes eResource);
    int GetNumResources();
    // XP2 declaration 0x264ccc0
    int GetNumResourceType(GameCore::ResourceTypes eResource) const;
    // XP2 declaration 0x2649f70
    void GetMapResources(eastl::vector<int, eastl::allocator> & pkBuffer) const;
    // XP2 declaration 0x2649fe0
    void GetResourceMonopolies(eastl::vector<GameCore::Game::Economic::ResourceMonopolySummary, eastl::allocator> & pkBuffer) const;
    // XP2 declaration 0x26472e0
    void CalculatePlayerControlledResources();
    // XP2 declaration 0x2647770
    void CalculateResourceMonopolies();
    // XP2 declaration 0x2649920
    int GetNumControlledResources(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource) const;
    // XP2 declaration 0x264b790
    int GetNumIndustries(GameCore::PlayerTypes ePlayer, bool bActiveOnly) const;
    // XP2 declaration 0x264b7e0
    int GetNumCorporations(GameCore::PlayerTypes ePlayer, bool bActiveOnly) const;
    // XP2 declaration 0x26498a0
    GameCore::PlayerTypes GetCorporationPlayer(GameCore::ResourceTypes eResource);
    // XP2 declaration 0x264b680
    void GetPlayerControlledResources(GameCore::Game::Economic::PlayerResourceArray & pkBuffer) const;
    // XP2 declaration 0x264a030
    void GetPlayerIndustries(GameCore::Game::Economic::Manager::PlayerIndustryArray & pkBuffer) const;
    // XP2 declaration 0x264a0c0
    void GetPlayerCorporations(GameCore::Game::Economic::Manager::PlayerCorporationArray & pkBuffer) const;
    // XP2 declaration 0x264a1b0
    bool CityHasResourceCorporation(const GameCore::City::Instance * pkCity, GameCore::ResourceTypes eResource, bool bIncludeDisabled, GameCore::City::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x264a470
    bool HasResourceMonopoly(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x264a5c0
    bool HasResourceMonopolyOf(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource) const;
    // XP2 declaration 0x264b860
    bool IsResourceMonopoly(GameCore::ResourceTypes eResource);
    // XP2 declaration 0x264b8a0
    GameCore::PlayerTypes GetResourceMonopolyPlayer(GameCore::ResourceTypes eResource);
    // XP2 declaration 0x264b8e0
    int GetGoldFromMonopolies(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x264ba80
    int GetTourismFromMonopolies(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2649140
    bool CanHaveIndustry(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x264a730
    bool CanCreateIndustryAt(GameCore::PlayerTypes ePlayer, GameCore::ImprovementTypes eImprovement, const GameCore::Map::Plot::Instance * pkPlot, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x26494f0
    bool CanHaveCorporation(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x264aa30
    bool CanFoundCorporationAt(GameCore::PlayerTypes ePlayer, GameCore::ImprovementTypes eImprovement, const GameCore::Map::Plot::Instance * pkPlot, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x264abb0
    bool HasIndustry(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2649de0
    bool HasIndustryOf(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource) const;
    // XP2 declaration 0x264ac00
    bool HasCorporation(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x264ac50
    bool HasCorporationOf(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource) const;
    // XP2 declaration 0x264acc0
    bool CityHasImprovementType(const GameCore::City::Instance * pkCity, GameCore::ImprovementTypes eImprovement) const;
    // XP2 declaration 0x264b5d0
    bool HasAvailableBuildingForProduct(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x264ad20
    bool CanCreateNewProduct(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource) const;
    // XP2 declaration 0x264ae20
    bool GrantRandomProduct(GameCore::PlayerTypes eActingPlayer, GameCore::City::Instance * pkCity, GameCore::ResourceTypes eResource);
    // XP2 declaration 0x2648c10
    void EstablishIndustry(GameCore::PlayerTypes ePlayer, GameCore::PlotCoord kLocation);
    // XP2 declaration 0x2649940
    void DeactivateIndustry(GameCore::PlayerTypes ePlayer, GameCore::PlotCoord kLocation);
    // XP2 declaration 0x2649ad0
    void ReactivateIndustry(GameCore::PlayerTypes ePlayer, GameCore::PlotCoord kLocation);
    // XP2 declaration 0x2648ce0
    void FoundCorporation(GameCore::PlayerTypes ePlayer, GameCore::PlotCoord kLocation);
    // XP2 declaration 0x26499e0
    void DeactivateCorporation(GameCore::PlayerTypes ePlayer, GameCore::PlotCoord kLocation);
    // XP2 declaration 0x2649b70
    void ReactivateCorporation(GameCore::PlayerTypes ePlayer, GameCore::PlotCoord kLocation);
    // XP2 declaration 0x2649c60
    void RemoveIndustry(GameCore::PlayerTypes ePlayer, GameCore::PlotCoord kLocation);
    // XP2 declaration 0x2649d20
    void RemoveCorporation(GameCore::PlayerTypes ePlayer, GameCore::PlotCoord kLocation);
    // XP2 declaration 0x264bbe0
    const ::String::BasicU8 GetCorporationName(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource) const;
    // XP2 declaration 0x264bcd0
    void SetCorporationName(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, ::String::BasicU8 sName);
    // XP2 declaration 0x26471c0
    bool IsActive() const;
    // XP2 declaration 0x264a3e0
    bool IsAllowedToUse(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x26471e0
    void HandleLogging(::String::Basic sEventType, GameCore::ResourceTypes eResource, int iAmount, GameCore::PlayerTypes ePlayer);
    AutoVariableString toString() const;
};

inline ResourceMonopolySummary::ResourceMonopolySummary()
    : m_ePlayer(PlayerTypes::NO_PLAYER), m_iResourceAmount(0) {}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Game::Economic {
inline AutoVariableString ResourceMonopolySummary::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_ePlayer=%i, m_iResourceAmount=%i", m_ePlayer, m_iResourceAmount);
    return text;
}
}

#include "CivTech/Libs/AutoVariable/ToString_CommonTypes.h"
#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
namespace GameCore::Game::Economic {
inline PlayerIndustry::PlayerIndustry()
    : m_ePlayer(PlayerTypes::NO_PLAYER), m_eResource(ResourceTypes::NO_RESOURCE), m_bDisabled(false) {}
}
namespace GameCore::Game::Economic {
inline AutoVariableString PlayerIndustry::toString() const {
    AutoVariableString text;
    text += "m_ePlayer: ";
    text << m_ePlayer;
    text += "m_eResource: ";
    text << m_eResource;
    text += "m_bDisabled: ";
    text << m_bDisabled;
    return text;
}
}

#include "Reconstruction/inc/String/Base.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_MODE.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_ImprovementType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Improvement_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
namespace GameCore::Game::Economic {
#ifdef _MSC_VER
__declspec(noinline)
#endif
inline const GameCore::Game::Economic::Manager & Manager::Get() {
    return *static_cast<const Manager*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Game::Economic {
#ifdef _MSC_VER
__declspec(noinline)
#endif
inline bool Manager::IsActive() const {
    const auto& capabilities = Capabilities::Manager::Get();
    return capabilities.HasCapability(0x10c40410u) != false;
}
}

namespace GameCore::Game::Economic {
inline int Manager::GetNumResourceType(GameCore::ResourceTypes resource) const {
    return m_aMapResources.get()[static_cast<unsigned int>(resource)];
}
}
namespace GameCore::Game::Economic {
inline void Manager::GetPlayerIndustries(PlayerIndustryArray & buffer) const {
    buffer.clear();
#ifdef _MSC_VER
    for (PlayerIndustry source : m_aPlayerIndustries.get()) {
        PlayerIndustry industry;
        industry.m_ePlayer = source.m_ePlayer;
        industry.m_eResource = source.m_eResource;
        industry.m_bDisabled = source.m_bDisabled;
        buffer.push_back(industry);
    }
#else
    for (const PlayerIndustry & source : m_aPlayerIndustries.get()) {
        const GameCore::PlayerTypes player = source.m_ePlayer;
        const GameCore::ResourceTypes resource = source.m_eResource;
        unsigned char disabled = *reinterpret_cast<const unsigned char *>(&source.m_bDisabled);
        PlayerIndustry industry;
        industry.m_ePlayer = player;
        industry.m_eResource = resource;
        disabled &= 1;
        *reinterpret_cast<unsigned char *>(&industry.m_bDisabled) = disabled;
        buffer.push_back(industry);
    }
#endif
}
}
