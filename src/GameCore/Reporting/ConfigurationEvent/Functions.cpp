#include "GameCore/Reporting/ConfigurationEvent/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Interfaces/Functions.hpp"
#include "Data/TypedVariant.hpp"

#include <utility>

namespace GameCore::Reporting::ConfigurationEvent {

static bool ms_bEnabled = true;

// Linux XP2 RVA 0x2d48f70
bool Enable(bool enabled) { return std::exchange(ms_bEnabled, enabled); }

// Linux XP2 RVA 0x2d48f80
bool IsEnabled() { return ms_bEnabled; }

// Linux XP2 RVA 0x2d48f90
bool IsSuspended() { return false; }

static int send(Type type, Data::TypedVariantMap& root, const PlayerTypes* player) {
    if (!IsEnabled()) return -1;
    Data::TypedVariantVectorMap parameters;
    parameters.SetVariant(0xa1e5a149, type.m_hSubType);
    if (player) parameters.SetVariant(0xf06a2af2, int(*player));
    auto* engine = Context::Globals::GetEngineUtility();
    return engine ? engine->SendConfigurationEvent(type.m_hType, parameters, &root) : -1;
}

// Linux XP2 RVA 0x2d49030
int Send(Type type, Data::TypedVariantMap& root) {
    return send(type, root, nullptr);
}

// Linux XP2 RVA 0x2d490c0
int Send(Type type, PlayerTypes player, Data::TypedVariantMap& root) {
    return send(type, root, &player);
}

} // namespace GameCore::Reporting::ConfigurationEvent
