#include "Civ6/Src/GameCore/XP2/Common/Player_Scoring.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringCategory.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/TreasuryAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditDiplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/CultureAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditReligion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditTreasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditEspionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Alive.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/FormationsAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/BoostSupportAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ErasAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/EspionageAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ReligionAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceResources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ScoringAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceCultureAI.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceScratch.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/HeroesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/TreasuryUnitMaintenance.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringCategory.parts/ScoringCategory.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.parts/ScoringLineItem.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/BuildingFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/CultureBombTrigger.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Scoring.inl"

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

// Linux XP2 RVA 0x2b7c260
int Scoring::GetRawScore(
    const GameCore::Definition::ScoringLineItemReference& lineItemReference) const {
    GameCore::Context::Globals::GetGame();
    if (lineItemReference->IsCities()) return m_pPlayer->GetStats().GetNumCities();
    if (lineItemReference->IsCivics()) return m_pPlayer->GetCulture().GetNumCivicsCompleted(true);
    if (lineItemReference->IsDistricts()) return m_pPlayer->GetStats().GetNumDistrictsCompleted(true, true);
    if (lineItemReference->IsGreatPeople()) return m_pPlayer->GetStats().GetNumGreatPeopleEarned();
    if (lineItemReference->IsPopulation()) return m_pPlayer->GetStats().GetPopulation();
    if (lineItemReference->IsReligion()) return m_pPlayer->GetStats().GetNumBeliefsInReligion();
    if (lineItemReference->IsTechs()) return m_pPlayer->GetTechs().GetNumTechsResearched(true);
    if (lineItemReference->IsWonders()) return m_pPlayer->GetStats().GetNumWonders();
    if (lineItemReference->IsTrade()) return m_pPlayer->GetTrade().GetOutgoingRouteCapacity();
    if (lineItemReference->IsPillage()) return m_pPlayer->GetStats().GetNumtTilesPillaged();
    if (lineItemReference->IsGoldPerTurn()) {
        const int goldYield = m_pPlayer->GetTreasury().GetGoldYield().AsInt();
        const int maintenance = m_pPlayer->GetTreasury().GetTotalMaintenance().AsInt();
        return goldYield - maintenance;
    }
    if (lineItemReference->IsScoringScenario1()) return m_pPlayer->GetScoringScenario1();
    if (lineItemReference->IsScoringScenario2()) return m_pPlayer->GetScoringScenario2();
    if (lineItemReference->IsScoringScenario3()) return m_pPlayer->GetScoringScenario3();
    if (lineItemReference->IsEraScore() && m_pPlayer->IsMajor())
        return GameCore::Game::Eras::Get().GetPlayerCurrentScore(m_pPlayer->GetID());
    if (lineItemReference->IsBuildings()) return m_pPlayer->GetStats().GetNumBuildingsCompleted();
    if (lineItemReference->IsConverted()) return m_pPlayer->GetStats().GetNumForeignCitiesFollowingReligion(true);
    return 0;
}

} // namespace GameCore::Player
