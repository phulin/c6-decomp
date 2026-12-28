#include "EASTL/fixed_vector.h"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Player/CapturedSpy.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/MissionHistoryRecord.hpp"
#include "GameCore/Player/OffMapSpy.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Cache/Player/Diplomacy.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "Localization/String.hpp"
#include "au/GameCore/Cache/Player/DiplomacyUpdate.cpp.h"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27cde60
void Diplomacy::Initialize(const GameCore::Player::Diplomacy* pkSource, bool) { Update(pkSource, false, false); }

// Linux XP2 RVA 0x27cde70
void Diplomacy::Update(const GameCore::Player::Diplomacy* pkSource, bool, bool bSyncCheck) {
    if (bSyncCheck) {
        GameCore::PlayerDiplomacy::Reflection::Variants1 kVariants;
        Fill(pkSource, &kVariants);
    }
    Fill(pkSource, &m_kValues);
}

// Linux XP2 RVA 0x27ce210
void Diplomacy::Fill(const GameCore::Player::Diplomacy* pkDiplomacy, GameCore::PlayerDiplomacy::Reflection::Variants1* pkVariants) {
    for (const auto eOther : GameCore::Player::Manager::GetInstance().GetWasEverAliveIDs()) {
        const int i = static_cast<int>(eOther);
        pkVariants->m_iMetTurn[i] = pkDiplomacy->HasMet(eOther) ? pkDiplomacy->GetMetTurn(eOther) : -1;
        pkVariants->m_bAtWarWith[i] = pkDiplomacy->IsAtWarWith(eOther);
        pkVariants->m_iAtWarChangeTurn[i] = pkDiplomacy->GetAtWarChangeTurn(eOther);
        pkVariants->m_bCanDeclareWarOn[i] =
            pkDiplomacy->CanDeclareWarOn(eOther, static_cast<WarTypes>(0x4396d725), false, false, -1, nullptr);
        pkVariants->m_bCanLiberateCityTo[i] = pkDiplomacy->CanLiberateCityTo(eOther);
        pkVariants->m_bCanMakePeaceWith[i] = pkDiplomacy->CanMakePeaceWith(eOther, false, nullptr);
        pkVariants->m_bIsEnforcingBorders[i] = pkDiplomacy->IsEnforcingBorders(eOther);
        pkVariants->m_diplomaticVisibility[i] = pkDiplomacy->GetVisibilityOn(eOther);

        const auto* pkParameters = ::GameCore::Context::Globals::GetParameters();
        pkVariants->m_iAllianceLevel[i] = pkDiplomacy->GetAllianceLevelWithPlayer(eOther);
        int iPointsForLastLevel = 0;
        int iPointsForLevel = 0;
        switch (pkVariants->m_iAllianceLevel[i]) {
        case 1:
            iPointsForLevel = Rules::Economic::Get().AdjustForGameSpeed(pkParameters->ALLIANCE_LEVEL_TWO_XP());
            break;
        case 2:
            iPointsForLastLevel = Rules::Economic::Get().AdjustForGameSpeed(pkParameters->ALLIANCE_LEVEL_TWO_XP());
            iPointsForLevel = Rules::Economic::Get().AdjustForGameSpeed(pkParameters->ALLIANCE_LEVEL_THREE_XP());
            break;
        }
        pkVariants->m_iAlliancePoints[i] = pkDiplomacy->GetAlliancePointsWithPlayer(eOther) - iPointsForLastLevel;
        pkVariants->m_iAlliancePointsForLevel[i] = iPointsForLevel - iPointsForLastLevel;
        pkVariants->m_sAlliancePointTooltips[i].Empty();
        pkVariants->m_iAlliancePointsPerTurn[i] = GameCore::Game::DiplomaticRelations::Get().GetAlliancePointsPerTurn(
            pkDiplomacy->GetPlayer().GetID(), eOther, &pkVariants->m_sAlliancePointTooltips[i]);
        pkVariants->m_iGrievances[i] = pkDiplomacy->GetGrievancesFromPlayer(eOther);
        pkVariants->m_iAllianceTurnsToExpiration[i] = pkDiplomacy->GetAllianceTurnsUntilEnd(eOther);
        pkVariants->m_iAllianceType[i] = static_cast<int>(pkDiplomacy->GetAllianceType(eOther));
    }
    pkVariants->m_iSpyCapacity = pkDiplomacy->GetPlayer().GetEspionage().GetSpyCapacity();
}

// Linux XP2 RVA 0x27ce630
void Diplomacy::Fill(const GameCore::Player::Diplomacy* pkDiplomacy, Values& kValues) { Fill(pkDiplomacy, &kValues); }

} // namespace GameCore::Cache::Player
