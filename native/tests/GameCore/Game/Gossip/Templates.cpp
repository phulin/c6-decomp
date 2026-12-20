#include "GameCore/Game/Gossip/OccurrenceInstance.inl"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

#include <cassert>
#include <cstdlib>
#include <memory>

namespace {
using namespace GameCore;
using namespace GameCore::Game::Gossip;

int plotConstructions;
int liveNames;
const Occurrence* base;
const void* payload;
const void* stream;

class Output final : public Serialization::OStream {
public:
    bool IsOpen() const override { return true; }
    size_t GetOffset() const override { return 0; }
    void SetOffset(size_t) override { std::abort(); }
    int Write(const void*, size_t) override { std::abort(); }
    int Write(const Platform::MemoryBuffer&) override { std::abort(); }
};
} // namespace

// Test doubles isolate the template calls from pending serialization,
// localization and AI implementations. No stream bytes are interpreted.
namespace GameCore {
template<>
TPlotCoord2<int>::TPlotCoord2() = default;
PlotCoord::PlotCoord() { ++plotConstructions; }
} // namespace GameCore

namespace Types {
template<>
Ptr64Support::Storage<const char>::Storage() : ptr(nullptr) {}
template<>
ptr64<const char>::ptr64() = default;
} // namespace Types

namespace String {
template<>
Base<ASCII>::Base() = default;
template<>
Base<ASCII>::~Base() = default;
template<>
BasicT<Platform::StaticHeapAllocator<5, 0>, ASCII>::BasicT() { ++liveNames; }
template<>
BasicT<Platform::StaticHeapAllocator<5, 0>, ASCII>::~BasicT() { --liveNames; }
} // namespace String

namespace GameCore::Game::Gossip {
void Occurrence::Read(Serialization::IStream& input) {
    assert(!base && !payload);
    base = this;
    stream = &input;
}

void Occurrence::Write(Serialization::OStream& output) const {
    assert(!base && !payload);
    base = this;
    stream = &output;
}

template<class T, GossipTypes kind>
bool OccurrenceInstance<T, kind>::GetDescription(
    Localization::String&, const Player::Instance&, Localization::String&) const {
    std::abort();
}

template<>
void OccurrenceInstance<ConquerCityData, GossipTypes::GOSSIP_CONQUER_CITY>::SendGossipToAi(
    Player::Instance&) const { std::abort(); }
template<>
void OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_TRADE_DEAL>::SendGossipToAi(
    Player::Instance&) const { std::abort(); }
template<>
void OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_TRADE_RENEGE>::SendGossipToAi(
    Player::Instance&) const { std::abort(); }
template<>
void OccurrenceInstance<SpyData, GossipTypes::GOSSIP_SPY_CAPTURED>::SendGossipToAi(
    Player::Instance&) const { std::abort(); }
template<>
void OccurrenceInstance<WMDData, GossipTypes::GOSSIP_WMD_BUILT>::SendGossipToAi(
    Player::Instance&) const { std::abort(); }
} // namespace GameCore::Game::Gossip

namespace Serialization {
OStream::~OStream() = default;
bool OStream::IsMemoryStream() const { return false; }

template<class Stream, class T>
Stream& record(Stream& io, T& data) {
    assert(base && !payload && stream == &io);
    payload = &data;
    return io;
}

IStream& operator>>(IStream& in, AgendaData& data) { return record(in, data); }
OStream& operator<<(OStream& out, const AgendaData& data) { return record(out, data); }
IStream& operator>>(IStream& in, AnarchyData& data) { return record(in, data); }
OStream& operator<<(OStream& out, const AnarchyData& data) { return record(out, data); }
IStream& operator>>(IStream& in, ArtifactData& data) { return record(in, data); }
OStream& operator<<(OStream& out, const ArtifactData& data) { return record(out, data); }
IStream& operator>>(IStream& in, CityBuildingData& data) { return record(in, data); }
OStream& operator<<(OStream& out, const CityBuildingData& data) { return record(out, data); }
IStream& operator>>(IStream& in, CityData& data) { return record(in, data); }
OStream& operator<<(OStream& out, const CityData& data) { return record(out, data); }
IStream& operator>>(IStream& in, CityDistrictData& data) { return record(in, data); }
OStream& operator<<(OStream& out, const CityDistrictData& data) { return record(out, data); }
IStream& operator>>(IStream& in, CityStateData& data) { return record(in, data); }
OStream& operator<<(OStream& out, const CityStateData& data) { return record(out, data); }
IStream& operator>>(IStream& in, ConquerCityData& data) { return record(in, data); }
OStream& operator<<(OStream& out, const ConquerCityData& data) { return record(out, data); }
IStream& operator>>(IStream& in, GovernmentData& data) { return record(in, data); }
OStream& operator<<(OStream& out, const GovernmentData& data) { return record(out, data); }
IStream& operator>>(IStream& in, GreatPersonData& data) { return record(in, data); }
OStream& operator<<(OStream& out, const GreatPersonData& data) { return record(out, data); }
IStream& operator>>(IStream& in, OtherPlayerData& data) { return record(in, data); }
OStream& operator<<(OStream& out, const OtherPlayerData& data) { return record(out, data); }
IStream& operator>>(IStream& in, PlayerBeliefData& data) { return record(in, data); }
OStream& operator<<(OStream& out, const PlayerBeliefData& data) { return record(out, data); }
IStream& operator>>(IStream& in, PlayerCivicData& data) { return record(in, data); }
OStream& operator<<(OStream& out, const PlayerCivicData& data) { return record(out, data); }
IStream& operator>>(IStream& in, PlayerEraData& data) { return record(in, data); }
OStream& operator<<(OStream& out, const PlayerEraData& data) { return record(out, data); }
IStream& operator>>(IStream& in, PlayerFeatureData& data) { return record(in, data); }
OStream& operator<<(OStream& out, const PlayerFeatureData& data) { return record(out, data); }
IStream& operator>>(IStream& in, PlayerReligionData& data) { return record(in, data); }
OStream& operator<<(OStream& out, const PlayerReligionData& data) { return record(out, data); }
IStream& operator>>(IStream& in, PlayerTechData& data) { return record(in, data); }
OStream& operator<<(OStream& out, const PlayerTechData& data) { return record(out, data); }
IStream& operator>>(IStream& in, RockConcertData& data) { return record(in, data); }
OStream& operator<<(OStream& out, const RockConcertData& data) { return record(out, data); }
IStream& operator>>(IStream& in, PlotData& data) { return record(in, data); }
OStream& operator<<(OStream& out, const PlotData& data) { return record(out, data); }
IStream& operator>>(IStream& in, PolicyData& data) { return record(in, data); }
OStream& operator<<(OStream& out, const PolicyData& data) { return record(out, data); }
IStream& operator>>(IStream& in, ProjectData& data) { return record(in, data); }
OStream& operator<<(OStream& out, const ProjectData& data) { return record(out, data); }
IStream& operator>>(IStream& in, RandomEventData& data) { return record(in, data); }
OStream& operator<<(OStream& out, const RandomEventData& data) { return record(out, data); }
IStream& operator>>(IStream& in, SpyData& data) { return record(in, data); }
OStream& operator<<(OStream& out, const SpyData& data) { return record(out, data); }
IStream& operator>>(IStream& in, StrategyData& data) { return record(in, data); }
OStream& operator<<(OStream& out, const StrategyData& data) { return record(out, data); }
IStream& operator>>(IStream& in, UnitData& data) { return record(in, data); }
OStream& operator<<(OStream& out, const UnitData& data) { return record(out, data); }
IStream& operator>>(IStream& in, UnitImprovementBuildingData& data) { return record(in, data); }
OStream& operator<<(OStream& out, const UnitImprovementBuildingData& data) { return record(out, data); }
IStream& operator>>(IStream& in, UnitImprovementData& data) { return record(in, data); }
OStream& operator<<(OStream& out, const UnitImprovementData& data) { return record(out, data); }
IStream& operator>>(IStream& in, UnitPromotionData& data) { return record(in, data); }
OStream& operator<<(OStream& out, const UnitPromotionData& data) { return record(out, data); }
IStream& operator>>(IStream& in, WMDData& data) { return record(in, data); }
OStream& operator<<(OStream& out, const WMDData& data) { return record(out, data); }
IStream& operator>>(IStream& in, WMDStrikeData& data) { return record(in, data); }
OStream& operator<<(OStream& out, const WMDStrikeData& data) { return record(out, data); }
} // namespace Serialization

namespace {
template<class T, GossipTypes kind, size_t size>
void check(bool visible = false) {
    using Event = OccurrenceInstance<T, kind>;
    static_assert(sizeof(Event) == size);
    static_assert(std::is_same_v<decltype(Event::CreateBase()), Occurrence*>);
    static_assert(std::is_same_v<decltype(Event::Create(PlayerTypes{4})), Event*>);
    assert(Event::GetInstanceType() == kind);

    std::unique_ptr<Event> empty(static_cast<Event*>(Event::CreateBase()));
    assert(empty->m_eType == kind && empty->m_iGameTurn == -1);
    assert(empty->m_eViewedPlayer == PlayerTypes::NO_PLAYER);

    std::unique_ptr<Event> event(Event::Create(PlayerTypes{4}));
    assert(event->m_eType == kind && event->m_iGameTurn == -1);
    assert(event->m_eViewedPlayer == PlayerTypes{4});
    event->m_eOtherPlayer = PlayerTypes{9};
    if constexpr (std::is_same_v<T, AgendaData> || std::is_same_v<T, OtherPlayerData>)
        event->data.eOtherPlayer = PlayerTypes{7};
    Occurrence& occurrence = *event;
    assert(occurrence.GetOtherPlayer() == (visible ? PlayerTypes{7} : PlayerTypes::NO_PLAYER));

    Serialization::IStream input;
    occurrence.Read(input);
    assert(base == event.get() && payload == &event->data && stream == &input);
    payload = base = nullptr;
    Output output;
    occurrence.Write(output);
    assert(base == event.get() && payload == &event->data && stream == &output);
    payload = base = nullptr;
    if constexpr (std::is_same_v<T, RockConcertData>)
        assert(liveNames == 2);
}
} // namespace

int main() {
    check<ArtifactData, GossipTypes::GOSSIP_ARTIFACT_EXTRACTED, 0x20>();
    check<ArtifactData, GossipTypes::GOSSIP_RELIC_RECEIVED, 0x20>();
    check<CityBuildingData, GossipTypes::GOSSIP_CONSTRUCT_BUILDING, 0x20>();
    check<CityBuildingData, GossipTypes::GOSSIP_WONDER_STARTED, 0x20>();
    check<CityData, GossipTypes::GOSSIP_BARBARIAN_INVASION_STARTED, 0x20>();
    check<CityData, GossipTypes::GOSSIP_BARBARIAN_RAID_STARTED, 0x20>();
    check<CityData, GossipTypes::GOSSIP_CITY_BESIEGED, 0x20>();
    check<CityData, GossipTypes::GOSSIP_FOUND_CITY, 0x20>();
    check<CityData, GossipTypes::GOSSIP_POWERED_CITY, 0x20>();
    check<CityDistrictData, GossipTypes::GOSSIP_CONSTRUCT_DISTRICT, 0x20>();
    check<CityStateData, GossipTypes::GOSSIP_CITY_STATE_INFLUENCE, 0x20>();
    check<ConquerCityData, GossipTypes::GOSSIP_CITY_LIBERATED, 0x20>();
    check<ConquerCityData, GossipTypes::GOSSIP_CONQUER_CITY, 0x20>();
    check<GovernmentData, GossipTypes::GOSSIP_CHANGE_GOVERNMENT, 0x20>();
    check<OtherPlayerData, GossipTypes::GOSSIP_ALLIED, 0x20>(true);
    check<OtherPlayerData, GossipTypes::GOSSIP_ATTACK_LAUNCHED, 0x20>();
    check<OtherPlayerData, GossipTypes::GOSSIP_CITY_RAZED, 0x20>(true);
    check<OtherPlayerData, GossipTypes::GOSSIP_DECLARED_FRIENDSHIP, 0x20>(true);
    check<OtherPlayerData, GossipTypes::GOSSIP_DELEGATION, 0x20>(true);
    check<OtherPlayerData, GossipTypes::GOSSIP_DENOUNCED, 0x20>(true);
    check<OtherPlayerData, GossipTypes::GOSSIP_EMBASSY, 0x20>(true);
    check<OtherPlayerData, GossipTypes::GOSSIP_MAKE_DOW, 0x20>(true);
    check<OtherPlayerData, GossipTypes::GOSSIP_RECEIVE_DOW, 0x20>(true);
    check<OtherPlayerData, GossipTypes::GOSSIP_RESEARCH_AGREEMENT, 0x20>(true);
    check<OtherPlayerData, GossipTypes::GOSSIP_TRADE_DEAL, 0x20>(true);
    check<OtherPlayerData, GossipTypes::GOSSIP_TRADE_RENEGE, 0x20>();
    check<OtherPlayerData, GossipTypes::GOSSIP_WAR_PREPARATION, 0x20>();
    check<PlayerBeliefData, GossipTypes::GOSSIP_CREATE_PANTHEON, 0x20>();
    check<PlayerCivicData, GossipTypes::GOSSIP_CULTUREVATE_CIVIC, 0x20>();
    check<PlayerEraData, GossipTypes::GOSSIP_ERA_CHANGED, 0x20>();
    check<PlayerFeatureData, GossipTypes::GOSSIP_FIND_NATURAL_WONDER, 0x20>();
    check<PlayerReligionData, GossipTypes::GOSSIP_FOUND_RELIGION, 0x20>();
    check<PlayerReligionData, GossipTypes::GOSSIP_INQUISITION_LAUNCHED, 0x20>();
    check<PlayerReligionData, GossipTypes::GOSSIP_NEW_RELIGIOUS_MAJORITY, 0x20>();
    check<PlayerTechData, GossipTypes::GOSSIP_RESEARCH_TECH, 0x20>();
    check<PolicyData, GossipTypes::GOSSIP_POLICY_ENACTED, 0x20>();
    check<ProjectData, GossipTypes::GOSSIP_PROJECT_STARTED, 0x20>();
    check<ProjectData, GossipTypes::GOSSIP_SPACE_RACE_PROJECT_COMPLETED, 0x20>();
    check<RandomEventData, GossipTypes::GOSSIP_RANDOM_EVENT, 0x20>();
    check<StrategyData, GossipTypes::GOSSIP_VICTORY_STRATEGY_CHANGED, 0x20>();
    check<UnitData, GossipTypes::GOSSIP_TRAIN_SETTLER, 0x20>();
    check<UnitData, GossipTypes::GOSSIP_TRAIN_UNIT, 0x20>();
    check<UnitData, GossipTypes::GOSSIP_WMD_STRIKE, 0x20>();
    check<UnitImprovementData, GossipTypes::GOSSIP_CLEAR_CAMP, 0x20>();
    check<UnitPromotionData, GossipTypes::GOSSIP_LAND_UNIT_LEVEL, 0x20>();
    check<UnitPromotionData, GossipTypes::GOSSIP_NAVAL_UNIT_LEVEL, 0x20>();
    check<WMDData, GossipTypes::GOSSIP_WMD_BUILT, 0x20>();
    check<WMDStrikeData, GossipTypes::GOSSIP_WMD_CITY_STRIKE, 0x20>();
    check<PlotData, GossipTypes::GOSSIP_BEACH_RESORT_CREATED, 0x20>();
    check<PlotData, GossipTypes::GOSSIP_NATIONAL_PARK_CREATED, 0x20>();
    check<AgendaData, GossipTypes::GOSSIP_AGENDA_WARNING, 0x28>(true);
    check<AnarchyData, GossipTypes::GOSSIP_ANARCHY_BEGINS, 0x28>();
    check<GreatPersonData, GossipTypes::GOSSIP_GREATPERSON_CREATED, 0x28>();
    check<SpyData, GossipTypes::GOSSIP_SPY_BREACH_DAM, 0x28>();
    check<SpyData, GossipTypes::GOSSIP_SPY_CAPTURED, 0x28>();
    check<SpyData, GossipTypes::GOSSIP_SPY_DISRUPT_ROCKETRY, 0x28>();
    check<SpyData, GossipTypes::GOSSIP_SPY_FOMENT_UNREST, 0x28>();
    check<SpyData, GossipTypes::GOSSIP_SPY_GREAT_WORK_HEIST, 0x28>();
    check<SpyData, GossipTypes::GOSSIP_SPY_NEUTRALIZE_GOVERNOR, 0x28>();
    check<SpyData, GossipTypes::GOSSIP_SPY_RECRUIT_PARTISANS, 0x28>();
    check<SpyData, GossipTypes::GOSSIP_SPY_SABOTAGE_PRODUCTION, 0x28>();
    check<SpyData, GossipTypes::GOSSIP_SPY_SIPHON_FUNDS, 0x28>();
    check<SpyData, GossipTypes::GOSSIP_SPY_STEAL_TECH_BOOST, 0x28>();
    check<UnitImprovementBuildingData, GossipTypes::GOSSIP_PILLAGE, 0x28>();
    check<AgendaData, GossipTypes::GOSSIP_AGENDA_KUDOS, 0x28>(true);
    check<RockConcertData, GossipTypes::GOSSIP_ROCK_CONCERT, 0x38>();
    assert(liveNames == 0 && plotConstructions == 4);
}
