#pragma once

#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"

namespace c6::found_city { struct Record; }

namespace c6::contact {

using diplomacy::Id;
using diplomacy::Int;
inline constexpr Id minor = 0xc2577075;

// Reference fields are true when the definition resolves. The trading post
// trait comes from the XP1 extension with the same type hash.
struct VisibilitySource {
    Int index;
    bool tech = false, trader = false, delegate = false, trait = false;
    bool ally = false, spy = false, great_person = false, trade_post_trait = false;
    Int level_required = 0;
};

struct FirstMeeting {
    static diplomacy::Statement Create(Id type, Int from, Int to);
    static void SetHospitalityCityLocation(diplomacy::Statement&, PlotCoord location);
};

bool HasTradingPostInOpponentCity(const trade::Manager&, Int player, Int other, bool active_only);

struct Manager {
    initialization::Initializer& game;
    diplomacy::DiplomaticRelations& relations;
    diplomacy::Manager& sessions;
    Int hospitality_distance;
    const visibility::Manager* visibility = nullptr;
    std::function<Int(const Map::Plot&)> owner{};
    std::function<Id(const Map::Plot&)> owning_city{};
    std::vector<VisibilitySource> sources{};
    std::function<Int(Int player, Int target)> spying_level{};
    std::function<skip_turn::Manager*(NotificationTarget)> edit_unit{};
    std::function<void(Id event, NotificationTarget, Int first, Int second)> report{};
    std::function<void(Id type, Int recipient, Int other, PlotCoord)> notify{};
    std::function<void(Int first, Int second)> players_met{};

    void CompleteMovement(NotificationTarget source) const;
    [[nodiscard]] const found_city::Record* FindClosest(Int player, const Map::Plot&,
                                                      bool prefer_owner, Int expected_owner) const;
    void Meet(Int first, Int second, const Map::Plot* plot, NotificationTarget source);
    void ViewPlot(Int viewer, const Map::Plot*, Int origin, bool flag, visibility::State, NotificationTarget);
    void ViewUnit(Int viewer, const TurnUnit*, const Map::Plot*, Int origin, bool flag, NotificationTarget);
    void UnitMoved(const TurnUnit&, PlotCoord previous);
};

} // namespace c6::contact
