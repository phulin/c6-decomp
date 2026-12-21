#include "GameCore/Types/Functions.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Player/Bonuses.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/GovernmentBonusName.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/IInstance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

#include "GameCore/Player/ComponentID.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2a565b0
GameCore::Player::Bonuses * Bonuses::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Player_Bonuses.cpp",
        72, 51, 0) Bonuses;
}

// Linux XP2 RVA 0x2a56840
void Bonuses::Uninitialize() { m_syncArchive.SetID(UINT32_MAX); }

// Linux XP2 RVA 0x2a56900
int Bonuses::GetTotalBonus(GameCore::GovernmentBonusTypes type) const { return GetFlatBonus(type); }

// Linux XP2 RVA 0x2a56460
const GameCore::Player::Bonuses & Bonuses::Get(GameCore::PlayerTypes ePlayer) {
    return *static_cast<const Bonuses *>(Manager::GetInstance().GetPlayer(ePlayer).GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a56490
const GameCore::Player::Bonuses & Bonuses::Get(const GameCore::Player::IInstance * pkPlayer) {
    return *static_cast<const Bonuses *>(pkPlayer->GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a564b0
const GameCore::Player::Bonuses & Bonuses::Get(const GameCore::Player::IInstance & kPlayer) {
    return *static_cast<const Bonuses *>(kPlayer.GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a564d0
GameCore::Player::Bonuses & Bonuses::Edit(GameCore::PlayerTypes ePlayer) {
    return *static_cast<Bonuses *>(Manager::GetInstance().GetPlayer(ePlayer).EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a56500
GameCore::Player::Bonuses & Bonuses::Edit(GameCore::Player::IInstance * pkPlayer) {
    return *static_cast<Bonuses *>(pkPlayer->EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a56520
GameCore::Player::Bonuses & Bonuses::Edit(GameCore::Player::IInstance & kPlayer) {
    return *static_cast<Bonuses *>(kPlayer.EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a567a0
GameCore::Player::Bonuses & Bonuses::operator=(const GameCore::Player::Bonuses & rhs) {
    CopyAssignment(m_iFlatBonuses, rhs.m_iFlatBonuses.get());
    return *this;
}

// Linux XP2 RVA 0x2a568b0
int Bonuses::GetFlatBonus(GameCore::GovernmentBonusTypes eBonus) const {
    const int index = static_cast<int>(Types::GetIndex(eBonus));
    if (index == -1 || m_pPlayer->GetCulture().IsInAnarchy()) return 0;
    return m_iFlatBonuses.get()[index];
}

// Linux XP2 RVA 0x2a56910
void Bonuses::ChangeFlatBonus(GameCore::GovernmentBonusTypes eBonus, int iDelta) {
    const int index = static_cast<int>(Types::GetIndex(eBonus));
    if (index != -1) m_iFlatBonuses.edit()[index] += iDelta;
}

// Linux XP2 RVA 0x2a567c0
void Bonuses::Initialize(GameCore::Player::IInstance* player) {
    m_pPlayer = static_cast<Instance*>(player);
    m_syncArchive.SetID(m_pPlayer->IsScratch() ? UINT32_MAX :
        ComponentID(m_pPlayer->GetID(), 0, ComponentID::PLAYER_BONUSES).GetBits());
    Reset();
}

} // namespace GameCore::Player
