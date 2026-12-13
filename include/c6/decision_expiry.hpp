#pragma once

#include "c6/blocking.hpp"

namespace c6 {

namespace congress { struct Manager; }
namespace eras { struct GameEras; }
namespace governors { struct Governors; }
namespace great_people { struct GreatPeople; }
namespace influence { struct Player; struct PlayerInfluence; struct Recipient; }
namespace player_operations { struct Archaeology; }
namespace religion { struct PlayerReligion; struct GameReligion; }
namespace world { struct Religion; struct Congress; }
struct PlayerEspionage;
struct SpyDecisionUnit;

struct TargetCity {
    bool delayed_death;
    PlotCoord location;
};

// Borrow the components of the owner whose notifications are being refreshed.
// The spans follow native iteration order and may be empty.
struct DecisionSources {
    std::span<const player_operations::Archaeology> archaeology{};
    const religion::GameReligion* religions = nullptr;
    const religion::PlayerReligion* religion = nullptr;
    const world::Religion* faith = nullptr;
    const PlayerEspionage* espionage = nullptr;
    std::span<const SpyDecisionUnit> own_units{}, major_units{};
    const great_people::GreatPeople* people = nullptr;
    const eras::GameEras* eras = nullptr;
    const congress::Manager* congress = nullptr;
    const world::Congress* sessions = nullptr;
    const influence::PlayerInfluence* influence = nullptr;
    const influence::Player* sender = nullptr;
    std::span<const influence::Recipient> recipients{};
    const governors::Governors* governors = nullptr;
    std::function<std::optional<TargetCity>(NotificationTarget)> city{};
};

namespace decisions {

bool AcknowledgeEmergencyExpired(const PlayerDecisions&);
bool ChooseArtifactPlayerExpired(const PlayerDecisions&);
bool ChooseBeliefExpired(const PlayerDecisions&);
bool ChooseDragnetPriorityExpired(const PlayerDecisions&);
bool ChooseEscapeRouteExpired(const PlayerDecisions&);
bool ChoosePantheonExpired(const PlayerDecisions&);
bool ChooseReligionExpired(const PlayerDecisions&);
bool ClaimGreatPersonExpired(const PlayerDecisions&);
bool CongressInSessionExpired(const PlayerDecisions&);
bool CongressResultsExpired();
bool ConsiderCongressExpired(const PlayerDecisions&);
bool ConsiderDisloyalCityExpired(const PlayerDecisions&);
bool ForeignCityBecameFreeCityExpired(const Notification&, const PlayerDecisions&);
bool GiveInfluenceTokenExpired(const PlayerDecisions&);
bool GovernorIdleExpired(const PlayerDecisions&);
bool GovernorOpportunityExpired(const PlayerDecisions&);
bool GovernorPromotionExpired(const PlayerDecisions&);
bool PlayerDefeatedExpired(const Notification&);
bool PromoteUnitExpired(const PromoteUnit&);

} // namespace decisions
} // namespace c6

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Reporting::Notification::ForeignCityBecameFreeCity
namespace GameCore::Reporting::Notification {
class ForeignCityBecameFreeCity : public GameCore::Reporting::Notification::Instance {
public:
    // XP2 declaration 0x2d2ccb0
    virtual ~ForeignCityBecameFreeCity();  // virtual slot 0
    // XP2 declaration 0x2d2cb20
    ForeignCityBecameFreeCity();
    // XP2 declaration 0x2d2cbd0
    static void Register();
    // XP2 declaration 0x2d2cc20
    static void Unregister();
protected:
    // XP2 declaration 0x2d2cc00
    static GameCore::Reporting::Notification::Instance * Create(GameCore::Notifications::Types eType, GameCore::PlayerTypes ePlayer, bool bIsAuto, const Data::TypedVariantKeyedContainer * pkParameters);
};
}
#endif // XP2 scaffold
