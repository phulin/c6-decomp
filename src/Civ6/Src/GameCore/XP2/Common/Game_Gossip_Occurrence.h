#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game::Gossip { struct Occurrence; }

namespace GameCore::Game::Gossip {

using OccurrenceRef = std::shared_ptr<GameCore::Game::Gossip::Occurrence>;

} // namespace GameCore::Game::Gossip

namespace GameCore::Game::Gossip { struct Occurrence; }

namespace GameCore::Game::Gossip {

using OccurrenceList = eastl::list<std::shared_ptr<GameCore::Game::Gossip::Occurrence>, eastl::allocator>;

} // namespace GameCore::Game::Gossip

class AutoVariableString;
namespace GameCore::Player { class Instance; }
namespace Localization { class String; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::Gossip {

struct Occurrence {
    GameCore::GossipTypes m_eType;
    int m_iGameTurn;
    GameCore::PlayerTypes m_eViewedPlayer;
    Occurrence();
    // XP2 declaration 0x29c8030
    Occurrence(GameCore::GossipTypes eType);
    // XP2 declaration 0x29c7e20
    Occurrence(GameCore::GossipTypes eType, GameCore::PlayerTypes ePlayer);
    virtual bool GetDescription(Localization::String &, const GameCore::Player::Instance &, Localization::String &) const = 0;
    virtual void SendGossipToAi(GameCore::Player::Instance &) const = 0;
    virtual GameCore::PlayerTypes GetOtherPlayer() const = 0;
    // XP2 declaration 0x29c3a80
    GameCore::GossipTypes GetType() const;
    // XP2 declaration 0x29b6df0
    virtual void Read(::Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x29b6e30
    virtual void Write(::Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x29b3850
    AutoVariableString toString() const;
};

// Linux XP2 RVA 0x29c8030
inline Occurrence::Occurrence(GossipTypes type)
    : m_eType(type), m_iGameTurn(-1), m_eViewedPlayer(PlayerTypes::NO_PLAYER) {}

// Linux XP2 RVA 0x29c7e20
inline Occurrence::Occurrence(GossipTypes type, PlayerTypes player)
    : m_eType(type), m_iGameTurn(-1), m_eViewedPlayer(player) {}

} // namespace GameCore::Game::Gossip

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Game::Gossip {
inline GameCore::GossipTypes Occurrence::GetType() const { return m_eType; }
}
namespace GameCore::Game::Gossip {
inline AutoVariableString Occurrence::toString() const {
    AutoVariableString returnVal;
    returnVal.reserve(0x100);
    returnVal.sprintf("m_eType = %i, m_iGameTurn = %i, m_eViewedPlayer = %i",
                      m_eType, m_iGameTurn, m_eViewedPlayer);
    return returnVal;
}
}

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Player { class Instance; }

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Game::Gossip::AgendaKudos {

// XP2 declaration 0x29b6e70
void Handler(const GameCore::Player::Instance * playerA, const GameCore::Player::Instance * playerB, uint uiModifierHash);
// XP2 declaration 0x29b7180
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29b7050
void SubscribeToSignals();
// XP2 declaration 0x29b70e0
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::AgendaKudos

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Player { class Instance; }

namespace GameCore::Game::Gossip::AgendaWarning {

// XP2 declaration 0x29b71b0
void Handler(const GameCore::Player::Instance * playerA, const GameCore::Player::Instance * playerB, uint uiModifierHash);
// XP2 declaration 0x29b74c0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29b7390
void SubscribeToSignals();
// XP2 declaration 0x29b7420
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::AgendaWarning

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Player { class Instance; }

namespace GameCore::Game::Gossip::Allied {

// XP2 declaration 0x29b74f0
void Handler(const GameCore::Player::Instance * playerA, const GameCore::Player::Instance * playerB, uint c);
// XP2 declaration 0x29b7780
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29b7650
void SubscribeToSignals();
// XP2 declaration 0x29b76e0
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::Allied

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Player { class Instance; }

namespace GameCore::Game::Gossip::AnarchyBegins {

// XP2 declaration 0x29b77b0
void Handler(const GameCore::Player::Instance * player, GameCore::GovernmentTypes eNewGov, GameCore::GovernmentTypes eOldGov, int iTurns);
// XP2 declaration 0x29b7a20
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29b78f0
void SubscribeToSignals();
// XP2 declaration 0x29b7980
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::AnarchyBegins

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Unit { class Instance; }

namespace GameCore::Game::Gossip::ArtifactExtracted {

// XP2 declaration 0x29b7a50
void Handler(GameCore::Unit::Instance * unit, GameCore::Map::Plot::Instance * plot, GameCore::GreatWorkTypes work);
// XP2 declaration 0x29b7ce0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29b7bb0
void SubscribeToSignals();
// XP2 declaration 0x29b7c40
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::ArtifactExtracted

namespace GameCore::City { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }

namespace GameCore::Game::Gossip::BarbarianInvasionStarted {

// XP2 declaration 0x29b7d10
void Handler(GameCore::BarbarianNameTypes tribe, const GameCore::City::Instance * target);
// XP2 declaration 0x29b7fc0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29b7e90
void SubscribeToSignals();
// XP2 declaration 0x29b7f20
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::BarbarianInvasionStarted

namespace GameCore::City { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }

namespace GameCore::Game::Gossip::BarbarianRaidStarted {

// XP2 declaration 0x29b7ff0
void Handler(GameCore::BarbarianNameTypes tribe, const GameCore::City::Instance * target);
// XP2 declaration 0x29b82a0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29b8170
void SubscribeToSignals();
// XP2 declaration 0x29b8200
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::BarbarianRaidStarted

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore { struct ImprovementInitializationParameters; }
namespace GameCore::Map::Plot { class Instance; }

namespace GameCore::Game::Gossip::BeachResortCreated {

// XP2 declaration 0x29b82d0
void Handler(GameCore::Map::Plot::Instance * pkPlot, const GameCore::ImprovementInitializationParameters & kParams);
// XP2 declaration 0x29b85e0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29b84b0
void SubscribeToSignals();
// XP2 declaration 0x29b8540
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::BeachResortCreated

namespace GameCore::City { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }

namespace GameCore::Game::Gossip::BuildingConstructed {

// XP2 declaration 0x29b8610
void Handler(const GameCore::City::Instance * city, GameCore::BuildingTypes building, int plotIndex, bool originalConstruction);
// XP2 declaration 0x29b8970
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29b8840
void SubscribeToSignals();
// XP2 declaration 0x29b88d0
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::BuildingConstructed

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Unit { class Instance; }

namespace GameCore::Game::Gossip::CampDestroyed {

// XP2 declaration 0x29b89a0
void Handler(GameCore::ImprovementTypes eImprovement, const GameCore::Unit::Instance * unit);
// XP2 declaration 0x29b8c70
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29b8b40
void SubscribeToSignals();
// XP2 declaration 0x29b8bd0
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::CampDestroyed

namespace GameCore::City { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }

namespace GameCore::Game::Gossip::CityBesieged {

// XP2 declaration 0x29b8ca0
void Handler(const GameCore::City::Instance * newCity);
// XP2 declaration 0x29b8ef0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29b8dc0
void SubscribeToSignals();
// XP2 declaration 0x29b8e50
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::CityBesieged

namespace GameCore::City { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }

namespace GameCore::Game::Gossip::CityFounded {

// XP2 declaration 0x29b8f20
void Handler(const GameCore::City::Instance * newCity, bool bCopiedCity);
// XP2 declaration 0x29b91c0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29b9090
void SubscribeToSignals();
// XP2 declaration 0x29b9120
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::CityFounded

namespace GameCore::City { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }

namespace GameCore::Game::Gossip::CityLiberated {

// XP2 declaration 0x29b91f0
void Handler(GameCore::PlayerTypes eLiberator, const GameCore::City::Instance * liberatedCity);
// XP2 declaration 0x29b94b0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29b9380
void SubscribeToSignals();
// XP2 declaration 0x29b9410
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::CityLiberated

namespace GameCore::City { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }

namespace GameCore::Game::Gossip::CityRazed {

// XP2 declaration 0x29b94e0
void Handler(GameCore::PlayerTypes ePreviousOwner, const GameCore::City::Instance * razedCity);
// XP2 declaration 0x29b9770
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29b9640
void SubscribeToSignals();
// XP2 declaration 0x29b96d0
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::CityRazed

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Player { class Instance; }

namespace GameCore::Game::Gossip::CityStateInfluence {

// XP2 declaration 0x29b97a0
void Handler(GameCore::Player::Instance * player1, GameCore::Player::Instance * player2, int influence, GameCore::PlayerTypes suzerainBeforeChange, bool levyActiveBeforeChange);
// XP2 declaration 0x29b9a60
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29b9930
void SubscribeToSignals();
// XP2 declaration 0x29b99c0
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::CityStateInfluence

namespace GameCore::City { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }

namespace GameCore::Game::Gossip::ConquerCity {

// XP2 declaration 0x29b9a90
void Handler(GameCore::PlayerTypes eOldOwner, const GameCore::City::Instance * newCity);
// XP2 declaration 0x29b9e00
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29b9cd0
void SubscribeToSignals();
// XP2 declaration 0x29b9d60
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::ConquerCity

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Player { class Instance; }

namespace GameCore::Game::Gossip::CulturevateCivic {

// XP2 declaration 0x29b9e30
void Handler(const GameCore::Player::Instance * player, GameCore::CivicTypes civic);
// XP2 declaration 0x29ba140
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29ba010
void SubscribeToSignals();
// XP2 declaration 0x29ba0a0
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::CulturevateCivic

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Player { class Instance; }

namespace GameCore::Game::Gossip::DOWMade {

// XP2 declaration 0x29bad90
void Handler(const GameCore::Player::Instance * playerA, const GameCore::Player::Instance * playerB, GameCore::WarTypes eWarType, bool);
// XP2 declaration 0x29bb020
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29baef0
void SubscribeToSignals();
// XP2 declaration 0x29baf80
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::DOWMade

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Player { class Instance; }

namespace GameCore::Game::Gossip::DOWReceived {

// XP2 declaration 0x29bb050
void Handler(const GameCore::Player::Instance * playerA, const GameCore::Player::Instance * playerB, GameCore::WarTypes eWarType, bool);
// XP2 declaration 0x29bb2f0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29bb1c0
void SubscribeToSignals();
// XP2 declaration 0x29bb250
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::DOWReceived

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Player { class Instance; }

namespace GameCore::Game::Gossip::DeclaredFriendship {

// XP2 declaration 0x29ba170
void Handler(const GameCore::Player::Instance * playerA, const GameCore::Player::Instance * playerB);
// XP2 declaration 0x29ba400
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29ba2d0
void SubscribeToSignals();
// XP2 declaration 0x29ba360
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::DeclaredFriendship

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Player { class Instance; }

namespace GameCore::Game::Gossip::Delegation {

// XP2 declaration 0x29ba430
void Handler(const GameCore::Player::Instance * playerA, const GameCore::Player::Instance * playerB);
// XP2 declaration 0x29ba6d0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29ba5a0
void SubscribeToSignals();
// XP2 declaration 0x29ba630
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::Delegation

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Player { class Instance; }

namespace GameCore::Game::Gossip::Denounced {

// XP2 declaration 0x29ba700
void Handler(const GameCore::Player::Instance * playerA, const GameCore::Player::Instance * playerB);
// XP2 declaration 0x29ba990
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29ba860
void SubscribeToSignals();
// XP2 declaration 0x29ba8f0
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::Denounced

namespace GameCore::District { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }

namespace GameCore::Game::Gossip::DistrictConstructed {

// XP2 declaration 0x29ba9c0
void Handler(const GameCore::District::Instance * district, bool originalConstruction);
// XP2 declaration 0x29bad60
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29bac30
void SubscribeToSignals();
// XP2 declaration 0x29bacc0
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::DistrictConstructed

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Player { class Instance; }

namespace GameCore::Game::Gossip::Embassy {

// XP2 declaration 0x29bb320
void Handler(const GameCore::Player::Instance * playerA, const GameCore::Player::Instance * playerB);
// XP2 declaration 0x29bb5c0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29bb490
void SubscribeToSignals();
// XP2 declaration 0x29bb520
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::Embassy

namespace GameCore::Game::Gossip { class Manager; }

namespace GameCore::Game::Gossip::EraChanged {

// XP2 declaration 0x29bb5f0
void Handler(GameCore::PlayerTypes ePlayer, GameCore::EraTypes eOldEra, GameCore::EraTypes eNewEra);
// XP2 declaration 0x29bb870
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29bb740
void SubscribeToSignals();
// XP2 declaration 0x29bb7d0
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::EraChanged

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Player { class Instance; }

namespace GameCore::Game::Gossip::GovernmentChanged {

// XP2 declaration 0x29bbb60
void Handler(const GameCore::Player::Instance * player, GameCore::GovernmentTypes eGovernment);
// XP2 declaration 0x29bbdd0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29bbca0
void SubscribeToSignals();
// XP2 declaration 0x29bbd30
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::GovernmentChanged

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Unit { class Instance; }

namespace GameCore::Game::Gossip::GreatPersonCreated {

// XP2 declaration 0x29bb8a0
void Handler(GameCore::Unit::Instance * unit, GameCore::GreatPersonIndividualTypes eGreatPerson, GameCore::YieldTypes ePatronageYield, int iPatronagePercent);
// XP2 declaration 0x29bbb30
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29bba00
void SubscribeToSignals();
// XP2 declaration 0x29bba90
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::GreatPersonCreated

namespace GameCore::Game::Gossip { class Manager; }

namespace GameCore::Game::Gossip::InquisitionLaunched {

// XP2 declaration 0x29bc400
void Handler(GameCore::PlayerTypes player, GameCore::ReligionTypes eReligion);
// XP2 declaration 0x29bc660
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29bc530
void SubscribeToSignals();
// XP2 declaration 0x29bc5c0
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::InquisitionLaunched

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Unit { class Instance; }

namespace GameCore::Game::Gossip::LandUnitPromoted {

// XP2 declaration 0x29bbe00
void Handler(const GameCore::Unit::Instance * unit, GameCore::UnitPromotionTypes ePromotion);
// XP2 declaration 0x29bc0e0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29bbfb0
void SubscribeToSignals();
// XP2 declaration 0x29bc040
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::LandUnitPromoted

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Player { class Instance; }

namespace GameCore::Game::Gossip::LaunchingAttack {

// XP2 declaration 0x29bc110
void Handler(const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent, const char * operation);
// XP2 declaration 0x29bc3d0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29bc2a0
void SubscribeToSignals();
// XP2 declaration 0x29bc330
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::LaunchingAttack

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore { struct PlotCoord; }

namespace GameCore::Game::Gossip::NationalParkCreated {

// XP2 declaration 0x29bc690
void Handler(GameCore::PlayerTypes player, GameCore::PlotCoord kCoord);
// XP2 declaration 0x29bc980
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29bc850
void SubscribeToSignals();
// XP2 declaration 0x29bc8e0
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::NationalParkCreated

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore { struct PlotCoord; }

namespace GameCore::Game::Gossip::NaturalWonderFound {

// XP2 declaration 0x29bc9b0
void Handler(GameCore::PlayerTypes player, GameCore::FeatureTypes eFeature, GameCore::PlotCoord kLocation);
// XP2 declaration 0x29bcc30
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29bcb00
void SubscribeToSignals();
// XP2 declaration 0x29bcb90
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::NaturalWonderFound

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Unit { class Instance; }

namespace GameCore::Game::Gossip::NavalUnitPromoted {

// XP2 declaration 0x29bcc60
void Handler(const GameCore::Unit::Instance * unit, GameCore::UnitPromotionTypes ePromotion);
// XP2 declaration 0x29bcf40
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29bce10
void SubscribeToSignals();
// XP2 declaration 0x29bcea0
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::NavalUnitPromoted

namespace GameCore::City { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }

namespace GameCore::Game::Gossip::NewReligiousMajority {

// XP2 declaration 0x29bcf70
void Handler(GameCore::City::Instance * pkCity, GameCore::ReligionTypes eOldReligion, GameCore::ReligionTypes eNewReligion);
// XP2 declaration 0x29bd2b0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29bd180
void SubscribeToSignals();
// XP2 declaration 0x29bd210
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::NewReligiousMajority

namespace GameCore::Game::Gossip { class Manager; }

namespace GameCore::Game::Gossip::PantheonCreated {

// XP2 declaration 0x29bd2e0
void Handler(GameCore::PlayerTypes player, GameCore::BeliefTypes eBelief);
// XP2 declaration 0x29bd540
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29bd410
void SubscribeToSignals();
// XP2 declaration 0x29bd4a0
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::PantheonCreated

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Unit { class Instance; }

namespace GameCore::Game::Gossip::Pillage {

// XP2 declaration 0x29bd570
void Handler(const GameCore::Unit::Instance * unit, GameCore::ImprovementTypes improvement, GameCore::BuildingTypes building, GameCore::DistrictTypes district, int plotIndex);
// XP2 declaration 0x29bd8f0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29bd7c0
void SubscribeToSignals();
// XP2 declaration 0x29bd850
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::Pillage

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Player { class Instance; }

namespace GameCore::Game::Gossip::PolicyEnacted {

// XP2 declaration 0x29bd920
void Handler(GameCore::Player::Instance * player, GameCore::PolicyTypes policy);
// XP2 declaration 0x29bdc40
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29bdb10
void SubscribeToSignals();
// XP2 declaration 0x29bdba0
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::PolicyEnacted

namespace GameCore::City { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }

namespace GameCore::Game::Gossip::PoweredCity {

// XP2 declaration 0x29bdc70
void Handler(const GameCore::City::Instance * city, bool bFirstTime);
// XP2 declaration 0x29bdf10
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29bdde0
void SubscribeToSignals();
// XP2 declaration 0x29bde70
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::PoweredCity

namespace GameCore::City { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }

namespace GameCore::Game::Gossip::ProjectStarted {

// XP2 declaration 0x29bdf40
void Handler(const GameCore::City::Instance * city, GameCore::ProjectTypes project);
// XP2 declaration 0x29be200
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29be0d0
void SubscribeToSignals();
// XP2 declaration 0x29be160
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::ProjectStarted

namespace GameCore::Game::Gossip { class Manager; }

namespace GameCore::Game::Gossip::RandomEvent {

// XP2 declaration 0x29bedc0
void Handler(GameCore::RandomEventTypes eEvent, GameCore::PlayerTypes ePlayer, uint iTiles, uint iPopulation, uint iUnits);
// XP2 declaration 0x29bf090
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29bef60
void SubscribeToSignals();
// XP2 declaration 0x29beff0
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::RandomEvent

namespace GameCore::Game::Gossip { class Manager; }

namespace GameCore::Game::Gossip::RelicReceived {

// XP2 declaration 0x29be230
void Handler(GameCore::PlayerTypes ePlayer, GameCore::GreatWorkTypes work);
// XP2 declaration 0x29be4b0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29be380
void SubscribeToSignals();
// XP2 declaration 0x29be410
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::RelicReceived

namespace GameCore::Game::Gossip { class Manager; }

namespace GameCore::Game::Gossip::ReligionFounded {

// XP2 declaration 0x29be4e0
void Handler(GameCore::PlayerTypes player, GameCore::ReligionTypes eReligion);
// XP2 declaration 0x29be790
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29be660
void SubscribeToSignals();
// XP2 declaration 0x29be6f0
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::ReligionFounded

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Player { class Instance; }

namespace GameCore::Game::Gossip::ResearchAgreement {

// XP2 declaration 0x29be7c0
void Handler(const GameCore::Player::Instance * playerA, const GameCore::Player::Instance * playerB);
// XP2 declaration 0x29bea50
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29be920
void SubscribeToSignals();
// XP2 declaration 0x29be9b0
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::ResearchAgreement

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Player { class Instance; }

namespace GameCore::Game::Gossip::ResearchedTech {

// XP2 declaration 0x29bea80
void Handler(GameCore::Player::Instance * pkPlayer, GameCore::TechTypes tech);
// XP2 declaration 0x29bed90
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29bec60
void SubscribeToSignals();
// XP2 declaration 0x29becf0
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::ResearchedTech

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }

namespace GameCore::Game::Gossip::RockConcert {

// XP2 declaration 0x29bf0c0
void Handler(GameCore::Unit::Instance * pkBand, GameCore::PlotCoord kLocation, int iTourism, GameCore::RockBandResultTypes eResult);
// XP2 declaration 0x29bf3e0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29bf2b0
void SubscribeToSignals();
// XP2 declaration 0x29bf340
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::RockConcert

namespace GameCore::City { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Unit { class Instance; }

namespace GameCore::Game::Gossip::SettlerCreated {

// XP2 declaration 0x29c2140
void Handler(const GameCore::Unit::Instance * unit, const GameCore::City::Instance * city);
// XP2 declaration 0x29c23f0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29c22c0
void SubscribeToSignals();
// XP2 declaration 0x29c2350
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::SettlerCreated

namespace GameCore::City { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }

namespace GameCore::Game::Gossip::SpaceRaceProjectCompleted {

// XP2 declaration 0x29bf410
void Handler(const GameCore::City::Instance * city, GameCore::ProjectTypes project);
// XP2 declaration 0x29bf6c0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29bf590
void SubscribeToSignals();
// XP2 declaration 0x29bf620
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::SpaceRaceProjectCompleted

namespace GameCore::City { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }

namespace GameCore::Game::Gossip::SpyBreachDam {

// XP2 declaration 0x29bf6f0
void Handler(GameCore::PlayerTypes eSpyPlayer, GameCore::City::Instance * pkCity, bool bDetected);
// XP2 declaration 0x29bfa60
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29bf930
void SubscribeToSignals();
// XP2 declaration 0x29bf9c0
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::SpyBreachDam

namespace GameCore::City { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }

namespace GameCore::Game::Gossip::SpyCaptured {

// XP2 declaration 0x29bfa90
void Handler(GameCore::PlayerTypes eSpyPlayer, GameCore::City::Instance * pkCity, bool bDetected);
// XP2 declaration 0x29bfd90
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29bfc60
void SubscribeToSignals();
// XP2 declaration 0x29bfcf0
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::SpyCaptured

namespace GameCore::City { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }

namespace GameCore::Game::Gossip::SpyDisruptRocketry {

// XP2 declaration 0x29bfdc0
void Handler(GameCore::PlayerTypes eSpyPlayer, GameCore::City::Instance * pkCity, bool bDetected);
// XP2 declaration 0x29c0130
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29c0000
void SubscribeToSignals();
// XP2 declaration 0x29c0090
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::SpyDisruptRocketry

namespace GameCore::City { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }

namespace GameCore::Game::Gossip::SpyFomentUnrest {

// XP2 declaration 0x29c0160
void Handler(GameCore::PlayerTypes eSpyPlayer, GameCore::City::Instance * pkCity, bool bDetected);
// XP2 declaration 0x29c04d0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29c03a0
void SubscribeToSignals();
// XP2 declaration 0x29c0430
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::SpyFomentUnrest

namespace GameCore::City { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }

namespace GameCore::Game::Gossip::SpyGreatWorkHeist {

// XP2 declaration 0x29c0500
void Handler(GameCore::PlayerTypes eSpyPlayer, GameCore::City::Instance * pkCity, bool bDetected);
// XP2 declaration 0x29c0870
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29c0740
void SubscribeToSignals();
// XP2 declaration 0x29c07d0
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::SpyGreatWorkHeist

namespace GameCore::City { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }

namespace GameCore::Game::Gossip::SpyNeutralizeGovernor {

// XP2 declaration 0x29c08a0
void Handler(GameCore::PlayerTypes eSpyPlayer, GameCore::City::Instance * pkCity, bool bDetected);
// XP2 declaration 0x29c0c10
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29c0ae0
void SubscribeToSignals();
// XP2 declaration 0x29c0b70
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::SpyNeutralizeGovernor

namespace GameCore::City { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }

namespace GameCore::Game::Gossip::SpyRecruitPartisans {

// XP2 declaration 0x29c0c40
void Handler(GameCore::PlayerTypes eSpyPlayer, GameCore::City::Instance * pkCity, bool bDetected);
// XP2 declaration 0x29c0fb0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29c0e80
void SubscribeToSignals();
// XP2 declaration 0x29c0f10
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::SpyRecruitPartisans

namespace GameCore::City { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }

namespace GameCore::Game::Gossip::SpySabotageProduction {

// XP2 declaration 0x29c0fe0
void Handler(GameCore::PlayerTypes eSpyPlayer, GameCore::City::Instance * pkCity, bool bDetected);
// XP2 declaration 0x29c1350
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29c1220
void SubscribeToSignals();
// XP2 declaration 0x29c12b0
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::SpySabotageProduction

namespace GameCore::City { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }

namespace GameCore::Game::Gossip::SpySiphonFunds {

// XP2 declaration 0x29c1380
void Handler(GameCore::PlayerTypes eSpyPlayer, GameCore::City::Instance * pkCity, bool bDetected);
// XP2 declaration 0x29c16f0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29c15c0
void SubscribeToSignals();
// XP2 declaration 0x29c1650
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::SpySiphonFunds

namespace GameCore::City { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }

namespace GameCore::Game::Gossip::SpyStealTechBoost {

// XP2 declaration 0x29c1720
void Handler(GameCore::PlayerTypes eSpyPlayer, GameCore::City::Instance * pkCity, bool bDetected);
// XP2 declaration 0x29c1a90
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29c1960
void SubscribeToSignals();
// XP2 declaration 0x29c19f0
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::SpyStealTechBoost

namespace GameCore::Diplomacy::Deal { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }

namespace GameCore::Game::Gossip::TradeDeal {

// XP2 declaration 0x29c1ac0
void Handler(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const GameCore::Diplomacy::Deal::Instance & deal);
// XP2 declaration 0x29c1df0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29c1cc0
void SubscribeToSignals();
// XP2 declaration 0x29c1d50
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::TradeDeal

namespace GameCore::Diplomacy::Deal::Item { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }

namespace GameCore::Game::Gossip::TradeRenege {

// XP2 declaration 0x29c1e20
void Handler(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const GameCore::Diplomacy::Deal::Item::Instance & deal);
// XP2 declaration 0x29c2110
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29c1fe0
void SubscribeToSignals();
// XP2 declaration 0x29c2070
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::TradeRenege

namespace GameCore::City { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Unit { class Instance; }

namespace GameCore::Game::Gossip::UnitCreated {

// XP2 declaration 0x29c2420
void Handler(const GameCore::Unit::Instance * unit, const GameCore::City::Instance * city);
// XP2 declaration 0x29c27b0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29c2680
void SubscribeToSignals();
// XP2 declaration 0x29c2710
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::UnitCreated

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Player { class Instance; }

namespace GameCore::Game::Gossip::VictoryStrategyChanged {

// XP2 declaration 0x29c27e0
void Handler(const GameCore::Player::Instance & player, int strategy, bool started);
// XP2 declaration 0x29c2b40
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29c2a10
void SubscribeToSignals();
// XP2 declaration 0x29c2aa0
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::VictoryStrategyChanged

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Player { class Instance; }

namespace GameCore::Game::Gossip::WMDBuilt {

// XP2 declaration 0x29c2b70
void Handler(GameCore::Player::Instance * builder, int count);
// XP2 declaration 0x29c2e10
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29c2ce0
void SubscribeToSignals();
// XP2 declaration 0x29c2d70
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::WMDBuilt

namespace GameCore::City { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Map::Plot { class Instance; }

namespace GameCore::Game::Gossip::WMDCityStrike {

// XP2 declaration 0x29c2e40
void Handler(GameCore::City::Instance * city, const GameCore::Map::Plot::Instance * plot, GameCore::WMDTypes eWMD);
// XP2 declaration 0x29c30e0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29c2fb0
void SubscribeToSignals();
// XP2 declaration 0x29c3040
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::WMDCityStrike

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Unit { class Instance; }

namespace GameCore::Game::Gossip::WMDStrike {

// XP2 declaration 0x29c3110
void Handler(GameCore::Unit::Instance * unit, const GameCore::Map::Plot::Instance * plot, GameCore::WMDTypes eWMD);
// XP2 declaration 0x29c33b0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29c3280
void SubscribeToSignals();
// XP2 declaration 0x29c3310
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::WMDStrike

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Player { class Instance; }

namespace GameCore::Game::Gossip::WarPreparation {

// XP2 declaration 0x29c33e0
void Handler(const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent);
// XP2 declaration 0x29c36a0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29c3570
void SubscribeToSignals();
// XP2 declaration 0x29c3600
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::WarPreparation

namespace GameCore::City { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }

namespace GameCore::Game::Gossip::WonderStarted {

// XP2 declaration 0x29c36d0
void Handler(const GameCore::City::Instance * city, GameCore::BuildingTypes building);
// XP2 declaration 0x29c3990
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29c3860
void SubscribeToSignals();
// XP2 declaration 0x29c38f0
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::WonderStarted
