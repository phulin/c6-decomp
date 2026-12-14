#pragma once

#include "GameCore/Game/Gossip/Occurrence.hpp"
#include "GameCore/Game/Gossip/OccurrenceData.hpp"

#include <memory>
#include <type_traits>

namespace GameCore::Game::Gossip {

namespace detail {
// XP2 declaration 0x29b6f40
// XP2 declaration 0x29b7280
bool Describe(const Occurrence&, const AgendaData&, Localization::String&, const Player::Instance&, Localization::String&);
// XP2 declaration 0x29b7820
bool Describe(const Occurrence&, const AnarchyData&, Localization::String&, const Player::Instance&, Localization::String&);
// XP2 declaration 0x29b7ae0
// XP2 declaration 0x29be2b0
bool Describe(const Occurrence&, const ArtifactData&, Localization::String&, const Player::Instance&, Localization::String&);
// XP2 declaration 0x29b8740
bool Describe(const Occurrence&, const CityBuildingData&, Localization::String&, const Player::Instance&, Localization::String&);
// XP2 declaration 0x29c3760
bool DescribeWonderStarted(const Occurrence&, const CityBuildingData&, Localization::String&, const Player::Instance&, Localization::String&);
// XP2 declaration 0x29b7da0
// XP2 declaration 0x29b8080
// XP2 declaration 0x29b8fa0
// XP2 declaration 0x29bdcf0
bool Describe(const Occurrence&, const CityData&, Localization::String&, const Player::Instance&, Localization::String&);
// XP2 declaration 0x29b8d10
bool DescribeCityBesieged(const Occurrence&, const CityData&, Localization::String&, const Player::Instance&, Localization::String&);
// XP2 declaration 0x29bab30
bool Describe(const Occurrence&, const CityDistrictData&, Localization::String&, const Player::Instance&, Localization::String&);
// XP2 declaration 0x29b9850
bool Describe(const Occurrence&, const CityStateData&, Localization::String&, const Player::Instance&, Localization::String&);
// XP2 declaration 0x29b9270
bool Describe(const Occurrence&, const ConquerCityData&, Localization::String&, const Player::Instance&, Localization::String&);
// XP2 declaration 0x29b9b10
void SendGossipToAi(const OccurrenceInstance<ConquerCityData, GossipTypes::GOSSIP_CONQUER_CITY>&, Player::Instance&);
// XP2 declaration 0x29b9b60
bool DescribeConquerCity(const Occurrence&, const ConquerCityData&, Localization::String&, const Player::Instance&, Localization::String&);
// XP2 declaration 0x29bbbd0
bool Describe(const Occurrence&, const GovernmentData&, Localization::String&, const Player::Instance&, Localization::String&);
// XP2 declaration 0x29bb920
bool Describe(const Occurrence&, const GreatPersonData&, Localization::String&, const Player::Instance&, Localization::String&);
// XP2 declaration 0x29b7560
// XP2 declaration 0x29b9550
// XP2 declaration 0x29ba1e0
// XP2 declaration 0x29ba4b0
// XP2 declaration 0x29ba770
// XP2 declaration 0x29bb3a0
// XP2 declaration 0x29bae00
// XP2 declaration 0x29bb0d0
// XP2 declaration 0x29be830
// XP2 declaration 0x29c1b40
// XP2 declaration 0x29c1ea0
bool Describe(const Occurrence&, const OtherPlayerData&, Localization::String&, const Player::Instance&, Localization::String&);
// XP2 declaration 0x29bc190
// XP2 declaration 0x29c3460
bool DescribeWarPlans(const Occurrence&, const OtherPlayerData&, Localization::String&, const Player::Instance&, Localization::String&);
// XP2 declaration 0x29c1c10
void SendGossipToAi(const OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_TRADE_DEAL>&, Player::Instance&);
// XP2 declaration 0x29c1f70
void SendGossipToAi(const OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_TRADE_RENEGE>&, Player::Instance&);
// XP2 declaration 0x29bd340
bool Describe(const Occurrence&, const PlayerBeliefData&, Localization::String&, const Player::Instance&, Localization::String&);
// XP2 declaration 0x29b9f40
bool Describe(const Occurrence&, const PlayerCivicData&, Localization::String&, const Player::Instance&, Localization::String&);
// XP2 declaration 0x29bb660
bool Describe(const Occurrence&, const PlayerEraData&, Localization::String&, const Player::Instance&, Localization::String&);
// XP2 declaration 0x29bca30
bool Describe(const Occurrence&, const PlayerFeatureData&, Localization::String&, const Player::Instance&, Localization::String&);
// XP2 declaration 0x29be540
bool Describe(const Occurrence&, const PlayerReligionData&, Localization::String&, const Player::Instance&, Localization::String&);
// XP2 declaration 0x29bc460
bool DescribeInquisitionLaunched(const Occurrence&, const PlayerReligionData&, Localization::String&, const Player::Instance&, Localization::String&);
// XP2 declaration 0x29bd050
bool DescribeNewReligiousMajority(const Occurrence&, const PlayerReligionData&, Localization::String&, const Player::Instance&, Localization::String&);
// XP2 declaration 0x29beb90
bool Describe(const Occurrence&, const PlayerTechData&, Localization::String&, const Player::Instance&, Localization::String&);
// XP2 declaration 0x29b8390
bool Describe(const Occurrence&, const PlotData&, Localization::String&, const Player::Instance&, Localization::String&);
// XP2 declaration 0x29bc710
bool DescribeNationalParkCreated(const Occurrence&, const PlotData&, Localization::String&, const Player::Instance&, Localization::String&);
// XP2 declaration 0x29bd9f0
bool Describe(const Occurrence&, const PolicyData&, Localization::String&, const Player::Instance&, Localization::String&);
// XP2 declaration 0x29bdff0
// XP2 declaration 0x29bf4b0
bool Describe(const Occurrence&, const ProjectData&, Localization::String&, const Player::Instance&, Localization::String&);
// XP2 declaration 0x29bee80
bool Describe(const Occurrence&, const RandomEventData&, Localization::String&, const Player::Instance&, Localization::String&);
// XP2 declaration 0x29bf1b0
bool Describe(const Occurrence&, const RockConcertData&, Localization::String&, const Player::Instance&, Localization::String&);
// XP2 declaration 0x29bf7a0
// XP2 declaration 0x29bfe70
// XP2 declaration 0x29c0210
// XP2 declaration 0x29c05b0
// XP2 declaration 0x29c0950
// XP2 declaration 0x29c0cf0
// XP2 declaration 0x29c1090
// XP2 declaration 0x29c1430
// XP2 declaration 0x29c17d0
bool Describe(const Occurrence&, const SpyData&, Localization::String&, const Player::Instance&, Localization::String&);
// XP2 declaration 0x29bfb40
bool DescribeSpyCaptured(const Occurrence&, const SpyData&, Localization::String&, const Player::Instance&, Localization::String&);
// XP2 declaration 0x29bfc40
void SendGossipToAi(const OccurrenceInstance<SpyData, GossipTypes::GOSSIP_SPY_CAPTURED>&, Player::Instance&);
// XP2 declaration 0x29c28b0
bool Describe(const Occurrence&, const StrategyData&, Localization::String&, const Player::Instance&, Localization::String&);
// XP2 declaration 0x29c21f0
bool Describe(const Occurrence&, const UnitData&, Localization::String&, const Player::Instance&, Localization::String&);
// XP2 declaration 0x29c2530
bool DescribeTrainUnit(const Occurrence&, const UnitData&, Localization::String&, const Player::Instance&, Localization::String&);
// XP2 declaration 0x29c31a0
bool DescribeWmdStrike(const Occurrence&, const UnitData&, Localization::String&, const Player::Instance&, Localization::String&);
// XP2 declaration 0x29bd600
bool Describe(const Occurrence&, const UnitImprovementBuildingData&, Localization::String&, const Player::Instance&, Localization::String&);
// XP2 declaration 0x29b8a50
bool Describe(const Occurrence&, const UnitImprovementData&, Localization::String&, const Player::Instance&, Localization::String&);
// XP2 declaration 0x29bbed0
// XP2 declaration 0x29bcd30
bool Describe(const Occurrence&, const UnitPromotionData&, Localization::String&, const Player::Instance&, Localization::String&);
// XP2 declaration 0x29c2bf0
bool Describe(const Occurrence&, const WMDData&, Localization::String&, const Player::Instance&, Localization::String&);
// XP2 declaration 0x29c2ca0
void SendGossipToAi(const OccurrenceInstance<WMDData, GossipTypes::GOSSIP_WMD_BUILT>&, Player::Instance&);
// XP2 declaration 0x29c2ed0
bool Describe(const Occurrence&, const WMDStrikeData&, Localization::String&, const Player::Instance&, Localization::String&);

// Linux XP2 template Gossip.SendGossipToAi
inline void SendGossipToAi(const Occurrence&, Player::Instance&) {}

} // namespace detail

template<class T, GossipTypes idTypeT>
class OccurrenceInstance : public Occurrence {
public:
    using DataType = T;
    DataType data;
    PlayerTypes m_eOtherPlayer;

    // Linux XP2 template Gossip.Default
    OccurrenceInstance() : Occurrence(idTypeT) {}

    // Linux XP2 template Gossip.Player
    explicit OccurrenceInstance(PlayerTypes player) : Occurrence(idTypeT, player) {}

    // Linux XP2 template Gossip.~OccurrenceInstance
    ~OccurrenceInstance() override = default;

    // Linux XP2 template Gossip.GetInstanceType
    static constexpr GossipTypes GetInstanceType() { return idTypeT; }

    // Linux XP2 template Gossip.CreateBase
    static std::unique_ptr<Occurrence> CreateBase() {
        return std::make_unique<OccurrenceInstance>();
    }

    // Linux XP2 template Gossip.Create
    static std::unique_ptr<OccurrenceInstance> Create(PlayerTypes player) {
        return std::make_unique<OccurrenceInstance>(player);
    }

    // Linux XP2 template Gossip.GetOtherPlayer
    PlayerTypes GetOtherPlayer() const override {
        if constexpr (std::is_same_v<T, AgendaData> ||
                      (std::is_same_v<T, OtherPlayerData> &&
                       idTypeT != GossipTypes::GOSSIP_ATTACK_LAUNCHED &&
                       idTypeT != GossipTypes::GOSSIP_TRADE_RENEGE &&
                       idTypeT != GossipTypes::GOSSIP_WAR_PREPARATION))
            return data.eOtherPlayer;
        return PlayerTypes{-1};
    }

    void SendGossipToAi(Player::Instance& viewer) const override {
        detail::SendGossipToAi(*this, viewer);
    }

    // Linux XP2 template Gossip.Read
    void Read(Input& in) override {
        Occurrence::Read(in);
        T::Serialize(in, data);
    }

    // Linux XP2 template Gossip.Write
    void Write(Output& out) const override {
        Occurrence::Write(out);
        T::Serialize(out, data);
    }

    bool GetDescription(Localization::String& text, const Player::Instance& player,
                        Localization::String& civ) const override {
        if constexpr (idTypeT == GossipTypes::GOSSIP_WONDER_STARTED)
            return detail::DescribeWonderStarted(*this, data, text, player, civ);
        if constexpr (idTypeT == GossipTypes::GOSSIP_CITY_BESIEGED)
            return detail::DescribeCityBesieged(*this, data, text, player, civ);
        if constexpr (idTypeT == GossipTypes::GOSSIP_CONQUER_CITY)
            return detail::DescribeConquerCity(*this, data, text, player, civ);
        if constexpr (idTypeT == GossipTypes::GOSSIP_ATTACK_LAUNCHED || idTypeT == GossipTypes::GOSSIP_WAR_PREPARATION)
            return detail::DescribeWarPlans(*this, data, text, player, civ);
        if constexpr (idTypeT == GossipTypes::GOSSIP_INQUISITION_LAUNCHED)
            return detail::DescribeInquisitionLaunched(*this, data, text, player, civ);
        if constexpr (idTypeT == GossipTypes::GOSSIP_NEW_RELIGIOUS_MAJORITY)
            return detail::DescribeNewReligiousMajority(*this, data, text, player, civ);
        if constexpr (idTypeT == GossipTypes::GOSSIP_NATIONAL_PARK_CREATED)
            return detail::DescribeNationalParkCreated(*this, data, text, player, civ);
        if constexpr (idTypeT == GossipTypes::GOSSIP_SPY_CAPTURED)
            return detail::DescribeSpyCaptured(*this, data, text, player, civ);
        if constexpr (idTypeT == GossipTypes::GOSSIP_TRAIN_UNIT)
            return detail::DescribeTrainUnit(*this, data, text, player, civ);
        if constexpr (idTypeT == GossipTypes::GOSSIP_WMD_STRIKE)
            return detail::DescribeWmdStrike(*this, data, text, player, civ);
        return detail::Describe(*this, data, text, player, civ);
    }
};

} // namespace GameCore::Game::Gossip
