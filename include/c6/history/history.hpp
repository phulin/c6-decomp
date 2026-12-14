#pragma once

#include "xp2/types.hpp"

#include "c6/components/game_components.hpp"
#include "c6/production.hpp"
#include "c6/requirements/requirements.hpp"
#include "c6/variant_keys.hpp"

#include <array>
#include <set>
#include <span>

namespace c6 { struct NotificationTarget; }
namespace c6::village { struct Plot; }
namespace c6::emergency { struct Manager; }
namespace c6::congress { struct Manager; struct Resolution; }
namespace c6::eras { struct GameEras; }
namespace c6::initialization { struct Initializer; struct StartingUnit; }
namespace c6::map_turn { struct RiverDataModel; struct VolcanoManager; }
namespace c6::requirements { struct RelationQueries; }
namespace c6::teleport_operations { struct World; }

namespace c6::history {

using Hash = std::uint32_t;
using Id = std::int32_t;
inline constexpr Hash capability = 0xdf1fe6a1, subscription_capability = 0xf10572be;
inline constexpr Hash other_player = 0xa6fe45c4, player_era = 0x4de4292b,
                      city_state = 0xd49dbf8f, building_type = 0x66241e7b;

struct Moment {
    Hash type = UINT32_MAX;
    Id actor = -1;
    PlotCoord location = PlotCoord::Default();
    Id turn = -1, era = -1, id = -1, era_score = 0;
    bool commemorated = false;
    std::vector<std::pair<Hash, Id>> extra{};
    std::string city_name{}, other_city_name{}, unit_citizen_name{};

    Moment();
    Moment(Hash, Id, PlotCoord);
    // Linux XP2 RVA 0x29610b0
    Moment(const Moment&) = default;
    // Linux XP2 RVA 0x29dcc40
    Moment(Moment&&) noexcept = default;
    // Linux XP2 RVA 0x29ddf40
    Moment& operator=(const Moment&) = default;
    // Linux XP2 RVA 0x29dce40
    Moment& operator=(Moment&&) noexcept = default;
    // Linux XP2 RVA 0x2961280
    ~Moment() = default;

    // Import ordered pairs verbatim, including duplicate keys from supplied records.
    Moment(Hash type, Id actor, PlotCoord location, std::vector<std::pair<Hash, Id>> data)
        : Moment(type, actor, location) { extra = std::move(data); }
    [[nodiscard]] Hash GetType() const;
    [[nodiscard]] Id GetActingPlayerID() const;
    [[nodiscard]] PlotCoord GetActionPlot() const;
    [[nodiscard]] Id GetExtraData(Hash key) const;
    void SetExtraData(Hash key, Id value);
    void SetGameData(const eras::GameEras*);
    void SetCityName(const std::string&);
    void SetOtherCityName(const std::string&);
    void SetUnitCitizenName(const std::string&);
    [[nodiscard]] std::string GetCityName() const;
    void SetID(Id);
    [[nodiscard]] Id GetID() const;
    void SetEraScore(Id);
    [[nodiscard]] Id GetTurn() const;
    [[nodiscard]] Id GetGameEra() const;
    void SetHasEverBeenCommemorated(bool);

public:
    // XP2 declaration 0x29dfba0
    // DWARF: AutoVariableString toString() const;
    ::xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x29dfe70
    // DWARF: Localization::String GenerateInstanceDescription() const;
    ::xp2::Type<"Localization::String"> GenerateInstanceDescription() const;
};

struct Definition {
    std::optional<Id> era_score{}, repeat_turn_cooldown{};
    Id minimum = -1, maximum = -1; // Era collection indices
    Hash obsolete = UINT32_MAX; // Era type hash, compared with the starting era
};

struct PlayerMoments {
    Id era, player;
    [[nodiscard]] bool operator()(const Moment&) const;
};
struct RivalMoments {
    Id era;
    const initialization::Player* player;
    const requirements::RelationQueries& diplomacy;
    [[nodiscard]] bool operator()(const Moment&) const;
};
struct GlobalMoments {
    Id era;
    [[nodiscard]] bool operator()(const Moment&) const;
};

struct Manager;
struct Dispatcher {
    Manager& manager;
    void HandleMoment(Moment&) const;
    [[nodiscard]] bool HasMoment(Hash, Id player) const;
    [[nodiscard]] bool HasMomentWithData(Hash, Hash key, Id value, Id player) const;
    [[nodiscard]] bool HasMomentWithActionPlot(Hash, PlotCoord, Id player) const;

public:
    // XP2 declaration 0x29eb750
    // DWARF: void Listen<GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes)> >(GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes)> slot);
    void Listen(::xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, ::xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes)>"> slot, ::xp2::Specialization<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes)>">);
    // XP2 declaration 0x29eb890
    // DWARF: void Listen<GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::PlayerTypes, GameCore::ResourceTypes)> >(GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::PlayerTypes, GameCore::ResourceTypes)> slot);
    void Listen(::xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, ::xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::ResourceTypes)>"> slot, ::xp2::Specialization<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::PlayerTypes, GameCore::ResourceTypes)>">);
    // XP2 declaration 0x29eb980
    // DWARF: void Listen<GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes)> >(GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes)> slot);
    void Listen(::xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, ::xp2::Type<"std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes)>"> slot, ::xp2::Specialization<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes)>">);
    // XP2 declaration 0x29ebac0
    // DWARF: void Listen<GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)> >(GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)> slot);
    void Listen(::xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, ::xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)>"> slot, ::xp2::Specialization<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)>">);
    // XP2 declaration 0x29ebbe0
    // DWARF: void Listen<GameCore::Message::Signal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::City::Instance *, bool)> >(GameCore::Message::Signal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (const GameCore::City::Instance *, bool)> slot);
    void Listen(::xp2::Type<"GameCore::Message::Signal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, ::xp2::Type<"std::__1::function<void (const GameCore::City::Instance *, bool)>"> slot, ::xp2::Specialization<"GameCore::Message::Signal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::City::Instance *, bool)>">);
    // XP2 declaration 0x29ebd00
    // DWARF: void Listen<GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes)> >(GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (const GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes)> slot);
    void Listen(::xp2::Type<"GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, ::xp2::Type<"std::__1::function<void (const GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes)>"> slot, ::xp2::Specialization<"GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes)>">);
    // XP2 declaration 0x29ebe40
    // DWARF: void Listen<GameCore::Message::Signal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::City::Instance *, int)> >(GameCore::Message::Signal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (const GameCore::City::Instance *, int)> slot);
    void Listen(::xp2::Type<"GameCore::Message::Signal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, ::xp2::Type<"std::__1::function<void (const GameCore::City::Instance *, int)>"> slot, ::xp2::Specialization<"GameCore::Message::Signal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::City::Instance *, int)>">);
    // XP2 declaration 0x29ebf30
    // DWARF: void Listen<GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::City::Instance *, GameCore::ResourceTypes)> >(GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (const GameCore::City::Instance *, GameCore::ResourceTypes)> slot);
    void Listen(::xp2::Type<"GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, ::xp2::Type<"std::__1::function<void (const GameCore::City::Instance *, GameCore::ResourceTypes)>"> slot, ::xp2::Specialization<"GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::City::Instance *, GameCore::ResourceTypes)>">);
    // XP2 declaration 0x29ec020
    // DWARF: void Listen<GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes)> >(GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes)> slot);
    void Listen(::xp2::Type<"GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, ::xp2::Type<"std::__1::function<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes)>"> slot, ::xp2::Specialization<"GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes)>">);
    // XP2 declaration 0x29ec110
    // DWARF: void Listen<GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::Player::Instance *, GameCore::CivicTypes)> >(GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::Player::Instance *, GameCore::CivicTypes)> slot);
    void Listen(::xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, ::xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::CivicTypes)>"> slot, ::xp2::Specialization<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::Player::Instance *, GameCore::CivicTypes)>">);
    // XP2 declaration 0x29ec200
    // DWARF: void Listen<GameCore::Message::Signal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes)> >(GameCore::Message::Signal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes)> slot);
    void Listen(::xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, ::xp2::Type<"std::__1::function<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes)>"> slot, ::xp2::Specialization<"GameCore::Message::Signal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes)>">);
    // XP2 declaration 0x29ec300
    // DWARF: void Listen<GameCore::Message::Signal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::PlayerTypes, int, bool)> >(GameCore::Message::Signal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::PlayerTypes, int, bool)> slot);
    void Listen(::xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, ::xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, int, bool)>"> slot, ::xp2::Specialization<"GameCore::Message::Signal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::PlayerTypes, int, bool)>">);
    // XP2 declaration 0x29ec3f0
    // DWARF: void Listen<GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::PlayerTypes, const GameCore::City::Instance *)> >(GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::PlayerTypes, const GameCore::City::Instance *)> slot);
    void Listen(::xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, ::xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, const GameCore::City::Instance *)>"> slot, ::xp2::Specialization<"GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::PlayerTypes, const GameCore::City::Instance *)>">);
    // XP2 declaration 0x29ec4f0
    // DWARF: void Listen<GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)> >(GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)> slot);
    void Listen(::xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, ::xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>"> slot, ::xp2::Specialization<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>">);
    // XP2 declaration 0x29ec5e0
    // DWARF: void Listen<GameCore::Message::Signal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::EraTypes, GameCore::EraTypes)> >(GameCore::Message::Signal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::EraTypes, GameCore::EraTypes)> slot);
    void Listen(::xp2::Type<"GameCore::Message::Signal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, ::xp2::Type<"std::__1::function<void (GameCore::EraTypes, GameCore::EraTypes)>"> slot, ::xp2::Specialization<"GameCore::Message::Signal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::EraTypes, GameCore::EraTypes)>">);
    // XP2 declaration 0x29ec6e0
    // DWARF: void Listen<GameCore::Message::Signal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes)> >(GameCore::Message::Signal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes)> slot);
    void Listen(::xp2::Type<"GameCore::Message::Signal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, ::xp2::Type<"std::__1::function<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes)>"> slot, ::xp2::Specialization<"GameCore::Message::Signal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes)>">);
    // XP2 declaration 0x29ec7d0
    // DWARF: void Listen<GameCore::Message::Signal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::Governor::Instance *)> >(GameCore::Message::Signal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (const GameCore::Governor::Instance *)> slot);
    void Listen(::xp2::Type<"GameCore::Message::Signal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, ::xp2::Type<"std::__1::function<void (const GameCore::Governor::Instance *)>"> slot, ::xp2::Specialization<"GameCore::Message::Signal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::Governor::Instance *)>">);
    // XP2 declaration 0x29ec8f0
    // DWARF: void Listen<GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)> >(GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)> slot);
    void Listen(::xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, ::xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)>"> slot, ::xp2::Specialization<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)>">);
    // XP2 declaration 0x29ec9e0
    // DWARF: void Listen<GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::PlayerTypes, GameCore::PlotCoord)> >(GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::PlayerTypes, GameCore::PlotCoord)> slot);
    void Listen(::xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, ::xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::PlotCoord)>"> slot, ::xp2::Specialization<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::PlayerTypes, GameCore::PlotCoord)>">);
    // XP2 declaration 0x29ecb00
    // DWARF: void Listen<GameCore::Message::Signal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::RandomEventTypes)> >(GameCore::Message::Signal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::RandomEventTypes)> slot);
    void Listen(::xp2::Type<"GameCore::Message::Signal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, ::xp2::Type<"std::__1::function<void (GameCore::RandomEventTypes)>"> slot, ::xp2::Specialization<"GameCore::Message::Signal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::RandomEventTypes)>">);
    // XP2 declaration 0x29ecc50
    // DWARF: void Listen<GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes)> >(GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes)> slot);
    void Listen(::xp2::Type<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, ::xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes)>"> slot, ::xp2::Specialization<"GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes)>">);
    // XP2 declaration 0x29ecd50
    // DWARF: void Listen<GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::Player::Instance *, GameCore::TechTypes)> >(GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::Player::Instance *, GameCore::TechTypes)> slot);
    void Listen(::xp2::Type<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, ::xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::TechTypes)>"> slot, ::xp2::Specialization<"GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::Player::Instance *, GameCore::TechTypes)>">);
    // XP2 declaration 0x29ece40
    // DWARF: void Listen<GameCore::Message::Signal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool)> >(GameCore::Message::Signal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool)> slot);
    void Listen(::xp2::Type<"GameCore::Message::Signal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, ::xp2::Type<"std::__1::function<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool)>"> slot, ::xp2::Specialization<"GameCore::Message::Signal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool)>">);
    // XP2 declaration 0x29ecf40
    // DWARF: void Listen<GameCore::Message::Signal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::Unit::Instance *)> >(GameCore::Message::Signal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (const GameCore::Unit::Instance *)> slot);
    void Listen(::xp2::Type<"GameCore::Message::Signal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, ::xp2::Type<"std::__1::function<void (const GameCore::Unit::Instance *)>"> slot, ::xp2::Specialization<"GameCore::Message::Signal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::Unit::Instance *)>">);
    // XP2 declaration 0x29ed080
    // DWARF: void Listen<GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::City::Instance *)> >(GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::City::Instance *)> slot);
    void Listen(::xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, ::xp2::Type<"std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::City::Instance *)>"> slot, ::xp2::Specialization<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::City::Instance *)>">);
    // XP2 declaration 0x29ed1c0
    // DWARF: void Listen<GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes)> >(GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes)> slot);
    void Listen(::xp2::Type<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, ::xp2::Type<"std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes)>"> slot, ::xp2::Specialization<"GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes)>">);
    // XP2 declaration 0x29ed300
    // DWARF: void Listen<GameCore::Message::Signal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes)> >(GameCore::Message::Signal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes)> slot);
    void Listen(::xp2::Type<"GameCore::Message::Signal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, ::xp2::Type<"std::__1::function<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes)>"> slot, ::xp2::Specialization<"GameCore::Message::Signal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes)>">);
    // XP2 declaration 0x29ed3f0
    // DWARF: void Listen<GameCore::Message::Signal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &)> >(GameCore::Message::Signal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &)> slot);
    void Listen(::xp2::Type<"GameCore::Message::Signal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> >"> & signal, ::xp2::Type<"std::__1::function<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &)>"> slot, ::xp2::Specialization<"GameCore::Message::Signal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &)>">);
    // XP2 declaration 0x29ed4f0
    void Shutdown();
    // XP2 declaration 0x29ed790
    // XP2 declaration 0x29eda10
    void Destruct();
    // XP2 declaration 0x29ee6a0
    static void Construct();
};

struct BuildingConstructedMomentDispatcher : Dispatcher {
    struct Pair { Id district, building; };
    std::array<Pair, 4> pairs{};
    bool Initialize();
    void OnBuildingConstructed(const found_city::Record*, Id building, Id plot, bool constructed) const;

public:
    // XP2 declaration 0x29ed5b0
    void Destruct();
    // XP2 declaration 0x29ef690
    static void Construct();
};

struct ArtifactExtracted : Dispatcher {
    bool Initialize();
    void OnSignal(const initialization::StartingUnit* unit, const Map::Plot* plot, Id work) const;

public:
    // XP2 declaration 0x29ed570
    void Destruct();
    // XP2 declaration 0x29eeed0
    static void Construct();
};

struct CongressDispatchers : Dispatcher {
    bool InitializeVictoryPoints();
    bool InitializeEmergencies();
    bool InitializeBids();
    bool InitializeVotes();
    void OnVictoryPoints(Id owner, Id delta, bool resolution) const;
    void OnEmergencyEnded(Id target, Id type, Id start) const;
    void OnSuccessfulBid(congress::Manager&, const congress::Resolution&, Id owner) const;
    void OnSuccessfulVote(congress::Manager&, const congress::Resolution&) const;

public:
    // XP2 declaration 0x29ed9f0
    void Destruct();
    // XP2 declaration 0x29f4fa0
    static void Construct();
};

struct EraDispatchers : Dispatcher {
    std::array<Hash, 4> tiers{};
    bool InitializeCivics();
    bool InitializeTechnologies();
    bool InitializeEraChanges();
    bool InitializeGovernment();
    void OnCivicCompleted(Id owner, Id civic) const;
    void OnTechCompleted(Id owner, Id tech) const;
    void OnGameEraChanged(Id old, Id era) const;
    void OnGovernmentEnacted(Id owner, Id government) const;

public:
    // XP2 declaration 0x29ed770
    void Destruct();
    // XP2 declaration 0x29f1db0
    static void Construct();
};

// All views refer to the same game. Keep the manager and these worlds stable
// for the lifetime of the signal subscriptions.
struct Manager final : components::Component {
    static const Manager* Get(const components::Game&);
    static Manager* Edit(components::Game&);
    static void RegisterComponent(components::Game&, const char*, components::Factory);
    static std::unique_ptr<Manager> CreateComponent(eras::GameEras&, const teleport_operations::World&,
                                                   const requirements::RelationQueries&, VariantKeys&);
    std::uint64_t archive_id;
    eras::GameEras& eras;
    const teleport_operations::World& cities;
    const requirements::RelationQueries& diplomacy;
    std::map<Hash, Definition> definitions{};
    bool world_builder_generating = false;
    emergency::Manager* emergencies = nullptr;
    std::span<const Hash> government_tier_hashes{}; // In tier collection order.
    const map_turn::RiverDataModel* rivers = nullptr;
    const map_turn::VolcanoManager* volcanoes = nullptr;
    std::array<BuildingTraits, 64> traits{};
    std::function<bool(std::span<const BuildingDefinition>, Id, Id)> same_or_replacement{};
    std::function<const found_city::Record*(Id)> capital{};
    std::function<void(Hash event, Id id, Hash type)> report{};

    Manager(eras::GameEras&, const teleport_operations::World&, const requirements::RelationQueries&);
    Manager(const Manager&) = delete;
    Manager& operator=(const Manager&) = delete;
    ~Manager() override;
    [[nodiscard]] const initialization::Initializer* GetParent() const;
    [[nodiscard]] initialization::Initializer* EditParent();
    void Initialize() override;
    void Initialize(VariantKeys&);
    void Uninitialize() override;
    void SubscribeToSignals();
    void UnsubscribeFromSignals();
    void Reset();
    [[nodiscard]] const std::vector<Moment>& GetMomentList() const;
    [[nodiscard]] const Moment* GetMomentByID(Id) const;
    [[nodiscard]] Moment* EditMomentByID(Id);
    [[nodiscard]] Id GetEraScore(Hash type, Id player) const;
    void FindTopMoments(Id limit, std::vector<Moment>&, const std::function<bool(const Moment&)>&) const;
    void FindPlayerTopMoments(Id era, Id player, Id limit, std::vector<Moment>&) const;
    void FindRivalTopMoments(Id era, Id player, Id limit, std::vector<Moment>&) const;
    void FindGlobalTopMoments(Id era, Id limit, std::vector<Moment>&) const;
    void HandleMoment(Moment&);

    // Resolved subtype indices with ShowMoment disabled on their parent hut.
    std::set<Id> hidden_hut_subtypes{};
    requirements::Unsubscribe SubscribeFindNewContinent();
    void OnFindNewContinent(Id player, Id continent);
    requirements::Unsubscribe SubscribeFindWonder();
    void OnFindWonder(Id player, Id feature, PlotCoord);
    requirements::Unsubscribe SubscribePantheonFounded();
    void OnPantheonFounded(Id player, Id belief);
    requirements::Unsubscribe SubscribePlayerGaveInfluenceToken();
    requirements::Unsubscribe SubscribeUnitTriggerGoodyHut();
    void OnUnitTriggerGoodyHut(const initialization::StartingUnit* unit, Id subtype);
    requirements::Unsubscribe SubscribePlotTriggerGoodyHut();
    void OnPlotTriggerGoodyHut(const village::Plot* plot, Id subtype);
    requirements::Unsubscribe SubscribeWarDeclared();
    void OnWarDeclared(Id owner, Id target, Hash type, bool);
    requirements::Unsubscribe SubscribeWorldCircumnavigated();
    void OnWorldCircumnavigated(Id player, PlotCoord location);
    requirements::Unsubscribe SubscribePlayersMet();
    requirements::Unsubscribe SubscribeImprovementDestroyedByUnit();
    requirements::Unsubscribe SubscribePlayerLevyMilitary();
    void OnPlayersMet(Id first, Id second);
    void VisitCampNeighbor(const Map::Plot*, Id owner, NotificationTarget& result) const;
    void OnImprovementDestroyedByUnit(Id type, const initialization::StartingUnit*);
    void VisitLevyNeighbor(const Map::Plot*, Id owner, Id& result) const;
    void OnPlayerLevyMilitary(Id owner, Id target);

private:
    friend struct ArtifactExtracted;
    friend struct CongressDispatchers;
    friend struct ReligionDispatchers;
    friend struct UnitDispatchers;
    friend struct EraDispatchers;
    friend struct BuildingConstructedMomentDispatcher;
    friend std::ostream& operator<<(std::ostream&, const Manager&);
    friend std::istream& operator>>(std::istream&, Manager&);
    VariantKeys* keys = nullptr;
    friend struct CityBuiltMomentDispatcher;
    friend struct CityPopulationChangedMomentDispatcher;
    friend struct CityTransferredMomentDispatcher;
    friend struct CombatOccurredMomentDispatcher;
    friend struct DisloyalCityKeptMomentDispatcher;
    friend struct ResourceMonopolyGained;
    friend struct NationalParkCreatedDispatcher;
    friend struct ProjectCompletedMomentDispatcher;
    friend struct DistrictConstructedMomentDispatcher;
    friend struct ImprovementConstructedMomentDispatcher;
    friend struct CoastalFloodMitigated;
    friend struct RiverFloodMitigated;
    friend struct RandomEventSeaLevelDispatcher;
    friend struct CityPowerGeneratedFromResource;
    friend struct TradingPostChangedDispatcher;
    friend struct RouteChangedDispatched;
    void clear_handles();
    std::vector<Moment> moments{};
    Id next_id = 0;
    std::vector<requirements::Unsubscribe> listeners{}, dispatcher_listeners{};

public:
    // XP2 declaration 0x29dbb70
    void Destruct();
};

} // namespace c6::history
