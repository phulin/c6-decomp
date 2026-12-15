#include "GameEffects/EffectParameters.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameEffects/Effects/Visibility.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23aa070
bool AllianceGrantSharedVis::Initialize(const EffectParameters& parameters) {
    m_Owner = parameters.Owner;
    return true;
}

// Linux XP2 RVA 0x23aa0d0
bool AllianceGrantSharedVis::Apply(PlayerReference first, PlayerReference second) {
    auto* game = Simulation::Diplomacy::ActiveGame();
    auto* relations = game ? Simulation::Diplomacy::Relations(*game) : nullptr;
    if (!relations) return false;
    if (relations->GetAlliesShareVisFlag()) {
        if (!game->visibility) return false;
        game->visibility->AddOutgoingVisibility(first->GetID(), second->GetID());
        game->visibility->AddOutgoingVisibility(second->GetID(), first->GetID());
    }
    return true;
}

// Linux XP2 RVA 0x23aa150
bool AllianceGrantSharedVis::Remove(PlayerReference first, PlayerReference second) {
    auto* game = Simulation::Diplomacy::ActiveGame();
    auto* relations = game ? Simulation::Diplomacy::Relations(*game) : nullptr;
    if (!relations) return false;
    if (relations->GetAlliesShareVisFlag()) {
        if (!game->visibility) return false;
        game->visibility->RemoveOutgoingVisibility(first->GetID(), second->GetID());
        game->visibility->RemoveOutgoingVisibility(second->GetID(), first->GetID());
    }
    return true;
}

// Linux XP2 RVA 0x23a59c0
bool AdjustPlayerAllAlliancesProvideSharedVis::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_bNoPenalties = args.GetBooleanValue("ShareVis", false);
    return true;
}

// Linux XP2 RVA 0x23a5a20
bool AdjustPlayerAllAlliancesProvideSharedVis::Apply(PlayerReference player) {
    player->EditDiplomacy()->SetAlliancesProvideSharedVis(m_bNoPenalties);
    return true;
}

// Linux XP2 RVA 0x23a5a40
bool AdjustPlayerAllAlliancesProvideSharedVis::Remove(PlayerReference player) {
    player->EditDiplomacy()->SetAlliancesProvideSharedVis(!m_bNoPenalties);
    return true;
}

// Linux XP2 RVA 0x23a59a0
const char* AdjustPlayerAllAlliancesProvideSharedVis::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ALL_ALLIANCES_PROVIDE_SHARED_VIS"; }

// Linux XP2 RVA 0x23a59b0
void AdjustPlayerAllAlliancesProvideSharedVis::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23aa050
const char* AllianceGrantSharedVis::GetTypeName() { return "EFFECT_ALLIANCE_GRANT_SHARED_VIS"; }

// Linux XP2 RVA 0x23aa060
void AllianceGrantSharedVis::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Effects
