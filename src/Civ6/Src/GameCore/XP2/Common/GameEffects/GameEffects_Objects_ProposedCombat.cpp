#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Logging.h"

#include "CivTech/Libs/Types/Types_GUID.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_ProposedCombat.h"

#include <sstream>

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"

#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_RangeAttack.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Shared/Random.h"

#include "Civ6/Src/GameCore/Core/Common/Rules_Manager.h"

#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_BaseHandler.h"

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23ef160
ProposedCombat::ProposedCombat(const GameEffects::ProposedCombat& proposedCombat)
    : m_ProposedCombat(proposedCombat) {}

// Linux XP2 RVA 0x23ef270
static const GameEffects::ModifierObjectTypeId ProposedCombat_TypeId = {0x3ff64179, 0x56c6, 0x4894, {0x8a, 0x19, 0x8d, 0x81, 0x93, 0x04, 0x30, 0x96}};

// Linux XP2 RVA 0x23ef290
std::string ProposedCombat::GetTypeName() const {
    return "LOC_MODIFIER_OBJECT_PROPOSED_COMBAT";
}

// Linux XP2 RVA 0x23ef2d0
std::string ProposedCombat::GetName() const {
    return "ProposedCombat";
}

GameEffects::ModifierObjectTypeId ProposedCombat::GetTypeId() const {
    return ProposedCombat_TypeId;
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

// Linux XP2 RVA 0x23ef400
std::string ProposedCombat::ToString() const {
    std::stringstream text;
    text << "ProposedCombat";
    return text.str();
}

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x23ef630
bool GameEffects::Objects::ProposedCombat::IsTemporary() const { return true; }

// Linux XP2 RVA 0x23ef640
GameEffects::ProposedCombat * GameEffects::Objects::ProposedCombat::EditCombat() { return &m_ProposedCombat; }

// Linux XP2 RVA 0x23ef660
const GameEffects::ProposedCombat * GameEffects::Objects::ProposedCombat::GetCombat() const { return &m_ProposedCombat; }

namespace GameEffects::Objects {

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

// Linux XP2 RVA 0x23ef760
bool GameEffects::Objects::ProposedCombat::IsFixedLocation() const {
    return true;
}

namespace GameEffects::Objects {

ProposedCombat::~ProposedCombat() = default;

} // namespace GameEffects::Objects
