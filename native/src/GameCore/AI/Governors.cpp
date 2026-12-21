#include "GameCore/ParentPtr.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/AI/Governors.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Governor.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Messages/PlayerOperation.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/IInstance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Operations/Manager.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x2116c00
const GameCore::AI::Governors & Governors::Get(const GameCore::Player::IInstance & player) {
    return Get(&player);
}

// Linux XP2 RVA 0x2116c70
GameCore::AI::Governors & Governors::Edit(GameCore::Player::IInstance & player) {
    return Edit(&player);
}

// Linux XP2 RVA 0x2116d00
GameCore::AI::Governors * Governors::Create() {
    return new Governors;
}

// Linux XP2 RVA 0x21170b0
void Governors::Uninitialize() {
    m_syncArchive.SetID(UINT32_MAX);
    m_offTurnSignal.Unsubscribe();
    m_receivedContractSignal.Unsubscribe();
    m_startTurnSignal.Unsubscribe();
    m_player = nullptr;
}

// Linux XP2 RVA 0x2118170
bool Governors::ReceiveContract(GameCore::AI::Control::Handle & contract) {
    return false;
}

// Linux XP2 RVA 0x2115d40
void Governors::InitArchive() {
    m_syncArchive.SetID(m_player->IsParticipant()
        ? Player::ComponentID{m_player->GetID(), 0, Player::ComponentID::AI_GOVERNORS}.GetBits()
        : UINT32_MAX);
}

} // namespace GameCore::AI
