#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Player {

struct HeroDiscoverySourceData {
    GameCore::HeroDiscoverySources eSource;
    int iSourceID;
    // XP2 declaration 0x24245a0
    HeroDiscoverySourceData();
    // XP2 declaration 0x24245c0
    ~HeroDiscoverySourceData() = default;
};

} // namespace GameCore::Player

class AutoVariableString;

namespace GameCore::Player {

class HeroDiscoveryWeightData {
public:
    GameCore::HeroClassTypes m_eHeroClass;
    int m_iWeight;
    // XP2 declaration 0x269df00
    AutoVariableString toString() const;
};

} // namespace GameCore::Player

namespace GameCore::Player { class HeroDiscoveryWeightData; }

namespace GameCore::Player {

using HeroDiscoveryWeightArray = eastl::vector<GameCore::Player::HeroDiscoveryWeightData, eastl::allocator>;

} // namespace GameCore::Player

class AutoVariableString;

namespace GameCore::Player {

class HeroClaimData {
public:
    GameCore::HeroClassTypes m_eHeroClass;
    GameCore::EraTypes m_eClaimEra;
    int m_iClaimTurn;
    GameCore::EraTypes m_eLastAppearanceEra;
    // XP2 declaration 0x269ee50
    HeroClaimData();
    // XP2 declaration 0x269df60
    AutoVariableString toString() const;
};

} // namespace GameCore::Player

namespace GameCore::Cache::Game { class HeroesManager; }
namespace GameCore::City { class Instance; }
namespace GameCore::Player { struct HeroDiscoverySourceData; }
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Player { class Heroes; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Player::Heroes &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Player::Heroes &);
}

namespace GameCore::Player {

class Heroes {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Player::Heroes &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Player::Heroes &);
    friend class GameCore::Cache::Game::HeroesManager;
    FAutoArchiveClassContainer<GameCore::Player::Heroes> m_syncArchive;
    GameCore::Player::Instance * m_pkParent;
    FAutoVariable<int, GameCore::Player::Heroes> m_iGoodyHutDiscoveryChance;
    FAutoVariable<eastl::vector<bool, eastl::allocator>, GameCore::Player::Heroes> m_abHeroesDiscovered;
    FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Heroes> m_aiPlayerInfluenceChances;
    FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Heroes> m_aiPlayerSuzerainCount;
    FAutoVariable<eastl::vector<GameCore::Player::HeroDiscoveryWeightData, eastl::allocator>, GameCore::Player::Heroes> m_aeHeroDiscoveryOrder;
    FAutoVariable<eastl::vector<GameCore::Player::HeroClaimData, eastl::allocator>, GameCore::Player::Heroes> m_aeHeroClaims;
    GameCore::Message::Handle m_kOnPlayerInitialized;
    GameCore::Message::Handle m_kOnPlayerPropertyChanged;
    GameCore::Message::Handle m_kOnCityPropertyChanged;
    GameCore::Message::Handle m_kOnBuildingConstructed;
    GameCore::ProjectTypes m_eDiscoverHeroProject;
public:
    // XP2 declaration 0x269b610
    Heroes(GameCore::Player::Instance * pkParent);
    // XP2 declaration 0x269b910
    ~Heroes();
    // XP2 declaration 0x269b9a0
    void Initialize(GameCore::Player::Instance * pkPlayer);
    // XP2 declaration 0x269bdb0
    void Uninitialize();
    // XP2 declaration 0x269ba50
    void Reset();
    // XP2 declaration 0x269bb60
    bool IsAllowedToUse() const;
    // XP2 declaration 0x269be70
    void DoTurn();
    // XP2 declaration 0x269be80
    bool IsHeroDiscovered(GameCore::HeroClassTypes eHeroClass) const;
    // XP2 declaration 0x269beb0
    void SetHeroDiscovered(GameCore::HeroClassTypes eHeroClass, bool bDiscovered, GameCore::Player::HeroDiscoverySourceData eSourceData);
    // XP2 declaration 0x269c320
    bool CanDiscoverHeroes() const;
    // XP2 declaration 0x265b010
    GameCore::Player::HeroDiscoveryWeightArray GetDiscoveryOrder() const;
    // XP2 declaration 0x269c350
    GameCore::HeroClassTypes GetNextHeroClassDiscovery() const;
    // XP2 declaration 0x269c3c0
    ::String::Basic DiscoveryOrderToString() const;
    // XP2 declaration 0x269c620
    int GetHeroTotalLifespanMod(GameCore::HeroClassTypes eHeroClass) const;
    // XP2 declaration 0x269c6f0
    void RebuildHeroDiscoveryOrder();
    // XP2 declaration 0x269c290
    void RefreshHeroDiscoveryProject();
    // XP2 declaration 0x269c900
    bool CouldClaimHeroNow(GameCore::HeroClassTypes eHeroClassType) const;
    // XP2 declaration 0x269cad0
    bool AIAttemptDiscoverHero();
    // XP2 declaration 0x269cc40
    void DiscoverHeroOnEncounter(GameCore::HeroClassTypes eHeroClass);
    // XP2 declaration 0x269cd40
    GameCore::HeroClassTypes GoodyHutAttemptDiscoverHero(bool bForce);
    // XP2 declaration 0x269cf90
    GameCore::HeroClassTypes InfluenceCityStateAttemptDiscoverHero(GameCore::Player::Instance * pkToPlayer, bool bForce);
    // XP2 declaration 0x269d390
    GameCore::HeroClassTypes NewContinentAttemptDiscoverHero(GameCore::ContinentTypes eContinent, bool bForce);
    // XP2 declaration 0x269d590
    GameCore::HeroClassTypes NaturalWonderAttemptDiscoverHero(GameCore::FeatureTypes eNaturalWonderFeature, bool bForce);
    // XP2 declaration 0x269d790
    void RegisterClaimData(GameCore::HeroClassTypes eHeroClassType);
    // XP2 declaration 0x269d7f0
    bool CanAIClaimHeroNow(GameCore::HeroClassTypes eHeroClassType) const;
    // XP2 declaration 0x269d8e0
    void SetHeroLastAppearanceEra(GameCore::HeroClassTypes eHeroClassType, GameCore::EraTypes eEraType);
    // XP2 declaration 0x269d940
    GameCore::EraTypes GetHeroLastAppearanceEra(GameCore::HeroClassTypes eHeroClassType) const;
    // XP2 declaration 0x269d990
    bool IsHeroUnitAlive(GameCore::HeroClassTypes eHeroClassType) const;
    // XP2 declaration 0x269c8d0
    GameCore::EraTypes GetCurrentEra() const;
private:
    // XP2 declaration 0x269bb90
    void SubscribeToSignals();
    // XP2 declaration 0x269be30
    void UnsubscribeFromSignals();
    // XP2 declaration 0x269da30
    void OnPlayerInitialized(GameCore::Player::Instance * pkPlayer);
    // XP2 declaration 0x269da70
    void OnPlayerPropertyChanged(const GameCore::Player::Instance * pkPlayer, uint uiKey, int iDelta);
    // XP2 declaration 0x269dc40
    void OnCityPropertyChanged(const GameCore::City::Instance * pkCity, uint uiKey, int iDelta);
    // XP2 declaration 0x269de80
    void OnBuildingConstructed(GameCore::City::Instance * pkCity, GameCore::BuildingTypes eBuilding, int iPlotIndex, bool bOriginalConstruction);
};

inline HeroDiscoverySourceData::HeroDiscoverySourceData()
    : eSource(HeroDiscoverySources(0)), iSourceID(-1) {
}
}

namespace GameCore::Player {
inline HeroClaimData::HeroClaimData()
    : m_eHeroClass(HeroClassTypes::NO_HERO_CLASS), m_eClaimEra(EraTypes::NO_ERA),
      m_iClaimTurn(-1), m_eLastAppearanceEra(EraTypes::NO_ERA) {}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

namespace GameCore::Player {
inline GameCore::Player::HeroDiscoveryWeightArray Heroes::GetDiscoveryOrder() const {
    return m_aeHeroDiscoveryOrder.get();
}
}
