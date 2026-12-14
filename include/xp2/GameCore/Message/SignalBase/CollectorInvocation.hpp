#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Message::SignalBase {

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::CollectorOr<bool>, bool (GameCore::AI::Control::ControlPriority)">> {
public:
    // XP2 declaration 0x2026e50
    // DWARF: bool Invoke(GameCore::Message::CollectorOr<bool> & collector, const std::__1::function<bool (GameCore::AI::Control::ControlPriority)> & cbf, GameCore::AI::Control::ControlPriority args);
    bool Invoke(xp2::Type<"GameCore::Message::CollectorOr<bool>"> & collector, const xp2::Type<"std::__1::function<bool (GameCore::AI::Control::ControlPriority)>"> & cbf, GameCore::AI::Control::ControlPriority args);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::CollectorOr<bool>, bool (GameCore::AI::Control::Handle &)">> {
public:
    // XP2 declaration 0x20271e0
    // DWARF: bool Invoke(GameCore::Message::CollectorOr<bool> & collector, const std::__1::function<bool (GameCore::AI::Control::Handle &)> & cbf, GameCore::AI::Control::Handle & args);
    bool Invoke(xp2::Type<"GameCore::Message::CollectorOr<bool>"> & collector, const xp2::Type<"std::__1::function<bool (GameCore::AI::Control::Handle &)>"> & cbf, GameCore::AI::Control::Handle & args);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::CollectorOr<bool>, bool (GameCore::UnitTypes)">> {
public:
    // XP2 declaration 0x21c16a0
    // DWARF: bool Invoke(GameCore::Message::CollectorOr<bool> & collector, const std::__1::function<bool (GameCore::UnitTypes)> & cbf, GameCore::UnitTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::CollectorOr<bool>"> & collector, const xp2::Type<"std::__1::function<bool (GameCore::UnitTypes)>"> & cbf, GameCore::UnitTypes args);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void ()">> {
public:
    // XP2 declaration 0x243f570
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void ()> & cbf);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void ()>"> & cbf);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *)">> {
public:
    // XP2 declaration 0x2053290
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *)> & cbf, GameCore::AI::AiEvent args, GameCore::AI::GameModifierAnalysis * args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis *)>"> & cbf, GameCore::AI::AiEvent args, GameCore::AI::GameModifierAnalysis * args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::AI::Control::ControlPriority)">> {
public:
    // XP2 declaration 0x2027070
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::AI::Control::ControlPriority)> & cbf, GameCore::AI::Control::ControlPriority args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::AI::Control::ControlPriority)>"> & cbf, GameCore::AI::Control::ControlPriority args);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Barbarian::Instance *)">> {
public:
    // XP2 declaration 0x283e020
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Barbarian::Instance *)> & cbf, GameCore::Barbarian::Instance * args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Barbarian::Instance *)>"> & cbf, GameCore::Barbarian::Instance * args);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes)">> {
public:
    // XP2 declaration 0x263f7c0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes)> & cbf, GameCore::Barbarian::Instance * args, GameCore::PlayerTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes)>"> & cbf, GameCore::Barbarian::Instance * args, GameCore::PlayerTypes args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes)">> {
public:
    // XP2 declaration 0x26a6310
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes)> & cbf, GameCore::Barbarian::Instance * args, GameCore::PlayerTypes args, GameCore::PlayerTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes)>"> & cbf, GameCore::Barbarian::Instance * args, GameCore::PlayerTypes args2, GameCore::PlayerTypes args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes)">> {
public:
    // XP2 declaration 0x26a58d0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes)> & cbf, GameCore::Barbarian::Instance * args, GameCore::PlayerTypes args, GameCore::UnitTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Barbarian::Instance *, GameCore::PlayerTypes, GameCore::UnitTypes)>"> & cbf, GameCore::Barbarian::Instance * args, GameCore::PlayerTypes args2, GameCore::UnitTypes args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Barbarian::Instance *, GameCore::TechTypes)">> {
public:
    // XP2 declaration 0x282c210
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Barbarian::Instance *, GameCore::TechTypes)> & cbf, GameCore::Barbarian::Instance * args, GameCore::TechTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Barbarian::Instance *, GameCore::TechTypes)>"> & cbf, GameCore::Barbarian::Instance * args, GameCore::TechTypes args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes)">> {
public:
    // XP2 declaration 0x26a6b70
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes)> & cbf, GameCore::Barbarian::Instance * args, GameCore::Unit::Instance * args, GameCore::PlayerTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Barbarian::Instance *, GameCore::Unit::Instance *, GameCore::PlayerTypes)>"> & cbf, GameCore::Barbarian::Instance * args, GameCore::Unit::Instance * args2, GameCore::PlayerTypes args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Barbarian::Instance *, GameCore::UnitTypes)">> {
public:
    // XP2 declaration 0x263f2c0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes)> & cbf, GameCore::Barbarian::Instance * args, GameCore::UnitTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Barbarian::Instance *, GameCore::UnitTypes)>"> & cbf, GameCore::Barbarian::Instance * args, GameCore::UnitTypes args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Barbarian::Instance *, int)">> {
public:
    // XP2 declaration 0x282c290
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Barbarian::Instance *, int)> & cbf, GameCore::Barbarian::Instance * args, int args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Barbarian::Instance *, int)>"> & cbf, GameCore::Barbarian::Instance * args, int args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *)">> {
public:
    // XP2 declaration 0x26b3830
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *)> & cbf, GameCore::BarbarianNameTypes args, const GameCore::City::Instance * args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::BarbarianNameTypes, const GameCore::City::Instance *)>"> & cbf, GameCore::BarbarianNameTypes args, const GameCore::City::Instance * args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::BuildingTypes, unsigned int)">> {
public:
    // XP2 declaration 0x2862130
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::BuildingTypes, unsigned int)> & cbf, GameCore::BuildingTypes args, unsigned int args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::BuildingTypes, unsigned int)>"> & cbf, GameCore::BuildingTypes args, unsigned int args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *)">> {
public:
    // XP2 declaration 0x287ebe0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::City::Instance *)> & cbf, GameCore::City::Instance * args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::City::Instance *)>"> & cbf, GameCore::City::Instance * args);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes)">> {
public:
    // XP2 declaration 0x2a1ae30
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes)> & cbf, GameCore::City::Instance * args, GameCore::BeliefTypes args, GameCore::BeliefTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::City::Instance *, GameCore::BeliefTypes, GameCore::BeliefTypes)>"> & cbf, GameCore::City::Instance * args, GameCore::BeliefTypes args2, GameCore::BeliefTypes args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, GameCore::BuildingTypes)">> {
public:
    // XP2 declaration 0x2862000
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::City::Instance *, GameCore::BuildingTypes)> & cbf, GameCore::City::Instance * args, GameCore::BuildingTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::City::Instance *, GameCore::BuildingTypes)>"> & cbf, GameCore::City::Instance * args, GameCore::BuildingTypes args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool)">> {
public:
    // XP2 declaration 0x2862080
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool)> & cbf, GameCore::City::Instance * args, GameCore::BuildingTypes args, int args, bool args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::City::Instance *, GameCore::BuildingTypes, int, bool)>"> & cbf, GameCore::City::Instance * args, GameCore::BuildingTypes args2, int args3, bool args4);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, GameCore::ContinentTypes)">> {
public:
    // XP2 declaration 0x2a64bd0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::City::Instance *, GameCore::ContinentTypes)> & cbf, GameCore::City::Instance * args, GameCore::ContinentTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::City::Instance *, GameCore::ContinentTypes)>"> & cbf, GameCore::City::Instance * args, GameCore::ContinentTypes args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, GameCore::GreatWorkTypes)">> {
public:
    // XP2 declaration 0x26547a0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::City::Instance *, GameCore::GreatWorkTypes)> & cbf, GameCore::City::Instance * args, GameCore::GreatWorkTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::City::Instance *, GameCore::GreatWorkTypes)>"> & cbf, GameCore::City::Instance * args, GameCore::GreatWorkTypes args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, GameCore::Player::Instance &)">> {
public:
    // XP2 declaration 0x2c0e970
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::City::Instance *, GameCore::Player::Instance &)> & cbf, GameCore::City::Instance * args, GameCore::Player::Instance & args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::City::Instance *, GameCore::Player::Instance &)>"> & cbf, GameCore::City::Instance * args, GameCore::Player::Instance & args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, GameCore::ProjectTypes)">> {
public:
    // XP2 declaration 0x2862310
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::City::Instance *, GameCore::ProjectTypes)> & cbf, GameCore::City::Instance * args, GameCore::ProjectTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::City::Instance *, GameCore::ProjectTypes)>"> & cbf, GameCore::City::Instance * args, GameCore::ProjectTypes args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes)">> {
public:
    // XP2 declaration 0x28c6080
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes)> & cbf, GameCore::City::Instance * args, GameCore::ReligionTypes args, GameCore::ReligionTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes)>"> & cbf, GameCore::City::Instance * args, GameCore::ReligionTypes args2, GameCore::ReligionTypes args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, bool)">> {
public:
    // XP2 declaration 0x2a64a60
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::City::Instance *, bool)> & cbf, GameCore::City::Instance * args, bool args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::City::Instance *, bool)>"> & cbf, GameCore::City::Instance * args, bool args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes)">> {
public:
    // XP2 declaration 0x281fe10
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes)> & cbf, GameCore::City::Instance * args, const GameCore::Map::Plot::Instance * args, GameCore::WMDTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::City::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes)>"> & cbf, GameCore::City::Instance * args, const GameCore::Map::Plot::Instance * args2, GameCore::WMDTypes args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::CivicTypes)">> {
public:
    // XP2 declaration 0x2a9a660
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::CivicTypes)> & cbf, GameCore::CivicTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::CivicTypes)>"> & cbf, GameCore::CivicTypes args);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::CommemorationTypes, GameCore::PlayerTypes)">> {
public:
    // XP2 declaration 0x29a71f0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::CommemorationTypes, GameCore::PlayerTypes)> & cbf, GameCore::CommemorationTypes args, GameCore::PlayerTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::CommemorationTypes, GameCore::PlayerTypes)>"> & cbf, GameCore::CommemorationTypes args, GameCore::PlayerTypes args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Configuration::MapSourceTypes)">> {
public:
    // XP2 declaration 0x29ff440
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Configuration::MapSourceTypes)> & cbf, GameCore::Configuration::MapSourceTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Configuration::MapSourceTypes)>"> & cbf, GameCore::Configuration::MapSourceTypes args);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Congress::Manager &)">> {
public:
    // XP2 declaration 0x2c545a0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Congress::Manager &)> & cbf, GameCore::Congress::Manager & args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Congress::Manager &)>"> & cbf, GameCore::Congress::Manager & args);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes)">> {
public:
    // XP2 declaration 0x2c54e70
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes)> & cbf, GameCore::Congress::Manager & args, const GameCore::Congress::Resolution & args, GameCore::PlayerTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes)>"> & cbf, GameCore::Congress::Manager & args, const GameCore::Congress::Resolution & args2, GameCore::PlayerTypes args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::District::Instance *)">> {
public:
    // XP2 declaration 0x2887020
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::District::Instance *)> & cbf, GameCore::District::Instance * args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::District::Instance *)>"> & cbf, GameCore::District::Instance * args);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::District::Instance *, bool)">> {
public:
    // XP2 declaration 0x2929b50
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::District::Instance *, bool)> & cbf, GameCore::District::Instance * args, bool args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::District::Instance *, bool)>"> & cbf, GameCore::District::Instance * args, bool args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::DistrictTypes)">> {
public:
    // XP2 declaration 0x2862510
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::DistrictTypes)> & cbf, GameCore::DistrictTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::DistrictTypes)>"> & cbf, GameCore::DistrictTypes args);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::DistrictTypes, unsigned int)">> {
public:
    // XP2 declaration 0x2929ad0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::DistrictTypes, unsigned int)> & cbf, GameCore::DistrictTypes args, unsigned int args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::DistrictTypes, unsigned int)>"> & cbf, GameCore::DistrictTypes args, unsigned int args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::EraTypes, GameCore::EraTypes)">> {
public:
    // XP2 declaration 0x29a7d80
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::EraTypes, GameCore::EraTypes)> & cbf, GameCore::EraTypes args, GameCore::EraTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::EraTypes, GameCore::EraTypes)>"> & cbf, GameCore::EraTypes args, GameCore::EraTypes args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Game::Component::VisualStateSequence, bool &)">> {
public:
    // XP2 declaration 0x2696050
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Game::Component::VisualStateSequence, bool &)> & cbf, GameCore::Game::Component::VisualStateSequence args, bool & args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Game::Component::VisualStateSequence, bool &)>"> & cbf, GameCore::Game::Component::VisualStateSequence args, bool & args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *)">> {
public:
    // XP2 declaration 0x263f040
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *)> & cbf, GameCore::ImprovementTypes args, const GameCore::Unit::Instance * args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::ImprovementTypes, const GameCore::Unit::Instance *)>"> & cbf, GameCore::ImprovementTypes args, const GameCore::Unit::Instance * args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Map::Instance *)">> {
public:
    // XP2 declaration 0x2a4d1a0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Map::Instance *)> & cbf, GameCore::Map::Instance * args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Map::Instance *)>"> & cbf, GameCore::Map::Instance * args);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes)">> {
public:
    // XP2 declaration 0x2d19de0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes)> & cbf, GameCore::Map::Plot::Instance * args, GameCore::FeatureTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Map::Plot::Instance *, GameCore::FeatureTypes)>"> & cbf, GameCore::Map::Plot::Instance * args, GameCore::FeatureTypes args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes)">> {
public:
    // XP2 declaration 0x2a3e6d0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes)> & cbf, GameCore::Map::Plot::Instance * args, GameCore::ImprovementTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Map::Plot::Instance *, GameCore::ImprovementTypes)>"> & cbf, GameCore::Map::Plot::Instance * args, GameCore::ImprovementTypes args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool)">> {
public:
    // XP2 declaration 0x2a3e5a0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool)> & cbf, GameCore::Map::Plot::Instance * args, GameCore::PlayerTypes args, GameCore::ImprovementTypes args, bool args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Map::Plot::Instance *, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool)>"> & cbf, GameCore::Map::Plot::Instance * args, GameCore::PlayerTypes args2, GameCore::ImprovementTypes args3, bool args4);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes)">> {
public:
    // XP2 declaration 0x2d0cc90
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes)> & cbf, GameCore::Map::Plot::Instance * args, GameCore::ResourceTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Map::Plot::Instance *, GameCore::ResourceTypes)>"> & cbf, GameCore::Map::Plot::Instance * args, GameCore::ResourceTypes args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &)">> {
public:
    // XP2 declaration 0x2a3e650
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &)> & cbf, GameCore::Map::Plot::Instance * args, const GameCore::ImprovementInitializationParameters & args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Map::Plot::Instance *, const GameCore::ImprovementInitializationParameters &)>"> & cbf, GameCore::Map::Plot::Instance * args, const GameCore::ImprovementInitializationParameters & args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes)">> {
public:
    // XP2 declaration 0x2df36c0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes)> & cbf, GameCore::Player::CityID args, GameCore::CoastalLowlandTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes)>"> & cbf, GameCore::Player::CityID args, GameCore::CoastalLowlandTypes args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::CityID, GameCore::Player::CityID)">> {
public:
    // XP2 declaration 0x2c0e9f0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Player::CityID, GameCore::Player::CityID)> & cbf, GameCore::Player::CityID args, GameCore::Player::CityID args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Player::CityID, GameCore::Player::CityID)>"> & cbf, GameCore::Player::CityID args, GameCore::Player::CityID args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance &, GameCore::Player::Instance &, int)">> {
public:
    // XP2 declaration 0x29930f0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Player::Instance &, GameCore::Player::Instance &, int)> & cbf, GameCore::Player::Instance & args, GameCore::Player::Instance & args, int args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Player::Instance &, GameCore::Player::Instance &, int)>"> & cbf, GameCore::Player::Instance & args, GameCore::Player::Instance & args2, int args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *)">> {
public:
    // XP2 declaration 0x263f730
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Player::Instance *)> & cbf, GameCore::Player::Instance * args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Player::Instance *)>"> & cbf, GameCore::Player::Instance * args);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes)">> {
public:
    // XP2 declaration 0x2b4e270
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes)> & cbf, GameCore::Player::Instance * args, GameCore::AgendaTypes args, GameCore::DiplomaticVisibilityTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes)>"> & cbf, GameCore::Player::Instance * args, GameCore::AgendaTypes args2, GameCore::DiplomaticVisibilityTypes args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::CivicTypes)">> {
public:
    // XP2 declaration 0x2a9b330
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Player::Instance *, GameCore::CivicTypes)> & cbf, GameCore::Player::Instance * args, GameCore::CivicTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::CivicTypes)>"> & cbf, GameCore::Player::Instance * args, GameCore::CivicTypes args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::EraTypes)">> {
public:
    // XP2 declaration 0x2aefc40
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Player::Instance *, GameCore::EraTypes)> & cbf, GameCore::Player::Instance * args, GameCore::EraTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::EraTypes)>"> & cbf, GameCore::Player::Instance * args, GameCore::EraTypes args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::GovernmentTypes)">> {
public:
    // XP2 declaration 0x2a9a3a0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Player::Instance *, GameCore::GovernmentTypes)> & cbf, GameCore::Player::Instance * args, GameCore::GovernmentTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::GovernmentTypes)>"> & cbf, GameCore::Player::Instance * args, GameCore::GovernmentTypes args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>)">> {
public:
    // XP2 declaration 0x2b1bf80
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>)> & cbf, GameCore::Player::Instance * args, GameCore::GreatPersonClassTypes args, FixedPointT<8> args, FixedPointT<8> args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::GreatPersonClassTypes, FixedPointT<8>, FixedPointT<8>)>"> & cbf, GameCore::Player::Instance * args, GameCore::GreatPersonClassTypes args2, xp2::Type<"FixedPointT<8>"> args3, xp2::Type<"FixedPointT<8>"> args4);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::Player::Instance *)">> {
public:
    // XP2 declaration 0x2993170
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Player::Instance *, GameCore::Player::Instance *)> & cbf, GameCore::Player::Instance * args, GameCore::Player::Instance * args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::Player::Instance *)>"> & cbf, GameCore::Player::Instance * args, GameCore::Player::Instance * args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID)">> {
public:
    // XP2 declaration 0x2c0e8a0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID)> & cbf, GameCore::Player::Instance * args, GameCore::Player::Instance * args, GameCore::Player::CityID args, GameCore::Player::CityID args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID)>"> & cbf, GameCore::Player::Instance * args, GameCore::Player::Instance * args2, GameCore::Player::CityID args3, GameCore::Player::CityID args4);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool)">> {
public:
    // XP2 declaration 0x2c0ec00
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool)> & cbf, GameCore::Player::Instance * args, GameCore::Player::Instance * args, GameCore::Player::CityID args, GameCore::Player::CityID args, bool args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::Player::CityID, GameCore::Player::CityID, bool)>"> & cbf, GameCore::Player::Instance * args, GameCore::Player::Instance * args2, GameCore::Player::CityID args3, GameCore::Player::CityID args4, bool args5);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool)">> {
public:
    // XP2 declaration 0x2ad7860
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool)> & cbf, GameCore::Player::Instance * args, GameCore::Player::Instance * args, GameCore::WarTypes args, bool args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::Player::Instance *, GameCore::WarTypes, bool)>"> & cbf, GameCore::Player::Instance * args, GameCore::Player::Instance * args2, GameCore::WarTypes args3, bool args4);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &)">> {
public:
    // XP2 declaration 0x2ad8190
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &)> & cbf, GameCore::Player::Instance * args, GameCore::Player::Instance * args, const GameCore::City::Instance & args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::Player::Instance *, const GameCore::City::Instance &)>"> & cbf, GameCore::Player::Instance * args, GameCore::Player::Instance * args2, const GameCore::City::Instance & args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool)">> {
public:
    // XP2 declaration 0x2b2ae70
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool)> & cbf, GameCore::Player::Instance * args, GameCore::Player::Instance * args, int args, GameCore::PlayerTypes args, bool args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::Player::Instance *, int, GameCore::PlayerTypes, bool)>"> & cbf, GameCore::Player::Instance * args, GameCore::Player::Instance * args2, int args3, GameCore::PlayerTypes args4, bool args5);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::PolicyTypes)">> {
public:
    // XP2 declaration 0x2a9a140
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Player::Instance *, GameCore::PolicyTypes)> & cbf, GameCore::Player::Instance * args, GameCore::PolicyTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::PolicyTypes)>"> & cbf, GameCore::Player::Instance * args, GameCore::PolicyTypes args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::ResourceTypes)">> {
public:
    // XP2 declaration 0x2b7b2f0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Player::Instance *, GameCore::ResourceTypes)> & cbf, GameCore::Player::Instance * args, GameCore::ResourceTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::ResourceTypes)>"> & cbf, GameCore::Player::Instance * args, GameCore::ResourceTypes args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int)">> {
public:
    // XP2 declaration 0x2b7bc90
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int)> & cbf, GameCore::Player::Instance * args, GameCore::ResourceTypes args, GameCore::ResourceOwnershipTypes args, int args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int)>"> & cbf, GameCore::Player::Instance * args, GameCore::ResourceTypes args2, GameCore::ResourceOwnershipTypes args3, int args4);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *)">> {
public:
    // XP2 declaration 0x2b7bd40
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *)> & cbf, GameCore::Player::Instance * args, GameCore::ResourceTypes args, const GameCore::Map::Plot::Instance * args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::ResourceTypes, const GameCore::Map::Plot::Instance *)>"> & cbf, GameCore::Player::Instance * args, GameCore::ResourceTypes args2, const GameCore::Map::Plot::Instance * args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, GameCore::TechTypes)">> {
public:
    // XP2 declaration 0x2b927b0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Player::Instance *, GameCore::TechTypes)> & cbf, GameCore::Player::Instance * args, GameCore::TechTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, GameCore::TechTypes)>"> & cbf, GameCore::Player::Instance * args, GameCore::TechTypes args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, bool)">> {
public:
    // XP2 declaration 0x2b2adf0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Player::Instance *, bool)> & cbf, GameCore::Player::Instance * args, bool args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, bool)>"> & cbf, GameCore::Player::Instance * args, bool args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Player::Instance *, int)">> {
public:
    // XP2 declaration 0x24a4500
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Player::Instance *, int)> & cbf, GameCore::Player::Instance * args, int args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Player::Instance *, int)>"> & cbf, GameCore::Player::Instance * args, int args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes)">> {
public:
    // XP2 declaration 0x2b89f10
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlayerTypes)> & cbf, GameCore::PlayerTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes)>"> & cbf, GameCore::PlayerTypes args);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, FixedPointT<8>)">> {
public:
    // XP2 declaration 0x2b6ae40
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlayerTypes, FixedPointT<8>)> & cbf, GameCore::PlayerTypes args, FixedPointT<8> args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, FixedPointT<8>)>"> & cbf, GameCore::PlayerTypes args, xp2::Type<"FixedPointT<8>"> args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>)">> {
public:
    // XP2 declaration 0x2b6aee0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>)> & cbf, GameCore::PlayerTypes args, FixedPointT<8> args, FixedPointT<8> args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, FixedPointT<8>, FixedPointT<8>)>"> & cbf, GameCore::PlayerTypes args, xp2::Type<"FixedPointT<8>"> args2, xp2::Type<"FixedPointT<8>"> args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::BeliefTypes)">> {
public:
    // XP2 declaration 0x2a1aec0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlayerTypes, GameCore::BeliefTypes)> & cbf, GameCore::PlayerTypes args, GameCore::BeliefTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::BeliefTypes)>"> & cbf, GameCore::PlayerTypes args, GameCore::BeliefTypes args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::City::Instance *)">> {
public:
    // XP2 declaration 0x281a6b0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance *)> & cbf, GameCore::PlayerTypes args, GameCore::City::Instance * args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance *)>"> & cbf, GameCore::PlayerTypes args, GameCore::City::Instance * args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID)">> {
public:
    // XP2 declaration 0x2884810
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID)> & cbf, GameCore::PlayerTypes args, GameCore::City::Instance * args, GameCore::Map::Plot::Instance * args, GameCore::Player::CityID args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance *, GameCore::Map::Plot::Instance *, GameCore::Player::CityID)>"> & cbf, GameCore::PlayerTypes args, GameCore::City::Instance * args2, GameCore::Map::Plot::Instance * args3, GameCore::Player::CityID args4);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::City::Instance *, bool)">> {
public:
    // XP2 declaration 0x2bea520
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool)> & cbf, GameCore::PlayerTypes args, GameCore::City::Instance * args, bool args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance *, bool)>"> & cbf, GameCore::PlayerTypes args, GameCore::City::Instance * args2, bool args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::ContinentTypes)">> {
public:
    // XP2 declaration 0x2bc5cd0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlayerTypes, GameCore::ContinentTypes)> & cbf, GameCore::PlayerTypes args, GameCore::ContinentTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::ContinentTypes)>"> & cbf, GameCore::PlayerTypes args, GameCore::ContinentTypes args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::DefeatTypes)">> {
public:
    // XP2 declaration 0x2a36330
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlayerTypes, GameCore::DefeatTypes)> & cbf, GameCore::PlayerTypes args, GameCore::DefeatTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::DefeatTypes)>"> & cbf, GameCore::PlayerTypes args, GameCore::DefeatTypes args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)">> {
public:
    // XP2 declaration 0x293a9f0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)> & cbf, GameCore::PlayerTypes args, GameCore::EmergencyTypes args, int args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>"> & cbf, GameCore::PlayerTypes args, GameCore::EmergencyTypes args2, int args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes)">> {
public:
    // XP2 declaration 0x2aefd90
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes)> & cbf, GameCore::PlayerTypes args, GameCore::EraTypes args, GameCore::EraTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes)>"> & cbf, GameCore::PlayerTypes args, GameCore::EraTypes args2, GameCore::EraTypes args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord)">> {
public:
    // XP2 declaration 0x2bc5dd0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord)> & cbf, GameCore::PlayerTypes args, GameCore::FeatureTypes args, GameCore::PlotCoord args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::FeatureTypes, GameCore::PlotCoord)>"> & cbf, GameCore::PlayerTypes args, GameCore::FeatureTypes args2, GameCore::PlotCoord args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::GreatWorkTypes)">> {
public:
    // XP2 declaration 0x297f5f0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes)> & cbf, GameCore::PlayerTypes args, GameCore::GreatWorkTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::GreatWorkTypes)>"> & cbf, GameCore::PlayerTypes args, GameCore::GreatWorkTypes args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes)">> {
public:
    // XP2 declaration 0x2decea0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes)> & cbf, GameCore::PlayerTypes args, GameCore::NamedRiverTypes args, GameCore::RandomEventTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes)>"> & cbf, GameCore::PlayerTypes args, GameCore::NamedRiverTypes args2, GameCore::RandomEventTypes args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes)">> {
public:
    // XP2 declaration 0x28c6110
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes)> & cbf, GameCore::PlayerTypes args, GameCore::Player::Instance & args, GameCore::ReligionTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::Player::Instance &, GameCore::ReligionTypes)>"> & cbf, GameCore::PlayerTypes args, GameCore::Player::Instance & args2, GameCore::ReligionTypes args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::PlayerTypes)">> {
public:
    // XP2 declaration 0x2b2ad70
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes)> & cbf, GameCore::PlayerTypes args, GameCore::PlayerTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes)>"> & cbf, GameCore::PlayerTypes args, GameCore::PlayerTypes args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &)">> {
public:
    // XP2 declaration 0x2c6afa0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &)> & cbf, GameCore::PlayerTypes args, GameCore::PlayerTypes args, const GameCore::Diplomacy::Deal::Instance & args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Instance &)>"> & cbf, GameCore::PlayerTypes args, GameCore::PlayerTypes args2, const GameCore::Diplomacy::Deal::Instance & args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &)">> {
public:
    // XP2 declaration 0x2c6b020
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &)> & cbf, GameCore::PlayerTypes args, GameCore::PlayerTypes args, const GameCore::Diplomacy::Deal::Item::Instance & args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::PlayerTypes, const GameCore::Diplomacy::Deal::Item::Instance &)>"> & cbf, GameCore::PlayerTypes args, GameCore::PlayerTypes args2, const GameCore::Diplomacy::Deal::Item::Instance & args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::PlotCoord)">> {
public:
    // XP2 declaration 0x2a0ac70
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlayerTypes, GameCore::PlotCoord)> & cbf, GameCore::PlayerTypes args, GameCore::PlotCoord args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::PlotCoord)>"> & cbf, GameCore::PlayerTypes args, GameCore::PlotCoord args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::ReligionTypes)">> {
public:
    // XP2 declaration 0x2a1b230
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)> & cbf, GameCore::PlayerTypes args, GameCore::ReligionTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)>"> & cbf, GameCore::PlayerTypes args, GameCore::ReligionTypes args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)">> {
public:
    // XP2 declaration 0x2a1ada0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)> & cbf, GameCore::PlayerTypes args, GameCore::ReligionTypes args, GameCore::BeliefTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)>"> & cbf, GameCore::PlayerTypes args, GameCore::ReligionTypes args2, GameCore::BeliefTypes args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::ResourceTypes)">> {
public:
    // XP2 declaration 0x26548e0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlayerTypes, GameCore::ResourceTypes)> & cbf, GameCore::PlayerTypes args, GameCore::ResourceTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::ResourceTypes)>"> & cbf, GameCore::PlayerTypes args, GameCore::ResourceTypes args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes)">> {
public:
    // XP2 declaration 0x2dd0ac0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes)> & cbf, GameCore::PlayerTypes args, GameCore::SecretSocietyTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::SecretSocietyTypes)>"> & cbf, GameCore::PlayerTypes args, GameCore::SecretSocietyTypes args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, GameCore::UnitTypes)">> {
public:
    // XP2 declaration 0x2bf56f0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlayerTypes, GameCore::UnitTypes)> & cbf, GameCore::PlayerTypes args, GameCore::UnitTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, GameCore::UnitTypes)>"> & cbf, GameCore::PlayerTypes args, GameCore::UnitTypes args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, bool)">> {
public:
    // XP2 declaration 0x29a7e00
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlayerTypes, bool)> & cbf, GameCore::PlayerTypes args, bool args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, bool)>"> & cbf, GameCore::PlayerTypes args, bool args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, const GameCore::City::Instance *)">> {
public:
    // XP2 declaration 0x281a630
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlayerTypes, const GameCore::City::Instance *)> & cbf, GameCore::PlayerTypes args, const GameCore::City::Instance * args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, const GameCore::City::Instance *)>"> & cbf, GameCore::PlayerTypes args, const GameCore::City::Instance * args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *)">> {
public:
    // XP2 declaration 0x28e2720
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *)> & cbf, GameCore::PlayerTypes args, const GameCore::City::Instance * args, const GameCore::Unit::Instance * args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, const GameCore::City::Instance *, const GameCore::Unit::Instance *)>"> & cbf, GameCore::PlayerTypes args, const GameCore::City::Instance * args2, const GameCore::Unit::Instance * args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, const GameCore::PlotCoord &)">> {
public:
    // XP2 declaration 0x2bc5f30
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlayerTypes, const GameCore::PlotCoord &)> & cbf, GameCore::PlayerTypes args, const GameCore::PlotCoord & args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, const GameCore::PlotCoord &)>"> & cbf, GameCore::PlayerTypes args, const GameCore::PlotCoord & args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes)">> {
public:
    // XP2 declaration 0x2be5fa0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes)> & cbf, GameCore::PlayerTypes args, const GameCore::PlotCoord & args, const GameCore::PlotCoord & args, GameCore::BuildingTypes args, GameCore::ImprovementTypes args, GameCore::PlayerTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, const GameCore::PlotCoord &, const GameCore::PlotCoord &, GameCore::BuildingTypes, GameCore::ImprovementTypes, GameCore::PlayerTypes)>"> & cbf, GameCore::PlayerTypes args, const GameCore::PlotCoord & args2, const GameCore::PlotCoord & args3, GameCore::BuildingTypes args4, GameCore::ImprovementTypes args5, GameCore::PlayerTypes args6);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, int)">> {
public:
    // XP2 declaration 0x2b2af30
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlayerTypes, int)> & cbf, GameCore::PlayerTypes args, int args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, int)>"> & cbf, GameCore::PlayerTypes args, int args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, int, bool)">> {
public:
    // XP2 declaration 0x2b89e80
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlayerTypes, int, bool)> & cbf, GameCore::PlayerTypes args, int args, bool args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, int, bool)>"> & cbf, GameCore::PlayerTypes args, int args2, bool args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlayerTypes, int, int)">> {
public:
    // XP2 declaration 0x209aa60
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlayerTypes, int, int)> & cbf, GameCore::PlayerTypes args, int args, int args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlayerTypes, int, int)>"> & cbf, GameCore::PlayerTypes args, int args2, int args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID)">> {
public:
    // XP2 declaration 0x2bcaea0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID)> & cbf, GameCore::PlotCoord args, GameCore::Player::CityID args, GameCore::Player::CityID args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlotCoord, GameCore::Player::CityID, GameCore::Player::CityID)>"> & cbf, GameCore::PlotCoord args, GameCore::Player::CityID args2, GameCore::Player::CityID args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlotCoord, bool)">> {
public:
    // XP2 declaration 0x2df3760
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlotCoord, bool)> & cbf, GameCore::PlotCoord args, bool args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlotCoord, bool)>"> & cbf, GameCore::PlotCoord args, bool args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlotCoord, int, int)">> {
public:
    // XP2 declaration 0x29ad170
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlotCoord, int, int)> & cbf, GameCore::PlotCoord args, int args, int args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlotCoord, int, int)>"> & cbf, GameCore::PlotCoord args, int args2, int args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::PlotCoord, unsigned int, int)">> {
public:
    // XP2 declaration 0x2cca150
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::PlotCoord, unsigned int, int)> & cbf, GameCore::PlotCoord args, unsigned int args, int args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::PlotCoord, unsigned int, int)>"> & cbf, GameCore::PlotCoord args, unsigned int args2, int args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::ProjectTypes, unsigned int)">> {
public:
    // XP2 declaration 0x28621c0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::ProjectTypes, unsigned int)> & cbf, GameCore::ProjectTypes args, unsigned int args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::ProjectTypes, unsigned int)>"> & cbf, GameCore::ProjectTypes args, unsigned int args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::RandomEventTypes)">> {
public:
    // XP2 declaration 0x2976010
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::RandomEventTypes)> & cbf, GameCore::RandomEventTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::RandomEventTypes)>"> & cbf, GameCore::RandomEventTypes args);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int)">> {
public:
    // XP2 declaration 0x2a15480
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int)> & cbf, GameCore::RandomEventTypes args, GameCore::PlayerTypes args, unsigned int args, unsigned int args, unsigned int args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int)>"> & cbf, GameCore::RandomEventTypes args, GameCore::PlayerTypes args2, unsigned int args3, unsigned int args4, unsigned int args5);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &)">> {
public:
    // XP2 declaration 0x2a15400
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &)> & cbf, GameCore::RandomEventTypes args, const GameCore::Game::PlayerRandomDamageArray & args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::RandomEventTypes, const GameCore::Game::PlayerRandomDamageArray &)>"> & cbf, GameCore::RandomEventTypes args, const GameCore::Game::PlayerRandomDamageArray & args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID)">> {
public:
    // XP2 declaration 0x2c0e7d0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID)> & cbf, GameCore::ResourceTypes args, GameCore::Player::CityID args, GameCore::Player::CityID args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::ResourceTypes, GameCore::Player::CityID, GameCore::Player::CityID)>"> & cbf, GameCore::ResourceTypes args, GameCore::Player::CityID args2, GameCore::Player::CityID args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::TeamTypes, GameCore::VictoryTypes)">> {
public:
    // XP2 declaration 0x2a363b0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::TeamTypes, GameCore::VictoryTypes)> & cbf, GameCore::TeamTypes args, GameCore::VictoryTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::TeamTypes, GameCore::VictoryTypes)>"> & cbf, GameCore::TeamTypes args, GameCore::VictoryTypes args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::TechTypes)">> {
public:
    // XP2 declaration 0x2b92790
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::TechTypes)> & cbf, GameCore::TechTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::TechTypes)>"> & cbf, GameCore::TechTypes args);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *)">> {
public:
    // XP2 declaration 0x263efb0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Unit::Instance *)> & cbf, GameCore::Unit::Instance * args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *)>"> & cbf, GameCore::Unit::Instance * args);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes)">> {
public:
    // XP2 declaration 0x2b09160
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes)> & cbf, GameCore::Unit::Instance * args, GameCore::GoodyHutTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *, GameCore::GoodyHutTypes)>"> & cbf, GameCore::Unit::Instance * args, GameCore::GoodyHutTypes args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes)">> {
public:
    // XP2 declaration 0x2d7d210
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes)> & cbf, GameCore::Unit::Instance * args, GameCore::GreatPersonIndividualTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes)>"> & cbf, GameCore::Unit::Instance * args, GameCore::GreatPersonIndividualTypes args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)">> {
public:
    // XP2 declaration 0x29d9810
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)> & cbf, GameCore::Unit::Instance * args, GameCore::GreatPersonIndividualTypes args, GameCore::YieldTypes args, int args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)>"> & cbf, GameCore::Unit::Instance * args, GameCore::GreatPersonIndividualTypes args2, GameCore::YieldTypes args3, int args4);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, GameCore::HeroClassTypes)">> {
public:
    // XP2 declaration 0x2660360
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes)> & cbf, GameCore::Unit::Instance * args, GameCore::HeroClassTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes)>"> & cbf, GameCore::Unit::Instance * args, GameCore::HeroClassTypes args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes)">> {
public:
    // XP2 declaration 0x2d9dd60
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes)> & cbf, GameCore::Unit::Instance * args, GameCore::Map::Plot::Instance * args, GameCore::GreatWorkTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes)>"> & cbf, GameCore::Unit::Instance * args, GameCore::Map::Plot::Instance * args2, GameCore::GreatWorkTypes args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes)">> {
public:
    // XP2 declaration 0x2c40ed0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes)> & cbf, GameCore::Unit::Instance * args, GameCore::UnitAbilityTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *, GameCore::UnitAbilityTypes)>"> & cbf, GameCore::Unit::Instance * args, GameCore::UnitAbilityTypes args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes)">> {
public:
    // XP2 declaration 0x2c193b0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes)> & cbf, GameCore::Unit::Instance * args, GameCore::UnitPromotionTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *, GameCore::UnitPromotionTypes)>"> & cbf, GameCore::Unit::Instance * args, GameCore::UnitPromotionTypes args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, const GameCore::City::Instance *)">> {
public:
    // XP2 declaration 0x24e7b80
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Unit::Instance *, const GameCore::City::Instance *)> & cbf, GameCore::Unit::Instance * args, const GameCore::City::Instance * args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *, const GameCore::City::Instance *)>"> & cbf, GameCore::Unit::Instance * args, const GameCore::City::Instance * args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &)">> {
public:
    // XP2 declaration 0x2d99ff0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &)> & cbf, GameCore::Unit::Instance * args, const GameCore::Map::Plot::Instance * args, GameCore::Player::Instance & args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::Player::Instance &)>"> & cbf, GameCore::Unit::Instance * args, const GameCore::Map::Plot::Instance * args2, GameCore::Player::Instance & args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes)">> {
public:
    // XP2 declaration 0x2db9fb0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes)> & cbf, GameCore::Unit::Instance * args, const GameCore::Map::Plot::Instance * args, GameCore::WMDTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::WMDTypes)>"> & cbf, GameCore::Unit::Instance * args, const GameCore::Map::Plot::Instance * args2, GameCore::WMDTypes args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, const GameCore::PlotCoord &)">> {
public:
    // XP2 declaration 0x2d7e640
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &)> & cbf, GameCore::Unit::Instance * args, const GameCore::PlotCoord & args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &)>"> & cbf, GameCore::Unit::Instance * args, const GameCore::PlotCoord & args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &)">> {
public:
    // XP2 declaration 0x2625260
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &)> & cbf, GameCore::Unit::Instance * args, const GameCore::PlotCoord & args, const GameCore::PlotCoord & args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &)>"> & cbf, GameCore::Unit::Instance * args, const GameCore::PlotCoord & args2, const GameCore::PlotCoord & args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes)">> {
public:
    // XP2 declaration 0x2dca9e0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes)> & cbf, GameCore::Unit::Instance * args, const GameCore::PlotCoord & args, int args, GameCore::RockBandResultTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes)>"> & cbf, GameCore::Unit::Instance * args, const GameCore::PlotCoord & args2, int args3, GameCore::RockBandResultTypes args4);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, int)">> {
public:
    // XP2 declaration 0x2bf2030
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Unit::Instance *, int)> & cbf, GameCore::Unit::Instance * args, int args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *, int)>"> & cbf, GameCore::Unit::Instance * args, int args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (GameCore::Unit::Instance *, unsigned int)">> {
public:
    // XP2 declaration 0x26a46a0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (GameCore::Unit::Instance *, unsigned int)> & cbf, GameCore::Unit::Instance * args, unsigned int args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (GameCore::Unit::Instance *, unsigned int)>"> & cbf, GameCore::Unit::Instance * args, unsigned int args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (bool)">> {
public:
    // XP2 declaration 0x2696120
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (bool)> & cbf, bool args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (bool)>"> & cbf, bool args);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance &)">> {
public:
    // XP2 declaration 0x28b7ec0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::City::Instance &)> & cbf, const GameCore::City::Instance & args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::City::Instance &)>"> & cbf, const GameCore::City::Instance & args);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool)">> {
public:
    // XP2 declaration 0x28c8e90
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool)> & cbf, const GameCore::City::Instance & args, GameCore::PlayerTypes args, bool args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool)>"> & cbf, const GameCore::City::Instance & args, GameCore::PlayerTypes args2, bool args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance *)">> {
public:
    // XP2 declaration 0x28b8010
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::City::Instance *)> & cbf, const GameCore::City::Instance * args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::City::Instance *)>"> & cbf, const GameCore::City::Instance * args);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool)">> {
public:
    // XP2 declaration 0x286c2a0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool)> & cbf, const GameCore::City::Instance * args, GameCore::BuildingTypes args, bool args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::City::Instance *, GameCore::BuildingTypes, bool)>"> & cbf, const GameCore::City::Instance * args, GameCore::BuildingTypes args2, bool args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes)">> {
public:
    // XP2 declaration 0x28bd0f0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes)> & cbf, const GameCore::City::Instance * args, GameCore::PlayerTypes args, GameCore::CityTransferTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes)>"> & cbf, const GameCore::City::Instance * args, GameCore::PlayerTypes args2, GameCore::CityTransferTypes args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance *, GameCore::ProjectTypes)">> {
public:
    // XP2 declaration 0x2861b80
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::City::Instance *, GameCore::ProjectTypes)> & cbf, const GameCore::City::Instance * args, GameCore::ProjectTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::City::Instance *, GameCore::ProjectTypes)>"> & cbf, const GameCore::City::Instance * args, GameCore::ProjectTypes args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance *, GameCore::ResourceTypes)">> {
public:
    // XP2 declaration 0x28c2120
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::City::Instance *, GameCore::ResourceTypes)> & cbf, const GameCore::City::Instance * args, GameCore::ResourceTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::City::Instance *, GameCore::ResourceTypes)>"> & cbf, const GameCore::City::Instance * args, GameCore::ResourceTypes args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance *, bool)">> {
public:
    // XP2 declaration 0x28c2560
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::City::Instance *, bool)> & cbf, const GameCore::City::Instance * args, bool args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::City::Instance *, bool)>"> & cbf, const GameCore::City::Instance * args, bool args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance *, int)">> {
public:
    // XP2 declaration 0x28b7f90
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::City::Instance *, int)> & cbf, const GameCore::City::Instance * args, int args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::City::Instance *, int)>"> & cbf, const GameCore::City::Instance * args, int args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::City::Instance *, unsigned int, int)">> {
public:
    // XP2 declaration 0x2477370
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::City::Instance *, unsigned int, int)> & cbf, const GameCore::City::Instance * args, unsigned int args, int args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::City::Instance *, unsigned int, int)>"> & cbf, const GameCore::City::Instance * args, unsigned int args2, int args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Combat::Results &)">> {
public:
    // XP2 declaration 0x28e1a10
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Combat::Results &)> & cbf, const GameCore::Combat::Results & args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Combat::Results &)>"> & cbf, const GameCore::Combat::Results & args);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Governor::Instance *)">> {
public:
    // XP2 declaration 0x2b10990
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Governor::Instance *)> & cbf, const GameCore::Governor::Instance * args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Governor::Instance *)>"> & cbf, const GameCore::Governor::Instance * args);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes)">> {
public:
    // XP2 declaration 0x2b10a10
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes)> & cbf, const GameCore::Governor::Instance * args, GameCore::GovernorPromotionTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes)>"> & cbf, const GameCore::Governor::Instance * args, GameCore::GovernorPromotionTypes args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Governor::Instance *, const GameCore::City::Instance *)">> {
public:
    // XP2 declaration 0x2a38f60
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *)> & cbf, const GameCore::Governor::Instance * args, const GameCore::City::Instance * args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Governor::Instance *, const GameCore::City::Instance *)>"> & cbf, const GameCore::Governor::Instance * args, const GameCore::City::Instance * args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes)">> {
public:
    // XP2 declaration 0x2b091e0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes)> & cbf, const GameCore::Map::Plot::Instance * args, GameCore::GoodyHutTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Map::Plot::Instance *, GameCore::GoodyHutTypes)>"> & cbf, const GameCore::Map::Plot::Instance * args, GameCore::GoodyHutTypes args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Map::Plot::Instance *, int)">> {
public:
    // XP2 declaration 0x2bd3e40
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Map::Plot::Instance *, int)> & cbf, const GameCore::Map::Plot::Instance * args, int args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Map::Plot::Instance *, int)>"> & cbf, const GameCore::Map::Plot::Instance * args, int args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *)">> {
public:
    // XP2 declaration 0x281dcc0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *)> & cbf, const GameCore::Player::Instance & args, GameCore::City::Instance * args, GameCore::Map::Plot::Instance * args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Player::Instance &, GameCore::City::Instance *, GameCore::Map::Plot::Instance *)>"> & cbf, const GameCore::Player::Instance & args, GameCore::City::Instance * args2, GameCore::Map::Plot::Instance * args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance &, GameCore::PlayerTypes)">> {
public:
    // XP2 declaration 0x2159a80
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Player::Instance &, GameCore::PlayerTypes)> & cbf, const GameCore::Player::Instance & args, GameCore::PlayerTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Player::Instance &, GameCore::PlayerTypes)>"> & cbf, const GameCore::Player::Instance & args, GameCore::PlayerTypes args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *)">> {
public:
    // XP2 declaration 0x26ddcc0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *)> & cbf, const GameCore::Player::Instance & args, GameCore::PlayerTypes args, const char * args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Player::Instance &, GameCore::PlayerTypes, const char *)>"> & cbf, const GameCore::Player::Instance & args, GameCore::PlayerTypes args2, const char * args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int)">> {
public:
    // XP2 declaration 0x2b7b370
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int)> & cbf, const GameCore::Player::Instance & args, GameCore::ResourceTypes args, int args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Player::Instance &, GameCore::ResourceTypes, int)>"> & cbf, const GameCore::Player::Instance & args, GameCore::ResourceTypes args2, int args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance &, int, bool)">> {
public:
    // XP2 declaration 0x21de790
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Player::Instance &, int, bool)> & cbf, const GameCore::Player::Instance & args, int args, bool args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Player::Instance &, int, bool)>"> & cbf, const GameCore::Player::Instance & args, int args2, bool args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *)">> {
public:
    // XP2 declaration 0x2b4df40
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Player::Instance *)> & cbf, const GameCore::Player::Instance * args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Player::Instance *)>"> & cbf, const GameCore::Player::Instance * args);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int)">> {
public:
    // XP2 declaration 0x2a9a420
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int)> & cbf, const GameCore::Player::Instance * args, GameCore::GovernmentTypes args, GameCore::GovernmentTypes args, int args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Player::Instance *, GameCore::GovernmentTypes, GameCore::GovernmentTypes, int)>"> & cbf, const GameCore::Player::Instance * args, GameCore::GovernmentTypes args2, GameCore::GovernmentTypes args3, int args4);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, GameCore::HeroClassTypes)">> {
public:
    // XP2 declaration 0x26a3e10
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Player::Instance *, GameCore::HeroClassTypes)> & cbf, const GameCore::Player::Instance * args, GameCore::HeroClassTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Player::Instance *, GameCore::HeroClassTypes)>"> & cbf, const GameCore::Player::Instance * args, GameCore::HeroClassTypes args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes)">> {
public:
    // XP2 declaration 0x2bf20b0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes)> & cbf, const GameCore::Player::Instance * args, GameCore::PlayerIntroductionTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Player::Instance *, GameCore::PlayerIntroductionTypes)>"> & cbf, const GameCore::Player::Instance * args, GameCore::PlayerIntroductionTypes args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, const GameCore::Player::Instance *)">> {
public:
    // XP2 declaration 0x29931f0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *)> & cbf, const GameCore::Player::Instance * args, const GameCore::Player::Instance * args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *)>"> & cbf, const GameCore::Player::Instance * args, const GameCore::Player::Instance * args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes)">> {
public:
    // XP2 declaration 0x2993220
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes)> & cbf, const GameCore::Player::Instance * args, const GameCore::Player::Instance * args, GameCore::AllianceTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::AllianceTypes)>"> & cbf, const GameCore::Player::Instance * args, const GameCore::Player::Instance * args2, GameCore::AllianceTypes args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &)">> {
public:
    // XP2 declaration 0x2083c10
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &)> & cbf, const GameCore::Player::Instance * args, const GameCore::Player::Instance * args, GameCore::Diplomacy::Deal::ProposalAction args, const GameCore::Diplomacy::Deal::Instance & args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Diplomacy::Deal::ProposalAction, const GameCore::Diplomacy::Deal::Instance &)>"> & cbf, const GameCore::Player::Instance * args, const GameCore::Player::Instance * args2, GameCore::Diplomacy::Deal::ProposalAction args3, const GameCore::Diplomacy::Deal::Instance & args4);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes)">> {
public:
    // XP2 declaration 0x2ada300
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes)> & cbf, const GameCore::Player::Instance * args, const GameCore::Player::Instance * args, GameCore::PromiseTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::PromiseTypes)>"> & cbf, const GameCore::Player::Instance * args, const GameCore::Player::Instance * args2, GameCore::PromiseTypes args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int)">> {
public:
    // XP2 declaration 0x2ad85f0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int)> & cbf, const GameCore::Player::Instance * args, const GameCore::Player::Instance * args, unsigned int args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Player::Instance *, const GameCore::Player::Instance *, unsigned int)>"> & cbf, const GameCore::Player::Instance * args, const GameCore::Player::Instance * args2, unsigned int args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes)">> {
public:
    // XP2 declaration 0x28e26a0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes)> & cbf, const GameCore::Player::Instance * args, const GameCore::PlotCoord & args, GameCore::WMDTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Player::Instance *, const GameCore::PlotCoord &, GameCore::WMDTypes)>"> & cbf, const GameCore::Player::Instance * args, const GameCore::PlotCoord & args2, GameCore::WMDTypes args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, int)">> {
public:
    // XP2 declaration 0x2b89d10
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Player::Instance *, int)> & cbf, const GameCore::Player::Instance * args, int args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Player::Instance *, int)>"> & cbf, const GameCore::Player::Instance * args, int args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, int, int)">> {
public:
    // XP2 declaration 0x2bc7fa0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Player::Instance *, int, int)> & cbf, const GameCore::Player::Instance * args, int args, int args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Player::Instance *, int, int)>"> & cbf, const GameCore::Player::Instance * args, int args2, int args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Player::Instance *, unsigned int, int)">> {
public:
    // XP2 declaration 0x249ae50
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Player::Instance *, unsigned int, int)> & cbf, const GameCore::Player::Instance * args, unsigned int args, int args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Player::Instance *, unsigned int, int)>"> & cbf, const GameCore::Player::Instance * args, unsigned int args2, int args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes)">> {
public:
    // XP2 declaration 0x2bcecc0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes)> & cbf, const GameCore::PlotCoord & args, GameCore::RouteTypes args, GameCore::PlayerTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::PlotCoord &, GameCore::RouteTypes, GameCore::PlayerTypes)>"> & cbf, const GameCore::PlotCoord & args, GameCore::RouteTypes args2, GameCore::PlayerTypes args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *)">> {
public:
    // XP2 declaration 0x28e1a80
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Unit::Instance *)> & cbf, const GameCore::Unit::Instance * args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Unit::Instance *)>"> & cbf, const GameCore::Unit::Instance * args);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *, GameCore::ContinentTypes)">> {
public:
    // XP2 declaration 0x2bc5d50
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Unit::Instance *, GameCore::ContinentTypes)> & cbf, const GameCore::Unit::Instance * args, GameCore::ContinentTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Unit::Instance *, GameCore::ContinentTypes)>"> & cbf, const GameCore::Unit::Instance * args, GameCore::ContinentTypes args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord)">> {
public:
    // XP2 declaration 0x2bc5e80
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord)> & cbf, const GameCore::Unit::Instance * args, GameCore::FeatureTypes args, GameCore::PlotCoord args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Unit::Instance *, GameCore::FeatureTypes, GameCore::PlotCoord)>"> & cbf, const GameCore::Unit::Instance * args, GameCore::FeatureTypes args2, GameCore::PlotCoord args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int)">> {
public:
    // XP2 declaration 0x28e1b00
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int)> & cbf, const GameCore::Unit::Instance * args, GameCore::ImprovementTypes args, GameCore::BuildingTypes args, GameCore::DistrictTypes args, int args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Unit::Instance *, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int)>"> & cbf, const GameCore::Unit::Instance * args, GameCore::ImprovementTypes args2, GameCore::BuildingTypes args3, GameCore::DistrictTypes args4, int args5);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int)">> {
public:
    // XP2 declaration 0x2bec1c0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int)> & cbf, const GameCore::Unit::Instance * args, GameCore::PlayerTypes args, int args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Unit::Instance *, GameCore::PlayerTypes, int)>"> & cbf, const GameCore::Unit::Instance * args, GameCore::PlayerTypes args2, int args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *)">> {
public:
    // XP2 declaration 0x2c48480
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *)> & cbf, const GameCore::Unit::Instance * args, const GameCore::Map::Plot::Instance * args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *)>"> & cbf, const GameCore::Unit::Instance * args, const GameCore::Map::Plot::Instance * args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *)">> {
public:
    // XP2 declaration 0x28e1990
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *)> & cbf, const GameCore::Unit::Instance * args, const GameCore::Unit::Instance * args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *)>"> & cbf, const GameCore::Unit::Instance * args, const GameCore::Unit::Instance * args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord)">> {
public:
    // XP2 declaration 0x2c0eaa0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord)> & cbf, const GameCore::Unit::Instance * args, const GameCore::Unit::Instance * args, GameCore::PlotCoord args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::Unit::Instance *, GameCore::PlotCoord)>"> & cbf, const GameCore::Unit::Instance * args, const GameCore::Unit::Instance * args2, GameCore::PlotCoord args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *, int)">> {
public:
    // XP2 declaration 0x2c19430
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Unit::Instance *, int)> & cbf, const GameCore::Unit::Instance * args, int args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Unit::Instance *, int)>"> & cbf, const GameCore::Unit::Instance * args, int args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameCore::Unit::Instance *, int, int)">> {
public:
    // XP2 declaration 0x28e1bc0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameCore::Unit::Instance *, int, int)> & cbf, const GameCore::Unit::Instance * args, int args, int args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameCore::Unit::Instance *, int, int)>"> & cbf, const GameCore::Unit::Instance * args, int args2, int args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState)">> {
public:
    // XP2 declaration 0x2455570
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState)> & cbf, const GameEffects::IRequirement * args, GameEffects::RequirementState args, GameEffects::RequirementState args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameEffects::IRequirement *, GameEffects::RequirementState, GameEffects::RequirementState)>"> & cbf, const GameEffects::IRequirement * args, GameEffects::RequirementState args2, GameEffects::RequirementState args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState)">> {
public:
    // XP2 declaration 0x244cc80
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState)> & cbf, const GameEffects::IRequirementSet * args, GameEffects::RequirementState args, GameEffects::RequirementState args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const GameEffects::IRequirementSet *, GameEffects::RequirementState, GameEffects::RequirementState)>"> & cbf, const GameEffects::IRequirementSet * args, GameEffects::RequirementState args2, GameEffects::RequirementState args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (const std::__1::shared_ptr<GameEffects::IModifierObject> &)">> {
public:
    // XP2 declaration 0x25ded90
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (const std::__1::shared_ptr<GameEffects::IModifierObject> &)> & cbf, const std::__1::shared_ptr<GameEffects::IModifierObject> & args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (const std::__1::shared_ptr<GameEffects::IModifierObject> &)>"> & cbf, const xp2::Type<"std::__1::shared_ptr<GameEffects::IModifierObject>"> & args);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (int, GameCore::MomentTypes, GameCore::PlayerTypes)">> {
public:
    // XP2 declaration 0x29ddfb0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (int, GameCore::MomentTypes, GameCore::PlayerTypes)> & cbf, int args, GameCore::MomentTypes args, GameCore::PlayerTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (int, GameCore::MomentTypes, GameCore::PlayerTypes)>"> & cbf, int args, GameCore::MomentTypes args2, GameCore::PlayerTypes args3);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes)">> {
public:
    // XP2 declaration 0x29a7270
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes)> & cbf, int args, GameCore::MomentTypes args, GameCore::PlayerTypes args, GameCore::PlayerTypes args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes)>"> & cbf, int args, GameCore::MomentTypes args2, GameCore::PlayerTypes args3, GameCore::PlayerTypes args4);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (std::__1::shared_ptr<GameEffects::IModifierObject> &)">> {
public:
    // XP2 declaration 0x2443150
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (std::__1::shared_ptr<GameEffects::IModifierObject> &)> & cbf, std::__1::shared_ptr<GameEffects::IModifierObject> & args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (std::__1::shared_ptr<GameEffects::IModifierObject> &)>"> & cbf, xp2::Type<"std::__1::shared_ptr<GameEffects::IModifierObject>"> & args);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool)">> {
public:
    // XP2 declaration 0x243f4f0
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool)> & cbf, std::__1::shared_ptr<GameEffects::IModifierObject> & args, bool args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (std::__1::shared_ptr<GameEffects::IModifierObject> &, bool)>"> & cbf, xp2::Type<"std::__1::shared_ptr<GameEffects::IModifierObject>"> & args, bool args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (unsigned int)">> {
public:
    // XP2 declaration 0x2a0d980
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (unsigned int)> & cbf, unsigned int args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (unsigned int)>"> & cbf, unsigned int args);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (unsigned int, int)">> {
public:
    // XP2 declaration 0x26b3670
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (unsigned int, int)> & cbf, unsigned int args, int args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (unsigned int, int)>"> & cbf, unsigned int args, int args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>, void (unsigned int, unsigned int)">> {
public:
    // XP2 declaration 0x2a0da00
    // DWARF: bool Invoke(GameCore::Message::SignalBase::CollectorDefault<void> & collector, const std::__1::function<void (unsigned int, unsigned int)> & cbf, unsigned int args, unsigned int args);
    bool Invoke(xp2::Type<"GameCore::Message::SignalBase::CollectorDefault<void>"> & collector, const xp2::Type<"std::__1::function<void (unsigned int, unsigned int)>"> & cbf, unsigned int args, unsigned int args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord>, GameCore::PlotCoord (GameCore::PlayerTypes, int)">> {
public:
    // XP2 declaration 0x21a6df0
    // DWARF: bool Invoke(GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord> & collector, const std::__1::function<GameCore::PlotCoord (GameCore::PlayerTypes, int)> & cbf, GameCore::PlayerTypes args, int args);
    bool Invoke(xp2::Type<"GameCore::Player::Signals::CollectorFirstValid<GameCore::PlotCoord>"> & collector, const xp2::Type<"std::__1::function<GameCore::PlotCoord (GameCore::PlayerTypes, int)>"> & cbf, GameCore::PlayerTypes args, int args2);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Player::Signals::CollectorOne, GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)">> {
public:
    // XP2 declaration 0x2026fa0
    // DWARF: bool Invoke(GameCore::Player::Signals::CollectorOne & collector, const std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)> & cbf, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> args);
    bool Invoke(xp2::Type<"GameCore::Player::Signals::CollectorOne"> & collector, const xp2::Type<"std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>"> & cbf, xp2::Type<"std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>"> args);
};

template<> class CollectorInvocation<xp2::Type<"GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > >, Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int)">> {
public:
    // XP2 declaration 0x20273d0
    // DWARF: bool Invoke(GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > > & collector, const std::__1::function<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int)> & cbf, GameCore::AI::Control::ControlPriority args, int args, bool args, unsigned int args);
    bool Invoke(xp2::Type<"GameCore::Player::Signals::CollectorVector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > >"> & collector, const xp2::Type<"std::__1::function<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > (GameCore::AI::Control::ControlPriority, int, bool, unsigned int)>"> & cbf, GameCore::AI::Control::ControlPriority args, int args2, bool args3, unsigned int args4);
};

} // namespace xp2::GameCore::Message::SignalBase
