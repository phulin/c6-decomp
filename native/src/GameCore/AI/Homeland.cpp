#include "FAutoVariableAccess.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/AI/Homeland.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/HomelandAiRecruiter.hpp"
#include "GameCore/AI/HomelandUnit.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/AI/Planning/PlotsOnly.hpp"
#include "GameCore/AI/Religious.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/AllowedMove.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Formation/Movement.hpp"
#include "GameCore/Game/Climate/ClimateData.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Message/ISignal.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/BuildImprovement.hpp"
#include "GameCore/Unit/Operations/FoundCity.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameCore/Unit/Operations/RestRepair.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/Sight/Manager.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x21354c0
bool GameCore::AI::Homeland::IsInitialized() const {
    return m_Initialized;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x21355a0
void Homeland::EstablishPriorities() { m_prioritizedMoves.edit().Update(); }

// Linux XP2 RVA 0x2135460
void Homeland::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    m_prioritizedMoves.edit().Modify(agenda, MoveListType::HOMELAND_MOVE_LIST,
                                    m_pPlayer->GetHandicap());
    m_prioritizedMoves.edit().Update();
}

// Linux XP2 RVA 0x21351c0
void Homeland::InitArchive() {
    m_syncArchive.SetID(m_pPlayer->IsParticipant()
        ? Player::ComponentID{m_pPlayer->GetID(), 0, Player::ComponentID::AI_HOMELAND}.GetBits()
        : UINT32_MAX);
}

} // namespace GameCore::AI
