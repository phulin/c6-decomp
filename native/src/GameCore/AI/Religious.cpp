#include "GameCore/Player/ComponentID.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/GENERALIZEDASSIGNMENT_ALGORITHM/Functions.hpp"
#include "GameCore/AI/Religious.hpp"
#include "FAutoArchive.hpp"
#include "GameCore/AI/BeliefAnalysis.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/CityReligionAnalysis.hpp"
#include "GameCore/AI/Control/Factory.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/Control/UnitRequestContract.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/CityReligiousPressure.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/BeliefClass.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Messages/PlayerOperation.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Operations/Manager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Religion.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x2173190
void Religious::InitializePostLoad() {
    for (auto& handle : m_managedContracts.edit()) handle.InitializePostLoad();
}

// Linux XP2 RVA 0x2174bb0
bool Religious::ReceiveContract(GameCore::AI::Control::Handle & contract) {
    if (!contract->Validate(*this)) return false;
    m_managedContracts.edit().push_back(contract);
    return true;
}

// Linux XP2 RVA 0x21761c0
void Religious::PostAutoArchiveCreate(GameCore::Player::Instance * owner) {
    InitializeArchive();
    m_player = owner;
}

// Linux XP2 RVA 0x2183460
FAutoArchive & Religious::GetAutoArchive() {
    return m_syncArchive;
}

// Linux XP2 RVA 0x2b624c0
void Religious::ChoosePantheon() {
    m_mustFoundPantheon.edit() = true;
}

// Linux XP2 RVA 0x2ca03e0
void Religious::SetFavoredReligion(GameCore::ReligionTypes rel) {
    m_favoredReligion.edit() = rel;
}

// Linux XP2 RVA 0x2171ea0
void Religious::InitializeBeliefAnalyzers() {
    const auto count = Context::Globals::GetContext() && Context::Globals::GetDefinitions()
        ? Definitions::GetBeliefDefinitions().GetCount() : 0u;
    auto& beliefs = m_beliefAnalyzers.edit();
    beliefs.resize(count);
    for (unsigned i = 0; i < count; ++i)
        beliefs[i].Initialize(static_cast<BeliefTypes>(i), m_player);
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x21d6410
bool GameCore::AI::Religious::IsReligionComplete() const { return m_isReligionComplete.get(); }

// Linux XP2 RVA 0x20ddec0
GameCore::ReligionTypes GameCore::AI::Religious::GetFavoredReligion() const { return m_favoredReligion.get(); }

namespace GameCore::AI {

// Linux XP2 RVA 0x21738a0
GameCore::PlayerTypes Religious::GetOwner() const {
    return m_player->GetID();
}

// Linux XP2 RVA 0x2172c40
void Religious::InitializeArchive() {
    m_syncArchive.SetID(m_player->IsParticipant()
        ? Player::ComponentID{m_player->GetID(), 0, Player::ComponentID::AI_RELIGION}.GetBits()
        : UINT32_MAX);
}

// Linux XP2 RVA 0x2174c80
void Religious::OnReligionFounded(GameCore::PlayerTypes founder, GameCore::ReligionTypes religion) {
    if (founder == m_player->GetID()) m_favoredReligion = religion;
}

} // namespace GameCore::AI
