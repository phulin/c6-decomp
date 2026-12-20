#include "GameCore/Player/Bonuses.hpp"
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

namespace GameCore::Player {

// Linux XP2 RVA 0x2a565b0
GameCore::Player::Bonuses * Bonuses::Create() { return new Bonuses; }

// Linux XP2 RVA 0x2a56840
void Bonuses::Uninitialize() { m_syncArchive.SetID(UINT32_MAX); }

// Linux XP2 RVA 0x2a56900
int Bonuses::GetTotalBonus(GameCore::GovernmentBonusTypes type) const { return GetFlatBonus(type); }

} // namespace GameCore::Player
