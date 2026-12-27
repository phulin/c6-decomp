#pragma once

#include "Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Combat { class Results; }
namespace GameCore::Diplomacy::Deal { class Instance; }
namespace GameCore::Diplomacy::Deal::Item { class Instance; }
namespace GameCore::Emergency { class EmergencySignal; }
namespace GameCore::Emergency { class Instance; }
namespace GameCore::Game { class IInstance; }
namespace GameCore::Game { class Instance; }
namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/Definition/EmergencyAllianceReference.hpp"
#include "GameCore/Definition/EmergencyScoreSourceReference.hpp"
#include "GameCore/Emergency/FailureTypes.hpp"
#include "GameCore/EmergencyTypes.hpp"
#include "GameCore/Game/Component/IInstance.hpp"
#include "GameCore/Game/CreateComponentFunc.hpp"
#include "GameCore/GreatPersonClassTypes.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/ProjectTypes.hpp"
#include "GameCore/ReligionTypes.hpp"
#include "GameCore/WarTypes.hpp"
#include "GameEffects/EmergencyReference.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

namespace GameCore::Emergency { class Manager; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Emergency::Manager &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Emergency::Manager &);
}

namespace GameCore::Emergency {

class Manager : public GameCore::Game::Component::IInstance {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Emergency::Manager &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Emergency::Manager &);
    using EmergencyItemConstReferences = ::Types::Vector<const GameCore::Emergency::Instance *, ::Types::LinearAlloc::Default<1, 0> >;
    using EmergencyItemReferences = ::Types::Vector<GameCore::Emergency::Instance *, ::Types::LinearAlloc::Default<1, 0> >;
    using EmergencyItems = eastl::list<GameCore::Emergency::Instance, eastl::allocator>;
    using EmergencySignals = eastl::list<GameCore::Emergency::EmergencySignal, eastl::allocator>;
protected:
    static uint ms_uiComponentIndex;
    static uint ms_uiComponentID;
private:
    static const uint GAME_EMERGENCY_LOGGING = 319007059;
    ::Types::Vector<GameCore::Message::Handle, ::Types::LinearAlloc::Default<1, 0> > m_scoreHandles;
    GameCore::Message::Handle m_OnPlayerDestroyed;
    GameCore::Message::Handle m_OnPlayerTurnStart;
    ::Types::Vector<GameCore::Message::Handle, ::Types::LinearAlloc::Default<1, 0> > m_handles;
    GameCore::Emergency::Manager::EmergencyItems m_Emergencies;
    GameCore::Emergency::Manager::EmergencyItems m_tempEmergencies;
    GameCore::Emergency::Manager::EmergencySignals m_EmergencySignals;
public:
    // XP2 declaration 0x292a390
    static const GameCore::Emergency::Manager & Get();
    // XP2 declaration 0x292a3b0
    static GameCore::Emergency::Manager & Edit();
    // XP2 declaration 0x292a3d0
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x292a450
    static GameCore::Emergency::Manager * CreateComponent();
    // XP2 declaration 0x292a4c0
    Manager();
    // XP2 declaration 0x292a620
    // XP2 declaration 0x292a680
    virtual ~Manager() = default;
    // XP2 declaration 0x292a6a0
    virtual void Initialize(GameCore::Game::IInstance * pkParent);
    // XP2 declaration 0x292c000
    virtual void Uninitialize();
    // XP2 declaration 0x292c440
    virtual void Reset();
    // XP2 declaration 0x292c470
    virtual void DoTurn();
    // XP2 declaration 0x292e830
    GameCore::Emergency::Instance * EditEmergency(GameCore::PlayerTypes eTarget, GameCore::EmergencyTypes eEmergencyType);
    // XP2 declaration 0x292ea20
    const GameCore::Emergency::Instance * GetEmergency(GameCore::PlayerTypes eTarget, GameCore::EmergencyTypes eEmergencyType) const;
    // XP2 declaration 0x292ebe0
    void GetPlayersEmergencies(::Types::Vector<const GameCore::Emergency::Instance *, ::Types::LinearAlloc::Default<1, 0> > & arrayToFill, GameCore::PlayerTypes eMember) const;
    // XP2 declaration 0x292ecf0
    ::Types::Vector<const GameCore::Emergency::Instance *, ::Types::LinearAlloc::Default<1, 0> > GetPlayersEmergencies(GameCore::PlayerTypes eMember, GameCore::EmergencyTypes eEmergency) const;
    // XP2 declaration 0x292edf0
    ::Types::Vector<const GameCore::Emergency::Instance *, ::Types::LinearAlloc::Default<1, 0> > GetPlayersCompletedEmergencies(GameCore::PlayerTypes eMember, GameCore::EmergencyTypes eEmergency) const;
    // XP2 declaration 0x292e950
    GameCore::Emergency::Instance * EditEmergency(GameCore::PlayerTypes eTarget, GameCore::EmergencyTypes eEmergencyType, int iStartingTurn);
    // XP2 declaration 0x292eb20
    const GameCore::Emergency::Instance * GetEmergency(GameCore::PlayerTypes eTarget, GameCore::EmergencyTypes eEmergencyType, int iStartingTurn) const;
    // XP2 declaration 0x292ea00
    GameCore::Emergency::Instance * EditEmergency(const GameEffects::EmergencyReference emergency);
    // XP2 declaration 0x292ebc0
    const GameCore::Emergency::Instance * GetEmergency(const GameEffects::EmergencyReference emergency) const;
    // XP2 declaration 0x2933560
    void PrepareEmergencyForCongress(GameCore::PlayerTypes eTarget, GameCore::EmergencyTypes eEmergencyType);
    // XP2 declaration 0x2930920
    void RejectEmergency(GameCore::PlayerTypes eRejectee, GameCore::PlayerTypes eTarget, GameCore::EmergencyTypes eEmergencyType);
    // XP2 declaration 0x292efa0
    void GetCurrentEmergencies(GameCore::Emergency::Manager::EmergencyItemConstReferences & arrayToFill) const;
    // XP2 declaration 0x292f080
    void GetPendingEmergencies(GameCore::Emergency::Manager::EmergencyItemConstReferences & arrayToFill) const;
    // XP2 declaration 0x292d0d0
    GameCore::Emergency::FailureTypes ConfirmEmergency(GameCore::Emergency::Instance * pEmergency, bool bOngoing) const;
    // XP2 declaration 0x292f160
    bool GetNextEmergencyThatNeedsPlayerAttention(GameCore::PlayerTypes currentPlayer, GameCore::PlayerTypes & eTarget, GameCore::EmergencyTypes & eEmergencyType) const;
    // XP2 declaration 0x292d0c0
    const GameCore::Game::Instance * GetParent() const;
    // XP2 declaration 0x292b2c0
    GameCore::Game::Instance * EditParent();
private:
    // XP2 declaration 0x292b4b0
    void AttachScoreListeners();
    // XP2 declaration 0x292c1b0
    void DetachScoreListeners();
    // XP2 declaration 0x2931de0
    void ChangePlayerScore(GameCore::PlayerTypes ePlayer, GameCore::PlayerTypes eTarget, GameCore::EmergencyTypes eEmergency, int amount);
    // XP2 declaration 0x2931ee0
    void ChangePlayerScore(GameCore::PlayerTypes ePlayer, GameCore::EmergencyTypes eEmergency, int amount);
    // XP2 declaration 0x2933580
    void ExpandEmergencyInvitees(GameCore::Emergency::Instance * pEmergency);
    // XP2 declaration 0x292f2c0
    void FillEmergency(GameCore::Emergency::Instance * pEmergency);
    // XP2 declaration 0x292f5c0
    void StartEmergency(GameCore::PlayerTypes eTarget, const GameCore::Definition::EmergencyAllianceReference & kEmergency, std::function<void (GameCore::Emergency::Instance *)> FUNC);
    // XP2 declaration 0x292d280
    void ApplyEmergency(GameCore::Emergency::Instance * pEmergency);
    // XP2 declaration 0x292db40
    void RemoveEmergency(GameCore::Emergency::Instance * pEmergency, bool bSuccess);
    // XP2 declaration 0x292fcb0
    void ApplyBuffs(GameCore::Emergency::Instance * pEmergency);
    // XP2 declaration 0x2930480
    void ApplyRewards(GameCore::Emergency::Instance * pEmergency, bool bSuccess);
    // XP2 declaration 0x2930290
    void RemoveBuffs(GameCore::Emergency::Instance * pEmergency);
    // XP2 declaration 0x292fe20
    void ApplyPeace(GameCore::Emergency::Instance * pInstance);
    // XP2 declaration 0x2930050
    void ApplyNotDeclaredFriends(GameCore::Emergency::Instance * pInstance);
    // XP2 declaration 0x292fed0
    void ApplyWar(GameCore::Emergency::Instance * pInstance);
    // XP2 declaration 0x2930190
    void ApplySharedVis(GameCore::Emergency::Instance * pInstance);
    // XP2 declaration 0x2930810
    void RemoveSharedVis(GameCore::Emergency::Instance * pInstance);
    // XP2 declaration 0x29300e0
    void ApplyOpenBorders(GameCore::Emergency::Instance * pInstance);
    // XP2 declaration 0x2930760
    void RemoveOpenBorders(GameCore::Emergency::Instance * pInstance);
    // XP2 declaration 0x29308a0
    void MembersNeedToLookAtEmergency(GameCore::Emergency::Instance * pEmergency);
    // XP2 declaration 0x2930220
    void TargetNeedsToLookAtEmergency(GameCore::Emergency::Instance * pEmergency);
    // XP2 declaration 0x29309e0
    void PlayerGlancedAtEmergency(GameCore::PlayerTypes playerID, GameCore::Emergency::Instance * pEmergency);
    // XP2 declaration 0x2930e40
    void ApplyFunctionToMatchingEmergencies(const GameCore::Definition::EmergencyAllianceReference & kEmergencyDef, std::function<void (GameCore::Emergency::Instance *)> FUNC);
    // XP2 declaration 0x292eee0
    void EditPlayersEmergencies(::Types::Vector<GameCore::Emergency::Instance *, ::Types::LinearAlloc::Default<1, 0> > & arrayToFill, GameCore::PlayerTypes eMember);
    // XP2 declaration 0x2930f20
    void CheckMilitaryAllianceStart(GameCore::PlayerTypes ePreviousOwner, GameCore::PlayerTypes eTarget, const GameCore::City::Instance * city, const GameCore::Definition::EmergencyAllianceReference & kEmergency);
    // XP2 declaration 0x2931060
    void CheckSettlementAllianceStart(const GameCore::City::Instance * city, bool bCopiedCity, const GameCore::Definition::EmergencyAllianceReference & kEmergency);
    // XP2 declaration 0x29310f0
    void CheckCityStateStart(GameCore::PlayerTypes ePreviousOwner, const GameCore::City::Instance * city, const GameCore::Definition::EmergencyAllianceReference & kEmergency);
    // XP2 declaration 0x29311c0
    void CheckReligiousStart(GameCore::City::Instance * city, GameCore::ReligionTypes rOld, GameCore::ReligionTypes rNew, const GameCore::Definition::EmergencyAllianceReference & kEmergency);
    // XP2 declaration 0x2931380
    void CheckSpyingStart(const GameCore::Player::Instance * pTarget, const GameCore::Player::Instance * pDefender, const GameCore::Definition::EmergencyAllianceReference & kEmergency);
    // XP2 declaration 0x2931400
    void CheckNuclearStart(const GameCore::Player::Instance * pTarget, const GameCore::PlotCoord &, const GameCore::Definition::EmergencyAllianceReference & kEmergency);
    // XP2 declaration 0x2931470
    void CheckBackstabStart(GameCore::Player::Instance * pTarget, GameCore::Player::Instance * pDefender, const GameCore::Definition::EmergencyAllianceReference & kEmergency, GameCore::WarTypes eWar);
    // XP2 declaration 0x2931520
    void CheckAidRequestStart(GameCore::PlayerTypes eDamagedPlayer, uint numTiles, uint numPop, uint numUnits, const GameCore::Definition::EmergencyAllianceReference & kEmergency);
    // XP2 declaration 0x2931710
    void CheckInjectionStart(const GameCore::Definition::EmergencyAllianceReference & kEmergency);
    // XP2 declaration 0x2931630
    void CheckMilitaryAidStart(GameCore::Player::Instance * pTarget, GameCore::Player::Instance * pDefender, const GameCore::Definition::EmergencyAllianceReference & kEmergency, GameCore::WarTypes eWar);
    // XP2 declaration 0x2931780
    void CheckMilitaryAllianceGoal(GameCore::PlayerTypes eTarget, const GameCore::City::Instance * city, const GameCore::Definition::EmergencyAllianceReference & kEmergency);
    // XP2 declaration 0x2931800
    void CheckCityStateGoal(const GameCore::City::Instance * city, const GameCore::Definition::EmergencyAllianceReference & kEmergency);
    // XP2 declaration 0x2931880
    void CheckReligiousGoal(const GameCore::City::Instance * city, GameCore::ReligionTypes rOld, GameCore::ReligionTypes rNew, const GameCore::Definition::EmergencyAllianceReference & kEmergency);
    // XP2 declaration 0x2931930
    void CheckNewReligiousGoal(const GameCore::Definition::EmergencyAllianceReference & kEmergency, uint iTurn);
    // XP2 declaration 0x2931fe0
    void ScoreOnProjectComplete(GameCore::City::Instance * pCity, GameCore::ProjectTypes eProject, const GameCore::Definition::EmergencyScoreSourceReference & kScoreSource);
    // XP2 declaration 0x29320b0
    void ScoreOnMilitaryInEnemyTerritory(const GameCore::Definition::EmergencyScoreSourceReference & kScoreSource);
    // XP2 declaration 0x2932290
    void ScoreOnAttackedEnemyCity(const GameCore::Combat::Results & kResults, const GameCore::Definition::EmergencyScoreSourceReference & kScoreSource);
    // XP2 declaration 0x2932330
    void ScoreOnKilledEnemy(const GameCore::Combat::Results & kResults, const GameCore::Definition::EmergencyScoreSourceReference & kScoreSource);
    // XP2 declaration 0x29323f0
    void ScoreOnReligionAttack(const GameCore::Combat::Results & kResults, const GameCore::Definition::EmergencyScoreSourceReference & kScoreSource);
    // XP2 declaration 0x2932490
    void ScoreOnReligionInEnemyTerritory(const GameCore::Definition::EmergencyScoreSourceReference & kScoreSource);
    // XP2 declaration 0x2932790
    void ScoreOnGoldPerTurn(GameCore::PlayerTypes eSender, GameCore::PlayerTypes eTarget, const GameCore::Diplomacy::Deal::Instance & pDeal, const GameCore::Definition::EmergencyScoreSourceReference & kScoreSource);
    // XP2 declaration 0x29329a0
    void ScoreOnGoldPerTurnReneged(GameCore::PlayerTypes eSender, GameCore::PlayerTypes eTarget, const GameCore::Diplomacy::Deal::Item::Instance & dealItem, const GameCore::Definition::EmergencyScoreSourceReference & kScoreSource);
    // XP2 declaration 0x2932b20
    void ScoreOnGoldFromDeal(GameCore::PlayerTypes eSender, GameCore::PlayerTypes eTarget, const GameCore::Diplomacy::Deal::Instance & pDeal, const GameCore::Definition::EmergencyScoreSourceReference & kScoreSource);
    // XP2 declaration 0x2933150
    void ScoreOnGreatPersonPoints(GameCore::Player::Instance * pPlayer, GameCore::GreatPersonClassTypes eGreatPerson, int iAmount, const GameCore::Definition::EmergencyScoreSourceReference & kScoreSource);
    // XP2 declaration 0x29331f0
    void ScoreFromBuilding(const GameCore::Definition::EmergencyScoreSourceReference & kScoreSource);
    // XP2 declaration 0x29333a0
    void ScoreFromDistrict(const GameCore::Definition::EmergencyScoreSourceReference & kScoreSource);
    // XP2 declaration 0x2932c10
    void ScoreOnFavorPerTurn(const GameCore::Definition::EmergencyScoreSourceReference & kScoreSource);
    // XP2 declaration 0x2932ce0
    void ScoreOnCO2PerTurn(const GameCore::Definition::EmergencyScoreSourceReference & kScoreSource);
    // XP2 declaration 0x2932dd0
    void ScoreOnBadCO2PerTurn(const GameCore::Definition::EmergencyScoreSourceReference & kScoreSource);
    // XP2 declaration 0x2932ee0
    void ScoreOnAtWarPerTurn(const GameCore::Definition::EmergencyScoreSourceReference & kScoreSource);
    // XP2 declaration 0x29330f0
    void ScoreOnSacrificedUnit(const GameCore::Unit::Instance * pUnit, const GameCore::Definition::EmergencyScoreSourceReference & kScoreSource);
    // XP2 declaration 0x29319a0
    void GetLowestLoyaltyCities(::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & sortedCities, uint numCities, GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2931b70
    void OnPlayerTurnStarted(GameCore::Player::Instance * pPlayer);
    // XP2 declaration 0x2931cb0
    void OnPlayerDestroyed(GameCore::Player::Instance * pDestroyedPlayer);
};

} // namespace GameCore::Emergency
