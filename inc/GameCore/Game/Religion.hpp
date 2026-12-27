#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Game { class Religion; }
namespace GameCore::Game { class IInstance; }
namespace GameCore::Game { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FAutoArchiveClassContainer.hpp"
#include "FAutoVariable.hpp"
#include "GameCore/BeliefTypes.hpp"
#include "GameCore/BuildingTypes.hpp"
#include "GameCore/Game/Component/IInstance.hpp"
#include "GameCore/Game/CreateComponentFunc.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Game/ReligionList.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/ReligionTypes.hpp"
#include "GameCore/UnitTypes.hpp"
#include "uint.hpp"

namespace GameCore::Game { class Religion; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Game::Religion &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Game::Religion &);
}

namespace GameCore::Game {

class Religion : public GameCore::Game::Component::IInstance {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Game::Religion &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Game::Religion &);
    friend class GameCore::Cache::Game::Religion;
protected:
    static uint ms_uiComponentIndex;
    static uint ms_uiComponentID;
private:
    static const uint GAME_RELIGION = 3763565670;
    FAutoArchiveClassContainer<GameCore::Game::Religion> m_syncArchive;
    FAutoVariable<eastl::vector<GameCore::Game::ReligionData, eastl::allocator>, GameCore::Game::Religion> m_kReligions;
    FAutoVariable<int, GameCore::Game::Religion> m_iMinimumFaithForNextPantheon;
    FAutoVariable<int, GameCore::Game::Religion> m_nextPantheonFounder;
public:
    // XP2 declaration 0x2a15c30
    static const GameCore::Game::Religion & Get();
    // XP2 declaration 0x2a15c50
    static GameCore::Game::Religion & Edit();
    // XP2 declaration 0x2a15c70
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x2a15cf0
    static GameCore::Game::Religion * CreateComponent();
    const GameCore::Game::Instance & GetParent() const;
    GameCore::Game::Instance & EditParent();
    // XP2 declaration 0x2a15d60
    Religion();
    // XP2 declaration 0x2a15f30
    // XP2 declaration 0x2a15f80
    virtual ~Religion() = default;
    Religion(const GameCore::Game::Religion &);
    GameCore::Game::Religion & operator=(const GameCore::Game::Religion &);
    // XP2 declaration 0x2a15fa0
    virtual void Initialize(GameCore::Game::IInstance * pkParent);
    // XP2 declaration 0x2a16060
    virtual void Uninitialize();
    // XP2 declaration 0x2a15ff0
    virtual void Reset();
    // XP2 declaration 0x2a160c0
    virtual void DoTurn();
    // XP2 declaration 0x2a16230
    void FoundPantheon(GameCore::PlayerTypes ePlayer, GameCore::BeliefTypes eBelief);
    // XP2 declaration 0x2a16650
    void FoundReligion(GameCore::PlayerTypes ePlayer, GameCore::ReligionTypes eReligion, const char * szCustomName);
    // XP2 declaration 0x2a16910
    void AddBelief(GameCore::PlayerTypes ePlayer, GameCore::BeliefTypes eBelief);
    // XP2 declaration 0x2a16cc0
    void AddBuilding(GameCore::ReligionTypes eReligion, GameCore::BuildingTypes eBuilding);
    // XP2 declaration 0x2a16d60
    void AddUnit(GameCore::ReligionTypes eReligion, GameCore::UnitTypes eUnit);
    // XP2 declaration 0x2b627b0
    bool CanFoundPantheonThisTurn(GameCore::PlayerTypes player) const;
    // XP2 declaration 0x2a16ab0
    GameCore::Game::ReligionData * GetReligionCreatedByPlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2a16cf0
    GameCore::Game::ReligionData * GetReligion(GameCore::ReligionTypes eReligion);
    // XP2 declaration 0x2a16e00
    const GameCore::Game::ReligionData * GetReligionCreatedByPlayer(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2a16d90
    const GameCore::Game::ReligionData * GetReligion(GameCore::ReligionTypes eReligion) const;
    void SetMinimumFaithNextPantheon(int);
    // XP2 declaration 0x2767400
    int GetMinimumFaithNextPantheon() const;
    // XP2 declaration 0x2a16e70
    bool HasBeenFounded(GameCore::ReligionTypes eReligion) const;
    // XP2 declaration 0x2a16ed0
    bool HasBeliefEachType(GameCore::ReligionTypes eReligion, GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2a16480
    bool IsInSomePantheon(GameCore::BeliefTypes eBelief) const;
    // XP2 declaration 0x2a16f10
    bool IsInSomeReligion(GameCore::BeliefTypes eBelief) const;
    // XP2 declaration 0x2a16fa0
    bool IsNewTypeForReligion(GameCore::BeliefTypes eBelief, GameCore::ReligionTypes eReligion) const;
    // XP2 declaration 0x2a170a0
    bool IsTooManyForReligion(GameCore::BeliefTypes eBelief, GameCore::ReligionTypes eReligion) const;
    // XP2 declaration 0x20a0df0
    const GameCore::Game::ReligionList & GetReligions() const;
    // XP2 declaration 0x2a171f0
    bool IsEnabledByThisReligion(GameCore::ReligionTypes eReligion, GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x2a17290
    bool IsEnabledByThisReligion(GameCore::ReligionTypes eReligion, GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x2a164f0
    void UpdatePlayerCities(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2a16b20
    void UpdateCitiesInReligion(GameCore::ReligionTypes eReligion);
    // XP2 declaration 0x2a17330
    void UpdateNextReligionForCities();
    // XP2 declaration 0x2a173f0
    void MarkNearbyCitiesDirty(GameCore::PlotCoord kLocation);
private:
    // XP2 declaration 0x2a16fe0
    bool HasBeliefOfClass(unsigned int uiClassHash, GameCore::ReligionTypes eReligion) const;
    // XP2 declaration 0x2a17120
    int GetNumBeliefsOfClass(unsigned int uiClassHash, GameCore::ReligionTypes eReligion) const;
};

} // namespace GameCore::Game
