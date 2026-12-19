#include "GameCore/Game/Gossip/OccurrenceInstance.hpp"
#include "AutoVariableString.hpp"

// XP2 test 0x29b6f40 OccurrenceInstance::GetDescription
// XP2 test 0x29b7280 OccurrenceInstance::GetDescription
// XP2 test 0x29b7820 OccurrenceInstance::GetDescription
// XP2 test 0x29b7ae0 OccurrenceInstance::GetDescription
// XP2 test 0x29be2b0 OccurrenceInstance::GetDescription
// XP2 test 0x29b8740 OccurrenceInstance::GetDescription
// XP2 test 0x29c3760 OccurrenceInstance::GetDescription
// XP2 test 0x29b7da0 OccurrenceInstance::GetDescription
// XP2 test 0x29b8080 OccurrenceInstance::GetDescription
// XP2 test 0x29b8fa0 OccurrenceInstance::GetDescription
// XP2 test 0x29bdcf0 OccurrenceInstance::GetDescription
// XP2 test 0x29b8d10 OccurrenceInstance::GetDescription
// XP2 test 0x29bab30 OccurrenceInstance::GetDescription
// XP2 test 0x29b9850 OccurrenceInstance::GetDescription
// XP2 test 0x29b9270 OccurrenceInstance::GetDescription
// XP2 test 0x29b9b10 OccurrenceInstance::SendGossipToAi
// XP2 test 0x29b9b60 OccurrenceInstance::GetDescription
// XP2 test 0x29bbbd0 OccurrenceInstance::GetDescription
// XP2 test 0x29bb920 OccurrenceInstance::GetDescription
// XP2 test 0x29b7560 OccurrenceInstance::GetDescription
// XP2 test 0x29b9550 OccurrenceInstance::GetDescription
// XP2 test 0x29ba1e0 OccurrenceInstance::GetDescription
// XP2 test 0x29ba4b0 OccurrenceInstance::GetDescription
// XP2 test 0x29ba770 OccurrenceInstance::GetDescription
// XP2 test 0x29bb3a0 OccurrenceInstance::GetDescription
// XP2 test 0x29bae00 OccurrenceInstance::GetDescription
// XP2 test 0x29bb0d0 OccurrenceInstance::GetDescription
// XP2 test 0x29be830 OccurrenceInstance::GetDescription
// XP2 test 0x29c1b40 OccurrenceInstance::GetDescription
// XP2 test 0x29c1ea0 OccurrenceInstance::GetDescription
// XP2 test 0x29bc190 OccurrenceInstance::GetDescription
// XP2 test 0x29c3460 OccurrenceInstance::GetDescription
// XP2 test 0x29c1c10 OccurrenceInstance::SendGossipToAi
// XP2 test 0x29c1f70 OccurrenceInstance::SendGossipToAi
// XP2 test 0x29bd340 OccurrenceInstance::GetDescription
// XP2 test 0x29b9f40 OccurrenceInstance::GetDescription
// XP2 test 0x29bb660 OccurrenceInstance::GetDescription
// XP2 test 0x29bca30 OccurrenceInstance::GetDescription
// XP2 test 0x29be540 OccurrenceInstance::GetDescription
// XP2 test 0x29bc460 OccurrenceInstance::GetDescription
// XP2 test 0x29bd050 OccurrenceInstance::GetDescription
// XP2 test 0x29beb90 OccurrenceInstance::GetDescription
// XP2 test 0x29b8390 OccurrenceInstance::GetDescription
// XP2 test 0x29bc710 OccurrenceInstance::GetDescription
// XP2 test 0x29bd9f0 OccurrenceInstance::GetDescription
// XP2 test 0x29bdff0 OccurrenceInstance::GetDescription
// XP2 test 0x29bf4b0 OccurrenceInstance::GetDescription
// XP2 test 0x29bee80 OccurrenceInstance::GetDescription
// XP2 test 0x29bf1b0 OccurrenceInstance::GetDescription
// XP2 test 0x29bf7a0 OccurrenceInstance::GetDescription
// XP2 test 0x29bfe70 OccurrenceInstance::GetDescription
// XP2 test 0x29c0210 OccurrenceInstance::GetDescription
// XP2 test 0x29c05b0 OccurrenceInstance::GetDescription
// XP2 test 0x29c0950 OccurrenceInstance::GetDescription
// XP2 test 0x29c0cf0 OccurrenceInstance::GetDescription
// XP2 test 0x29c1090 OccurrenceInstance::GetDescription
// XP2 test 0x29c1430 OccurrenceInstance::GetDescription
// XP2 test 0x29c17d0 OccurrenceInstance::GetDescription
// XP2 test 0x29bfb40 OccurrenceInstance::GetDescription
// XP2 test 0x29bfc40 OccurrenceInstance::SendGossipToAi
// XP2 test 0x29c28b0 OccurrenceInstance::GetDescription
// XP2 test 0x29c21f0 OccurrenceInstance::GetDescription
// XP2 test 0x29c2530 OccurrenceInstance::GetDescription
// XP2 test 0x29c31a0 OccurrenceInstance::GetDescription
// XP2 test 0x29bd600 OccurrenceInstance::GetDescription
// XP2 test 0x29b8a50 OccurrenceInstance::GetDescription
// XP2 test 0x29bbed0 OccurrenceInstance::GetDescription
// XP2 test 0x29bcd30 OccurrenceInstance::GetDescription
// XP2 test 0x29c2bf0 OccurrenceInstance::GetDescription
// XP2 test 0x29c2ca0 OccurrenceInstance::SendGossipToAi
// XP2 test 0x29c2ed0 OccurrenceInstance::GetDescription

#include "GameCore/Game/Initialization.hpp"

#include <sstream>

namespace {
using namespace GameCore::Game::Gossip;
using GameCore::GossipTypes;
using GameCore::PlayerTypes;
using enum GossipTypes;

std::string words(std::initializer_list<std::uint32_t> values) {
    std::string result;
    for (auto value : values)
        for (int shift = 0; shift < 32; shift += 8)
            result.push_back(static_cast<char>(value >> shift));
    return result;
}

struct Fixture {
    std::uint32_t hashes[21] = {101,102,103,104,105,106,107,108,109,110,111,
                                112,113,114,115,116,117,118,119,120,121};
    GameCore::Player::Instance viewer{};
    OccurrenceRules rules{
        {hashes, 2}, {hashes+2, 1}, {hashes+3, 1}, {hashes+4, 1}, {hashes+5, 1},
        {hashes+6, 1}, {hashes+7, 1}, {hashes+8, 1}, {hashes+9, 1}, {hashes+10, 1},
        {hashes+11, 1}, {hashes+12, 1}, {hashes+13, 1}, {hashes+14, 1}, {hashes+15, 1},
        {hashes+16, 1}, {hashes+17, 1}, {hashes+18, 1}, {hashes+19, 1}, {hashes+20, 1}
    };

    template<class Data, GossipTypes Kind>
    void occurrences(const std::string& payload, int other) {
        using Event = OccurrenceInstance<Data, Kind>;
        auto item = Event::Create(PlayerTypes{9});
        auto base = Event::CreateBase();
        if (!dynamic_cast<Event*>(base.get()) || base->GetType() != Kind ||
            base->m_iGameTurn != -1 || base->m_eViewedPlayer != PlayerTypes{-1} ||
            item->GetType() != Event::GetInstanceType() || item->GetType() != Kind ||
            item->m_iGameTurn != -1 || item->m_eViewedPlayer != PlayerTypes{9})
            throw std::runtime_error("factory or base initialization");

        if constexpr (std::is_same_v<Data, PlotData>)
            if (item->data.kCoord.x != -9999 || item->data.kCoord.y != -9999)
                throw std::runtime_error("plot default");
        if constexpr (std::is_same_v<Data, RockConcertData>)
            if (!item->data.szBandName.empty()) throw std::runtime_error("band name default");

        // The owner field after data is neither serialized nor used for visibility.
        item->m_eOtherPlayer = PlayerTypes{17};
        auto bytes = words({static_cast<std::uint32_t>(Kind), 203, 3, 6}) + payload;
        std::istringstream source(bytes + "!");
        Input in{source, rules};
        Occurrence& event = *item;
        event.Read(in);
        if (source.get() != '!' || event.GetType() != Kind || event.m_iGameTurn != 203 ||
            event.m_eViewedPlayer != PlayerTypes{3} || item->m_eOtherPlayer != PlayerTypes{17} ||
            event.GetOtherPlayer() != static_cast<PlayerTypes>(other))
            throw std::runtime_error("gossip input or visibility");

        if constexpr (Kind != GOSSIP_CONQUER_CITY && Kind != GOSSIP_TRADE_DEAL &&
                      Kind != GOSSIP_TRADE_RENEGE && Kind != GOSSIP_SPY_CAPTURED &&
                      Kind != GOSSIP_WMD_BUILT)
            event.SendGossipToAi(viewer);

        std::ostringstream saved;
        Output out{saved, rules};
        event.Write(out);
        if constexpr (Kind == GOSSIP_ANARCHY_BEGINS) {
            if (item->data.eNewGov != GameCore::GovernmentTypes{1} ||
                item->data.eOldGov != GameCore::GovernmentTypes{0})
                throw std::runtime_error("anarchy input order");
            bytes = words({0x6fff3f20, 203, 3, 6, 101, 102, 4});
        }
        if (saved.str() != bytes) throw std::runtime_error("gossip output");
    }

    template<class Data, GossipTypes... Kinds>
    void streams(const std::string& payload, int other = -1) {
        (occurrences<Data, Kinds>(payload, other), ...);
    }
};

void streams() {
    Fixture f;
    f.streams<AgendaData, GOSSIP_AGENDA_KUDOS, GOSSIP_AGENDA_WARNING>(words({5, 11, 7, 0xfedcba98}), 7);
    f.streams<AnarchyData, GOSSIP_ANARCHY_BEGINS>(words({102, 101, 4}));
    f.streams<ArtifactData, GOSSIP_ARTIFACT_EXTRACTED, GOSSIP_RELIC_RECEIVED>(words({103}));
    f.streams<CityBuildingData, GOSSIP_CONSTRUCT_BUILDING, GOSSIP_WONDER_STARTED>(words({76, 104}));
    f.streams<CityData, GOSSIP_BARBARIAN_INVASION_STARTED, GOSSIP_BARBARIAN_RAID_STARTED,
              GOSSIP_CITY_BESIEGED, GOSSIP_FOUND_CITY, GOSSIP_POWERED_CITY>(words({0x80000110}));
    f.streams<CityDistrictData, GOSSIP_CONSTRUCT_DISTRICT>(words({15, 105}));
    f.streams<CityStateData, GOSSIP_CITY_STATE_INFLUENCE>(words({12, 3}));
    f.streams<ConquerCityData, GOSSIP_CITY_LIBERATED, GOSSIP_CONQUER_CITY>(words({6, 23}));
    f.streams<GovernmentData, GOSSIP_CHANGE_GOVERNMENT>(words({102}));
    f.streams<GreatPersonData, GOSSIP_GREATPERSON_CREATED>(words({106, 107, 108}));
    f.streams<OtherPlayerData, GOSSIP_ALLIED, GOSSIP_CITY_RAZED, GOSSIP_DECLARED_FRIENDSHIP,
              GOSSIP_DELEGATION, GOSSIP_DENOUNCED, GOSSIP_EMBASSY, GOSSIP_MAKE_DOW,
              GOSSIP_RECEIVE_DOW, GOSSIP_RESEARCH_AGREEMENT, GOSSIP_TRADE_DEAL>(words({7}), 7);
    f.streams<OtherPlayerData, GOSSIP_ATTACK_LAUNCHED, GOSSIP_TRADE_RENEGE, GOSSIP_WAR_PREPARATION>(words({7}));
    f.streams<PlayerBeliefData, GOSSIP_CREATE_PANTHEON>(words({109}));
    f.streams<PlayerCivicData, GOSSIP_CULTUREVATE_CIVIC>(words({110}));
    f.streams<PlayerEraData, GOSSIP_ERA_CHANGED>(words({111, UINT32_MAX}));
    f.streams<PlayerFeatureData, GOSSIP_FIND_NATURAL_WONDER>(words({112}));
    f.streams<PlayerReligionData, GOSSIP_FOUND_RELIGION, GOSSIP_INQUISITION_LAUNCHED,
              GOSSIP_NEW_RELIGIOUS_MAJORITY>(words({113}));
    f.streams<PlayerTechData, GOSSIP_RESEARCH_TECH>(words({114}));
    f.streams<PlotData, GOSSIP_BEACH_RESORT_CREATED, GOSSIP_NATIONAL_PARK_CREATED>(words({8, 44}));
    f.streams<PolicyData, GOSSIP_POLICY_ENACTED>(words({115}));
    f.streams<ProjectData, GOSSIP_PROJECT_STARTED, GOSSIP_SPACE_RACE_PROJECT_COMPLETED>(words({116}));
    f.streams<RandomEventData, GOSSIP_RANDOM_EVENT>(words({117}));
    f.streams<RockConcertData, GOSSIP_ROCK_CONCERT>(words({6, 77, 21}) + "World Touring Players" + words({118}));
    f.streams<SpyData, GOSSIP_SPY_BREACH_DAM, GOSSIP_SPY_CAPTURED, GOSSIP_SPY_DISRUPT_ROCKETRY,
              GOSSIP_SPY_FOMENT_UNREST, GOSSIP_SPY_GREAT_WORK_HEIST, GOSSIP_SPY_NEUTRALIZE_GOVERNOR,
              GOSSIP_SPY_RECRUIT_PARTISANS, GOSSIP_SPY_SABOTAGE_PRODUCTION, GOSSIP_SPY_SIPHON_FUNDS,
              GOSSIP_SPY_STEAL_TECH_BOOST>(words({7, 14}) + '\1');
    f.streams<StrategyData, GOSSIP_VICTORY_STRATEGY_CHANGED>(words({119}) + '\1');
    f.streams<UnitData, GOSSIP_TRAIN_SETTLER, GOSSIP_TRAIN_UNIT, GOSSIP_WMD_STRIKE>(words({106}));
    f.streams<UnitImprovementBuildingData, GOSSIP_PILLAGE>(words({106, 120, 104, 105}));
    f.streams<UnitImprovementData, GOSSIP_CLEAR_CAMP>(words({106, 120}));
    f.streams<UnitPromotionData, GOSSIP_LAND_UNIT_LEVEL, GOSSIP_NAVAL_UNIT_LEVEL>(words({106, 121}));
    f.streams<WMDData, GOSSIP_WMD_BUILT>(words({2}));
    f.streams<WMDStrikeData, GOSSIP_WMD_CITY_STRIKE>(words({42}));

    OccurrenceInstance<AnarchyData, GOSSIP_ANARCHY_BEGINS> event;
    if (event.toString() != "m_eType = 1878998816, m_iGameTurn = -1, m_eViewedPlayer = -1")
        throw std::logic_error("default occurrence text");
    AutoVariableString archive("event: ");
    if (&(archive << event) != &archive ||
        archive != "event: m_eType = 1878998816, m_iGameTurn = -1, m_eViewedPlayer = -1")
        throw std::logic_error("occurrence append");
    event.data.iTurns = 91;
    std::istringstream truncated(words({0x8061f96e, 8, 2, 6, 1, 999}));
    Input in{truncated, f.rules};
    try {
        event.Read(in);
        throw std::logic_error("accepted truncated payload");
    } catch (const std::runtime_error&) {
        if (event.toString() != "m_eType = -2141062802, m_iGameTurn = 8, m_eViewedPlayer = 2")
            throw std::logic_error("signed type in occurrence text");
        if (event.GetType() != GOSSIP_POWERED_CITY || event.GetInstanceType() != GOSSIP_ANARCHY_BEGINS ||
            event.data.iTurns != 91 || event.data.eNewGov != GameCore::GovernmentTypes{1} ||
            event.data.eOldGov != GameCore::GovernmentTypes{-1})
            throw std::logic_error("partial input, index or unknown hash handling");
    }
}
} // namespace

int main() { streams(); }
