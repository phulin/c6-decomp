#include "FAutoVariableAccess.inl"
#include "Types/Vector.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/AI/Economic.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/Control/UnitRequestContract.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/Governors.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/UnitProduction.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Operations/Operation.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/MutuallyExclusiveBuilding.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Message/ISignal.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Messages/PlayerOperation.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x20a4380
bool GameCore::AI::Economic::IsInitialized() const {
    return m_Initialized;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20a4280
void Economic::InitializePostLoad() {
    for (auto& contract : m_managedContracts.edit()) contract.InitializePostLoad();
}

// Linux XP2 RVA 0x20a7470
bool Economic::ReceiveContract(GameCore::AI::Control::Handle & contract) {
    if (!contract->Validate(*this)) return false;
    m_managedContracts.edit().push_back(contract);
    return true;
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x20a3b80
Economic::~Economic() = default;

// Linux XP2 RVA 0x20a42d0
void Economic::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    auto& handler = Context::Globals::GetGame()->GetGlobalAi().GetSavingsHandler();
    handler.ExecuteAgendaQuery(m_savingWeights.edit(), agenda, m_player->GetHandicap());
    unsigned total = 0;
    for (int weight : m_savingWeights.get()) total += static_cast<unsigned>(weight);
    m_totalSavingWeight = static_cast<int>(total);
}

// Linux XP2 RVA 0x20a5a60
GameCore::PlayerTypes Economic::GetOwner() const {
    return m_player->GetID();
}

// Linux XP2 RVA 0x20a3f70
void Economic::InitArchive() {
    m_syncArchive.SetID(m_player->IsParticipant()
        ? Player::ComponentID{m_player->GetID(), 0, Player::ComponentID::AI_ECONOMIC}.GetBits()
        : UINT32_MAX);
}

} // namespace GameCore::AI
