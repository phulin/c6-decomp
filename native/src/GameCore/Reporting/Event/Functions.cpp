#include "GameCore/Reporting/Event/Functions.hpp"
#include "Data/TypedVariantMap.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantVectorMap.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Reporting/Event/Type.hpp"
#include "GameCore/Reporting/Value.hpp"
#include "Localization/String.hpp"

namespace GameCore::Reporting::Event {

static bool ms_bEnabled = true;

// Linux XP2 RVA 0x2d49170
bool Enable(bool state) {
    return std::exchange(ms_bEnabled, state);
}

// Linux XP2 RVA 0x2d49180
bool IsEnabled() {
    return ms_bEnabled;
}

// Linux XP2 RVA 0x2d49190
bool IsSuspended() {
    return Context::Globals::IsUnserializing();
}

// Linux XP2 RVA 0x2d491a0
void AddID(const Player::ComponentID& id, ParameterMap& parameters) {
    if (id.GetType() == Player::ComponentID::UNIT)
        parameters.SetVariant(0xf0548bb7, id, ::Data::VariantValueType(0x400), 0x1000000);
    else if (id.GetType() == Player::ComponentID::CITY)
        parameters.SetVariant(0x23739f42, id, ::Data::VariantValueType(0x400), 0x1000000);
    else if (id.GetType() == Player::ComponentID::DISTRICT)
        parameters.SetVariant(0xf343dc5a, id, ::Data::VariantValueType(0x400), 0x1000000);
    else if (id.GetType() == Player::ComponentID::PLAYER_NOTIFICATION)
        parameters.SetVariant(0xeab69e5a, id, ::Data::VariantValueType(0x400), 0x1000000);
    else if (id.GetType() == Player::ComponentID::FORMATION)
        parameters.SetVariant(0xb4f9542d, id, ::Data::VariantValueType(0x400), 0x1000000);
}

// Linux XP2 RVA 0x2d49230
void AddIDs(const Player::ComponentID& first, const Player::ComponentID& second, ParameterMap& parameters) {
    using ID = Player::ComponentID;
    const auto type = ::Data::VariantValueType(0x400);
    uint unit = 0xf0548bb7;
    uint city = 0x23739f42;
    uint district = 0xf343dc5a;
    if (first.GetType() == ID::UNIT) {
        parameters.SetVariant(unit, first, type, 0x1000000);
        unit = 0x8753bb21;
    } else if (first.GetType() == ID::CITY) {
        parameters.SetVariant(city, first, type, 0x1000000);
        city = 0x5474afd4;
    } else if (first.GetType() == ID::DISTRICT) {
        parameters.SetVariant(district, first, type, 0x1000000);
        district = 0x8444eccc;
    } else if (first.GetType() == ID::PLAYER_NOTIFICATION) {
        parameters.SetVariant(0xeab69e5a, first, type, 0x1000000);
    } else if (first.GetType() == ID::IMPROVEMENT) {
        parameters.SetVariant(0x064207e2, first, type, 0x1000000);
    }
    if (second.GetType() == ID::UNIT) parameters.SetVariant(unit, second, type, 0x1000000);
    else if (second.GetType() == ID::CITY) parameters.SetVariant(city, second, type, 0x1000000);
    else if (second.GetType() == ID::DISTRICT) parameters.SetVariant(district, second, type, 0x1000000);
}

// Linux XP2 RVA 0x2d493f0
void AddLocation(const PlotCoord& location, uint key, ParameterMap& parameters) {
    parameters.SetVariant(key, location, ::Data::VariantValueType(0), 0x1000000);
}

// Linux XP2 RVA 0x2d49410
void AddLocation(const PlotCoord& location, ParameterMap& parameters) {
    parameters.SetVariant(0x8c468e3c, location, ::Data::VariantValueType(0), 0x1000000);
}

} // namespace GameCore::Reporting::Event
