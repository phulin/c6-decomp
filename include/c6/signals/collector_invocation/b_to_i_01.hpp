#pragma once

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::CollectorAnd<bool>, bool (GameCore::AI::Control::ControlPriority)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::CollectorAnd<bool>, bool (GameCore::AI::Control::ControlPriority)> {
public:
    /* template argument  = GameCore::Message::CollectorAnd<bool> */
    // No separate body
    bool Invoke(GameCore::Message::CollectorAnd<bool> &, const std::__1::function<bool (GameCore::AI::Control::ControlPriority)> &, GameCore::AI::Control::ControlPriority);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::CollectorOr<bool>, bool (GameCore::AI::Control::ControlPriority)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::CollectorOr<bool>, bool (GameCore::AI::Control::ControlPriority)> {
public:
    /* template argument  = GameCore::Message::CollectorOr<bool> */
    // XP2 declaration 0x2026e50
    bool Invoke(GameCore::Message::CollectorOr<bool> & collector, const std::__1::function<bool (GameCore::AI::Control::ControlPriority)> & cbf, GameCore::AI::Control::ControlPriority args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::CollectorOr<bool>, bool (GameCore::AI::Control::Handle &)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::CollectorOr<bool>, bool (GameCore::AI::Control::Handle &)> {
public:
    /* template argument  = GameCore::Message::CollectorOr<bool> */
    // XP2 declaration 0x20271e0
    bool Invoke(GameCore::Message::CollectorOr<bool> & collector, const std::__1::function<bool (GameCore::AI::Control::Handle &)> & cbf, GameCore::AI::Control::Handle & args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void ()>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void ()> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x243f570
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void ()> & cbf);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2053290
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *)> & cbf, GameCore::AI::AiEvent args, GameCore::AI::GameModifierAnalysis * args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::AI::Control::ControlPriority)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::AI::Control::ControlPriority)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2027070
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::AI::Control::ControlPriority)> & cbf, GameCore::AI::Control::ControlPriority args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::AI::Control::ControlPriority, bool)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::AI::Control::ControlPriority, bool)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // No separate body
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> &, const std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> &, GameCore::AI::Control::ControlPriority, bool);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Barbarian::Instance *)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Barbarian::Instance *)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x283e020
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Barbarian::Instance *)> & cbf, GameCore::Barbarian::Instance * args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Barbarian::Instance *, int)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Barbarian::Instance *, int)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x282c290
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Barbarian::Instance *, int)> & cbf, GameCore::Barbarian::Instance * args, int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x26b3830
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *)> & cbf, GameCore::BarbarianNameTypes args, const GameCore::City::Instance * args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::BuildingTypes, unsigned int)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::BuildingTypes, unsigned int)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2862130
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::BuildingTypes, unsigned int)> & cbf, GameCore::BuildingTypes args, unsigned int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x287ebe0
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::City::Instance *)> & cbf, GameCore::City::Instance * args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2a1ae30
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes)> & cbf, GameCore::City::Instance * args, GameCore::BeliefTypes args, GameCore::BeliefTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, GameCore::BuildingTypes)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, GameCore::BuildingTypes)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2862000
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::City::Instance *, GameCore::BuildingTypes)> & cbf, GameCore::City::Instance * args, GameCore::BuildingTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2862080
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool)> & cbf, GameCore::City::Instance * args, GameCore::BuildingTypes args, int args, bool args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, GameCore::ContinentTypes)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, GameCore::ContinentTypes)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2a64bd0
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::City::Instance *, GameCore::ContinentTypes)> & cbf, GameCore::City::Instance * args, GameCore::ContinentTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, GameCore::GreatWorkTypes)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, GameCore::GreatWorkTypes)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x26547a0
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::City::Instance *, GameCore::GreatWorkTypes)> & cbf, GameCore::City::Instance * args, GameCore::GreatWorkTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, GameCore::Player::Instance &)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, GameCore::Player::Instance &)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2c0e970
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::City::Instance *, GameCore::Player::Instance &)> & cbf, GameCore::City::Instance * args, GameCore::Player::Instance & args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, bool)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, bool)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2a64a60
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::City::Instance *, bool)> & cbf, GameCore::City::Instance * args, bool args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::CivicTypes)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::CivicTypes)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2a9a660
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::CivicTypes)> & cbf, GameCore::CivicTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::District::Instance *)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::District::Instance *)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2887020
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::District::Instance *)> & cbf, GameCore::District::Instance * args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::District::Instance *, bool)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::District::Instance *, bool)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2929b50
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::District::Instance *, bool)> & cbf, GameCore::District::Instance * args, bool args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::DistrictTypes)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::DistrictTypes)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2862510
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::DistrictTypes)> & cbf, GameCore::DistrictTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::DistrictTypes, unsigned int)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::DistrictTypes, unsigned int)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2929ad0
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::DistrictTypes, unsigned int)> & cbf, GameCore::DistrictTypes args, unsigned int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::EraTypes, GameCore::EraTypes)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::EraTypes, GameCore::EraTypes)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x29a7d80
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::EraTypes, GameCore::EraTypes)> & cbf, GameCore::EraTypes args, GameCore::EraTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Map::Instance *)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Map::Instance *)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2a4d1a0
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Map::Instance *)> & cbf, GameCore::Map::Instance * args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2d19de0
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes)> & cbf, GameCore::Map::Plot::Instance * args, GameCore::FeatureTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2df36c0
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes)> & cbf, GameCore::Player::CityID args, GameCore::CoastalLowlandTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::CityID, GameCore::Player::CityID)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::CityID, GameCore::Player::CityID)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2c0e9f0
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Player::CityID, GameCore::Player::CityID)> & cbf, GameCore::Player::CityID args, GameCore::Player::CityID args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance &, GameCore::Player::Instance &, int)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance &, GameCore::Player::Instance &, int)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x29930f0
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Player::Instance &, GameCore::Player::Instance &, int)> & cbf, GameCore::Player::Instance & args, GameCore::Player::Instance & args, int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x263f730
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Player::Instance *)> & cbf, GameCore::Player::Instance * args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2b4e270
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes)> & cbf, GameCore::Player::Instance * args, GameCore::AgendaTypes args, GameCore::DiplomaticVisibilityTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::CivicTypes)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::CivicTypes)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2a9b330
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Player::Instance *, GameCore::CivicTypes)> & cbf, GameCore::Player::Instance * args, GameCore::CivicTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::EraTypes)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::EraTypes)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2aefc40
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Player::Instance *, GameCore::EraTypes)> & cbf, GameCore::Player::Instance * args, GameCore::EraTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::GovernmentTypes)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::GovernmentTypes)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2a9a3a0
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Player::Instance *, GameCore::GovernmentTypes)> & cbf, GameCore::Player::Instance * args, GameCore::GovernmentTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2b1bf80
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>)> & cbf, GameCore::Player::Instance * args, GameCore::GreatPersonClassTypes args, FixedPointT<8> args, FixedPointT<8> args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::Player::Instance *)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::Player::Instance *)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2993170
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Player::Instance *, GameCore::Player::Instance *)> & cbf, GameCore::Player::Instance * args, GameCore::Player::Instance * args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2c0e8a0
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID)> & cbf, GameCore::Player::Instance * args, GameCore::Player::Instance * args, GameCore::Player::CityID args, GameCore::Player::CityID args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2c0ec00
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool)> & cbf, GameCore::Player::Instance * args, GameCore::Player::Instance * args, GameCore::Player::CityID args, GameCore::Player::CityID args, bool args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2ad8190
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &)> & cbf, GameCore::Player::Instance * args, GameCore::Player::Instance * args, const GameCore::City::Instance & args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, bool)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, bool)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2b2adf0
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Player::Instance *, bool)> & cbf, GameCore::Player::Instance * args, bool args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, int)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, int)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x24a4500
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Player::Instance *, int)> & cbf, GameCore::Player::Instance * args, int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, FixedPointT<8>)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, FixedPointT<8>)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2b6ae40
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlayerTypes, FixedPointT<8>)> & cbf, GameCore::PlayerTypes args, FixedPointT<8> args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2b6aee0
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>)> & cbf, GameCore::PlayerTypes args, FixedPointT<8> args, FixedPointT<8> args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::BeliefTypes)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::BeliefTypes)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2a1aec0
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlayerTypes, GameCore::BeliefTypes)> & cbf, GameCore::PlayerTypes args, GameCore::BeliefTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::City::Instance *)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::City::Instance *)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x281a6b0
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance *)> & cbf, GameCore::PlayerTypes args, GameCore::City::Instance * args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2884810
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID)> & cbf, GameCore::PlayerTypes args, GameCore::City::Instance * args, GameCore::Map::Plot::Instance * args, GameCore::Player::CityID args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::City::Instance *, bool)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::City::Instance *, bool)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2bea520
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool)> & cbf, GameCore::PlayerTypes args, GameCore::City::Instance * args, bool args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::ContinentTypes)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::ContinentTypes)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2bc5cd0
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlayerTypes, GameCore::ContinentTypes)> & cbf, GameCore::PlayerTypes args, GameCore::ContinentTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::DefeatTypes)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::DefeatTypes)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2a36330
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlayerTypes, GameCore::DefeatTypes)> & cbf, GameCore::PlayerTypes args, GameCore::DefeatTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x293a9f0
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)> & cbf, GameCore::PlayerTypes args, GameCore::EmergencyTypes args, int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2aefd90
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes)> & cbf, GameCore::PlayerTypes args, GameCore::EraTypes args, GameCore::EraTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::GreatWorkTypes)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::GreatWorkTypes)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x297f5f0
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes)> & cbf, GameCore::PlayerTypes args, GameCore::GreatWorkTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2c6afa0
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &)> & cbf, GameCore::PlayerTypes args, GameCore::PlayerTypes args, const GameCore::Diplomacy::Deal::Instance & args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2a1ada0
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)> & cbf, GameCore::PlayerTypes args, GameCore::ReligionTypes args, GameCore::BeliefTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, const GameCore::City::Instance *)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, const GameCore::City::Instance *)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x281a630
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlayerTypes, const GameCore::City::Instance *)> & cbf, GameCore::PlayerTypes args, const GameCore::City::Instance * args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x28e2720
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *)> & cbf, GameCore::PlayerTypes args, const GameCore::City::Instance * args, const GameCore::Unit::Instance * args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2bcaea0
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID)> & cbf, GameCore::PlotCoord args, GameCore::Player::CityID args, GameCore::Player::CityID args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2c0e7d0
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID)> & cbf, GameCore::ResourceTypes args, GameCore::Player::CityID args, GameCore::Player::CityID args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x263efb0
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Unit::Instance *)> & cbf, GameCore::Unit::Instance * args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2b09160
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes)> & cbf, GameCore::Unit::Instance * args, GameCore::GoodyHutTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2d7d210
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes)> & cbf, GameCore::Unit::Instance * args, GameCore::GreatPersonIndividualTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, GameCore::HeroClassTypes)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, GameCore::HeroClassTypes)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2660360
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes)> & cbf, GameCore::Unit::Instance * args, GameCore::HeroClassTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2d9dd60
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes)> & cbf, GameCore::Unit::Instance * args, GameCore::Map::Plot::Instance * args, GameCore::GreatWorkTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, const GameCore::City::Instance *)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, const GameCore::City::Instance *)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x24e7b80
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Unit::Instance *, const GameCore::City::Instance *)> & cbf, GameCore::Unit::Instance * args, const GameCore::City::Instance * args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, int)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, int)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2bf2030
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Unit::Instance *, int)> & cbf, GameCore::Unit::Instance * args, int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, unsigned int)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, unsigned int)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x26a46a0
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Unit::Instance *, unsigned int)> & cbf, GameCore::Unit::Instance * args, unsigned int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (bool)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (bool)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2696120
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (bool)> & cbf, bool args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance &)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance &)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x28b7ec0
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::City::Instance &)> & cbf, const GameCore::City::Instance & args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance *)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance *)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x28b8010
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::City::Instance *)> & cbf, const GameCore::City::Instance * args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x286c2a0
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool)> & cbf, const GameCore::City::Instance * args, GameCore::BuildingTypes args, bool args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x28bd0f0
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes)> & cbf, const GameCore::City::Instance * args, GameCore::PlayerTypes args, GameCore::CityTransferTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance *, bool)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance *, bool)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x28c2560
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::City::Instance *, bool)> & cbf, const GameCore::City::Instance * args, bool args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance *, int)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance *, int)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x28b7f90
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::City::Instance *, int)> & cbf, const GameCore::City::Instance * args, int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance *, unsigned int, int)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance *, unsigned int, int)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2477370
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::City::Instance *, unsigned int, int)> & cbf, const GameCore::City::Instance * args, unsigned int args, int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Governor::Instance *)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Governor::Instance *)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2b10990
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Governor::Instance *)> & cbf, const GameCore::Governor::Instance * args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2b10a10
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes)> & cbf, const GameCore::Governor::Instance * args, GameCore::GovernorPromotionTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Governor::Instance *, const GameCore::City::Instance *)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Governor::Instance *, const GameCore::City::Instance *)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2a38f60
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *)> & cbf, const GameCore::Governor::Instance * args, const GameCore::City::Instance * args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2b091e0
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes)> & cbf, const GameCore::Map::Plot::Instance * args, GameCore::GoodyHutTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance &, int, bool)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance &, int, bool)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x21de790
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Player::Instance &, int, bool)> & cbf, const GameCore::Player::Instance & args, int args, bool args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2b4df40
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Player::Instance *)> & cbf, const GameCore::Player::Instance * args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2a9a420
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int)> & cbf, const GameCore::Player::Instance * args, GameCore::GovernmentTypes args, GameCore::GovernmentTypes args, int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, GameCore::HeroClassTypes)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, GameCore::HeroClassTypes)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x26a3e10
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Player::Instance *, GameCore::HeroClassTypes)> & cbf, const GameCore::Player::Instance * args, GameCore::HeroClassTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, const GameCore::Player::Instance *)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, const GameCore::Player::Instance *)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x29931f0
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *)> & cbf, const GameCore::Player::Instance * args, const GameCore::Player::Instance * args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2083c10
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &)> & cbf, const GameCore::Player::Instance * args, const GameCore::Player::Instance * args, GameCore::Diplomacy::Deal::ProposalAction args, const GameCore::Diplomacy::Deal::Instance & args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2ad85f0
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int)> & cbf, const GameCore::Player::Instance * args, const GameCore::Player::Instance * args, unsigned int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, int)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, int)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2b89d10
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Player::Instance *, int)> & cbf, const GameCore::Player::Instance * args, int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, int, int)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, int, int)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2bc7fa0
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Player::Instance *, int, int)> & cbf, const GameCore::Player::Instance * args, int args, int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, unsigned int, int)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, unsigned int, int)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x249ae50
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Player::Instance *, unsigned int, int)> & cbf, const GameCore::Player::Instance * args, unsigned int args, int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x28e1a80
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Unit::Instance *)> & cbf, const GameCore::Unit::Instance * args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *, GameCore::ContinentTypes)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *, GameCore::ContinentTypes)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2bc5d50
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Unit::Instance *, GameCore::ContinentTypes)> & cbf, const GameCore::Unit::Instance * args, GameCore::ContinentTypes args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x28e1b00
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int)> & cbf, const GameCore::Unit::Instance * args, GameCore::ImprovementTypes args, GameCore::BuildingTypes args, GameCore::DistrictTypes args, int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x28e1990
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *)> & cbf, const GameCore::Unit::Instance * args, const GameCore::Unit::Instance * args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *, int)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *, int)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2c19430
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Unit::Instance *, int)> & cbf, const GameCore::Unit::Instance * args, int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *, int, int)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *, int, int)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x28e1bc0
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Unit::Instance *, int, int)> & cbf, const GameCore::Unit::Instance * args, int args, int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const std::__1::shared_ptr<GameEffects::IModifierObject> &)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (const std::__1::shared_ptr<GameEffects::IModifierObject> &)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x25ded90
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const std::__1::shared_ptr<GameEffects::IModifierObject> &)> & cbf, const std::__1::shared_ptr<GameEffects::IModifierObject> & args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (unsigned int)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (unsigned int)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2a0d980
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (unsigned int)> & cbf, unsigned int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (unsigned int, int)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (unsigned int, int)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x26b3670
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (unsigned int, int)> & cbf, unsigned int args, int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (unsigned int, unsigned int)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Message::SignalBase::CollectorDefault<void>, void (unsigned int, unsigned int)> {
public:
    /* template argument  = GameCore::Message::SignalBase::CollectorDefault<void> */
    // XP2 declaration 0x2a0da00
    bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (unsigned int, unsigned int)> & cbf, unsigned int args, unsigned int args);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Message::SignalBase::CollectorInvocation<GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > >, Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int)>
namespace GameCore::Message::SignalBase {
struct CollectorInvocation<GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > >, Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int)> {
public:
    /* template argument  = GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > > */
    // XP2 declaration 0x20273d0
    bool Invoke(GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > > & collector, const std::__1::function<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int)> & cbf, GameCore::AI::Control::ControlPriority args, int args, bool args, unsigned int args);
};
}
#endif // XP2 scaffold
