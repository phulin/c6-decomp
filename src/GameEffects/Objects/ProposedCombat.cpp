#include "GameEffects/Logging/Functions.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameEffects/Objects/ProposedCombat.hpp"
#include <sstream>
#include "FixedPointT.hpp"
#include "GameCore/City/Combat.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Combat/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Random.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IModifierObjectInterface.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "RecycledIDContainer.hpp"
#include "au/GameEffects/Objects/ProposedCombat.cpp.h"

// Linux XP2 RVA 0x23ef760
bool GameEffects::Objects::ProposedCombat::IsFixedLocation() const {
    return true;
}

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23ef160
ProposedCombat::ProposedCombat(const GameEffects::ProposedCombat& proposedCombat)
    : m_ProposedCombat(proposedCombat) {}

// Linux XP2 RVA 0x23ef200
// Linux XP2 RVA 0x23ef250
ProposedCombat::~ProposedCombat() = default;

// Linux XP2 RVA 0x23ef290
std::string ProposedCombat::GetTypeName() const {
    return "LOC_MODIFIER_OBJECT_PROPOSED_COMBAT";
}

// Linux XP2 RVA 0x23ef2d0
std::string ProposedCombat::GetName() const {
    return "ProposedCombat";
}

// Linux XP2 RVA 0x23ef680
GameCore::Game::Instance * ProposedCombat::EditGame() { return GameCore::Context::Globals::EditGame(); }

// Linux XP2 RVA 0x23ef6a0
const GameCore::Game::Instance * ProposedCombat::GetGame() const { return GameCore::Context::Globals::GetGame(); }

// Linux XP2 RVA 0x23ef6c0
const GameEffects::PlotReference ProposedCombat::GetPlot() const {
    return const_cast<GameCore::Map::Plot::Instance*>(m_ProposedCombat.Plot);
}

// Linux XP2 RVA 0x23ef6e0
const GameEffects::PlotIndex ProposedCombat::GetPlotIndex() const {
    const auto plot = ProposedCombat::GetPlot();
    return plot ? plot->GetIndex() : -1;
}

// Linux XP2 RVA 0x23ef710
const GameCore::PlotCoord ProposedCombat::GetPlotLocation() const {
    const auto plot = ProposedCombat::GetPlot();
    return plot ? plot->GetLocation() : GameCore::PlotCoord();
}

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x23ef630
bool GameEffects::Objects::ProposedCombat::IsTemporary() const { return true; }

// Linux XP2 RVA 0x23ef640
GameEffects::ProposedCombat * GameEffects::Objects::ProposedCombat::EditCombat() { return &m_ProposedCombat; }

// Linux XP2 RVA 0x23ef660
const GameEffects::ProposedCombat * GameEffects::Objects::ProposedCombat::GetCombat() const { return &m_ProposedCombat; }

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23ef270
GameEffects::ModifierObjectTypeId ProposedCombat::GetTypeId() const {
    return {0x3ff64179, 0x56c6, 0x4894, {0x8a, 0x19, 0x8d, 0x81, 0x93, 0x04, 0x30, 0x96}};
}

// Linux XP2 RVA 0x23ef310
IModifierObjectInterface* ProposedCombat::QueryInterface(const ModifierObjectTypeId& type, bool report) {
    if (type == IProposedCombatInterface::GetInterfaceTypeId())
        return static_cast<IProposedCombatInterface*>(this);
    if (type == IPlotInterface::GetInterfaceTypeId())
        return static_cast<IPlotInterface*>(this);
    if (type == IGameInterface::GetInterfaceTypeId())
        return static_cast<IGameInterface*>(this);
    if (report) Logging::ObjectDoesNotSupportInterface(ProposedCombat::ToString(), type);
    return nullptr;
}

// Linux XP2 RVA 0x23ef400
std::string ProposedCombat::ToString() const {
    std::stringstream text;
    text << "ProposedCombat";
    return text.str();
}

// Linux XP2 RVA 0x23ef540
bool ProposedCombat::operator<(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == ProposedCombat::GetTypeId()))
        return rhs.GetTypeId() < ProposedCombat::GetTypeId();
    return ModifierObject::GetInstanceId() < static_cast<const ProposedCombat&>(rhs).ModifierObject::GetInstanceId();
}

// Linux XP2 RVA 0x23ef5d0
bool ProposedCombat::operator==(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == ProposedCombat::GetTypeId()))
        return false;
    return ModifierObject::GetInstanceId() == static_cast<const ProposedCombat&>(rhs).ModifierObject::GetInstanceId();
}

} // namespace GameEffects::Objects
