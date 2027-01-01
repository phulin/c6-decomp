#include "Civ6/Src/GameCore/XP2/Common/Player_Scoring.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringCategory.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ILogging.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Shared/Random.h"

#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"

#include "CivTech/Libs/Types/Types_FastDelegate.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "CivTech/Libs/Database/include/Database_Interfaces.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/Shared/Utilities.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b7bdd0
Scoring::Scoring(const GameCore::Player::Instance* player)
    : m_pPlayer(player), m_iLastTurnCalculated(-1), m_iCachedScore(0) {
    ::String::Basic header("Game Turn, Player, Score");
    const auto& categories = GameCore::Definitions::GetScoringCategoryDefinitions();
    auto category = categories.begin();
    const auto categoryEnd = categories.end();
    for (; category != categoryEnd; ++category) {
        ::String::Basic categoryHeader;
        categoryHeader.Format(", %s", (*category)->GetCategoryType());
        header += categoryHeader;
    }
    GameCore::Context::Globals::GetLogging()->SetLogFileName(
        GAME_PLAYER_SCORE, L"Game_PlayerScores.csv", 0, header.c_str());
    GameCore::Context::Globals::GetLogging()->SetTypeEnabled(GAME_PLAYER_SCORE, true);
}

// Linux XP2 RVA 0x2b7bf10
int Scoring::CalculateScore(bool forceUpdates) {
    const int turn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    if (turn == m_iLastTurnCalculated && !forceUpdates) return m_iCachedScore;

    auto* logFile = GameCore::Context::Globals::GetLogging()->GetLogFile(GAME_PLAYER_SCORE);
    ::String::Basic line;
    line.Reserve(0x80);
    line.Format("%d, %d, XX", turn, m_pPlayer->GetID());
    m_iCachedScore = 0;
    m_iLastTurnCalculated = turn;

    const GameCore::Definition::ScoringCategoryCollection& categories =
        GameCore::Definitions::GetScoringCategoryDefinitions();
    const GameCore::Definition::ScoringLineItemCollection& lineItems =
        GameCore::Definitions::GetScoringLineItemDefinitions();
    (void)lineItems;
    ::String::Basic categoryScoreText;
    for (auto category = categories.begin(); category != categories.end(); ++category) {
        const int categoryScore = GetCategoryScore(*category);
        categoryScoreText.Format(", %d", categoryScore);
        line += categoryScoreText;
        m_iCachedScore += categoryScore;
    }

    if (logFile) {
        categoryScoreText.Format("%d", m_iCachedScore);
        line.Replace("XX", categoryScoreText.c_str());
        logFile->Message(line.c_str());
    }
    return m_iCachedScore;
}

// Linux XP2 RVA 0x2b7c1d0
int Scoring::GetScore() const {
    const int turn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    if (turn == m_iLastTurnCalculated) return m_iCachedScore;

    int score = 0;
    const auto& categories = GameCore::Definitions::GetScoringCategoryDefinitions();
    for (auto category = categories.begin(); category != categories.end(); ++category)
        score += GetCategoryScore(*category);
    return score;
}

// Linux XP2 RVA 0x2b7c0f0
int Scoring::GetCategoryScore(
    const GameCore::Definition::ScoringCategoryReference& categoryReference) const {
    const auto& categories = GameCore::Definitions::GetScoringCategoryDefinitions();
    GameCore::Definitions::GetScoringLineItemDefinitions();
    const auto* category = categories.At(categoryReference->GetCollectionIndex());
    int score = 0;
    const float categoryMultiplier = category->GetMultiplier();
    if (categoryMultiplier > 0.0f) {
        const auto& items = category->GetScoringLineItemCollection();
        auto item = items.begin();
        const auto itemEnd = items.end();
        for (; item != itemEnd; ++item) {
            const float itemMultiplier = (*item)->GetMultiplier();
            if (itemMultiplier > 0.0f)
                score += static_cast<int>(itemMultiplier * GetRawScore(*item));
        }
    }
    return static_cast<int>(categoryMultiplier * score);
}

// Linux XP2 RVA 0x2b7c260
int Scoring::GetRawScore(
    const GameCore::Definition::ScoringLineItemReference& lineItemReference) const {
    int iRawCount = 0;
    Game::Instance * pGame = GameCore::Context::Globals::GetGame();
    (void)pGame;
    const Game::Eras & currentEra = GameCore::Game::Eras::Get();

    if (lineItemReference->IsCities()) {
        iRawCount = m_pPlayer->GetStats().GetNumCities();
    } else if (lineItemReference->IsCivics()) {
        iRawCount = m_pPlayer->GetCulture().GetNumCivicsCompleted(true);
    } else if (lineItemReference->IsDistricts()) {
        iRawCount = m_pPlayer->GetStats().GetNumDistrictsCompleted(true, true);
    } else if (lineItemReference->IsGreatPeople()) {
        iRawCount = m_pPlayer->GetStats().GetNumGreatPeopleEarned();
    } else if (lineItemReference->IsPopulation()) {
        iRawCount = m_pPlayer->GetStats().GetPopulation();
    } else if (lineItemReference->IsReligion()) {
        iRawCount = m_pPlayer->GetStats().GetNumBeliefsInReligion();
    } else if (lineItemReference->IsTechs()) {
        iRawCount = m_pPlayer->GetTechs().GetNumTechsResearched(true);
    } else if (lineItemReference->IsWonders()) {
        iRawCount = m_pPlayer->GetStats().GetNumWonders();
    } else if (lineItemReference->IsTrade()) {
        iRawCount = m_pPlayer->GetTrade().GetOutgoingRouteCapacity();
    } else if (lineItemReference->IsPillage()) {
        iRawCount = m_pPlayer->GetStats().GetNumtTilesPillaged();
    } else if (lineItemReference->IsGoldPerTurn()) {
        iRawCount = m_pPlayer->GetTreasury().GetGoldYield().AsInt();
        iRawCount -= m_pPlayer->GetTreasury().GetTotalMaintenance().AsInt();
    } else if (lineItemReference->IsScoringScenario1()) {
        iRawCount = m_pPlayer->GetScoringScenario1();
    } else if (lineItemReference->IsScoringScenario2()) {
        iRawCount = m_pPlayer->GetScoringScenario2();
    } else if (lineItemReference->IsScoringScenario3()) {
        iRawCount = m_pPlayer->GetScoringScenario3();
    } else if (lineItemReference->IsEraScore() && m_pPlayer->IsMajor()) {
        iRawCount = currentEra.GetPlayerCurrentScore(m_pPlayer->GetID());
    } else if (lineItemReference->IsBuildings()) {
        iRawCount = m_pPlayer->GetStats().GetNumBuildingsCompleted();
    } else if (lineItemReference->IsConverted()) {
        iRawCount = m_pPlayer->GetStats().GetNumForeignCitiesFollowingReligion(true);
    }
    return iRawCount;
}

Scoring::~Scoring() = default;

} // namespace GameCore::Player
