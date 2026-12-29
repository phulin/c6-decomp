#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_World_Congress.h"
#include "Reconstruction/inc/GameCore/Cache/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Phase_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/GameCore/Rules/Diplomacy/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Diplomacy.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Culture_GreatWorks.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.h"
#include "EASTL/list.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameEras_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"
#include <algorithm>

namespace Localization { String Lookup(const char* key); }

namespace GameCore::Cache::Congress {

uint Manager::ms_uiComponentIndex = ~0u;
uint Manager::ms_uiComponentID = 0;

// Linux XP2 RVA 0x280b670
Manager& Manager::Edit() {
    return *static_cast<Manager*>(GameCore::Cache::Game::EditInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x280b690
void Manager::RegisterComponent(const char* pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = GameCore::Cache::Game::EditInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = GameCore::Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x280b710
Manager* Manager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
                C6_SRC_XP2_CACHE("Cache_World_Congress.cpp"), 35, 51, 0) Manager();
}

// Linux XP2 RVA 0x280b810
void Manager::Initialize(GameCore::Game::IInstance* pkParent) { m_pkParent = pkParent; }

// Linux XP2 RVA 0x280b860
void Manager::UpdateCache(bool, bool bSyncCheck) {
    if (bSyncCheck) Check(m_kValues);
}

// Linux XP2 RVA 0x280b8a0
GameCore::TurnSegmentTypes Manager::GetResolutions(::Types::Vector<GameCore::ResolutionTypes, ::Types::LinearAlloc::Default<1, 0>>& outputGuys,
                                                    GameCore::PlayerTypes whichPlayer) const {
    outputGuys.clear();
    ::Types::Vector<GameCore::ResolutionTypes, ::Types::LinearAlloc::Default<1, 0>> resolutions;
    auto segment = static_cast<GameCore::TurnSegmentTypes>(-1);
    if (GameCore::Congress::Manager::Get().GetResolutionsToDecideOn(resolutions, whichPlayer))
        segment = static_cast<GameCore::TurnSegmentTypes>(0xd74f83e5u);
    else if (GameCore::Congress::Manager::Get().GetResolutionsToVoteOn(resolutions, whichPlayer))
        segment = static_cast<GameCore::TurnSegmentTypes>(0xb52a667bu);
    else
        GameCore::Congress::Manager::Get().GetActiveResolutions(resolutions);
    const auto& definitions = GameCore::Definitions::GetResolutionDefinitions();
    for (const auto resolution : resolutions)
        outputGuys.push_back(static_cast<GameCore::ResolutionTypes>(definitions.At(static_cast<uint>(resolution))->GetResolutionTypeHash()));
    return segment;
}

// Linux XP2 RVA 0x280b9b0
int Manager::GetMaxVotesandFavorArray(GameCore::PlayerTypes tPlayer, ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>& outputCosts) const {
    const auto& players = GameCore::Player::Manager::GetInstance();
    outputCosts.clear();
    if (GameCore::Player::Manager::HasInstance() && players.IsValid(tPlayer)) {
        const int favor = GameCore::Player::Congress::Get(tPlayer).GetDiplomaticFavor();
        int votes = 1;
        int cost;
        do {
            cost = GameCore::Rules::Economic::Get().GetFavorCostOfVotes(votes);
            outputCosts.push_back(cost);
            ++votes;
        } while (cost <= favor);
        return votes - 2;
    }
    return 0;
}

// Linux XP2 RVA 0x280baa0
::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0>> Manager::GetPossibleResolutionTargetsForUI(
    GameCore::PlayerTypes ePlayer, GameCore::ResolutionTypes eRes) const {
    ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0>> targets;
    GameCore::Congress::Manager::Get().GetPossibleResolutionTargetsForUI(ePlayer, eRes, targets);
    return targets;
}

// Linux XP2 RVA 0x280baf0
::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0>> Manager::GetResolutionSummary(
    GameCore::ResolutionTypes inputType, bool bOld) const {
    ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0>> summary;
    const auto* resolution = bOld ? GameCore::Congress::Manager::Get().FindOldResolution(inputType)
                                  : GameCore::Congress::Manager::Get().FindResolution(inputType);
    if (resolution) {
        const auto* definition = GameCore::Definitions::GetResolutionDefinitions().Find(static_cast<uint>(resolution->GetResolutionType()));
        const int option = resolution->GetSelectedOption();
        if (option == 1) {
            summary.push_back(::String::BasicA(definition->GetEffect1Description()));
            summary.push_back(::String::BasicA(definition->GetEffect2Description()));
            summary.push_back(::String::BasicA(Localization::Lookup("LOC_WORLD_CONGRESS_CHOICE_A").toUTF8()));
            summary.push_back(::String::BasicA(Localization::Lookup("LOC_WORLD_CONGRESS_CHOICE_B").toUTF8()));
        } else {
            summary.push_back(::String::BasicA(definition->GetEffect2Description()));
            summary.push_back(::String::BasicA(definition->GetEffect1Description()));
            summary.push_back(::String::BasicA(Localization::Lookup("LOC_WORLD_CONGRESS_CHOICE_B").toUTF8()));
            summary.push_back(::String::BasicA(Localization::Lookup("LOC_WORLD_CONGRESS_CHOICE_A").toUTF8()));
        }
        summary.push_back(resolution->GetTargetStringForUI());
    }
    return summary;
}

// Linux XP2 RVA 0x280bdc0
const char* Manager::GetResolutionTypeString(GameCore::ResolutionTypes eRes) const {
    return GameCore::Congress::Manager::Get().GetResolutionTypeString(eRes);
}

// Linux XP2 RVA 0x280bde0
GameCore::PlayerTypes Manager::GetResolutionWinningPlayer(GameCore::ResolutionTypes inputType) const {
    if (const auto* resolution = GameCore::Congress::Manager::Get().FindResolution(inputType)) return resolution->GetWinningPlayer();
    return GameCore::PlayerTypes::NO_PLAYER;
}

// Linux XP2 RVA 0x280be10
GameCore::TurnSegmentTypes Manager::GetDiscussions(::Types::Vector<GameCore::DiscussionTypes, ::Types::LinearAlloc::Default<1, 0>>& outputGuys,
                                                    ::Types::Vector<GameCore::PlayerTypes, ::Types::LinearAlloc::Default<1, 0>>& outputSenders,
                                                    ::Types::Vector<GameCore::PlayerTypes, ::Types::LinearAlloc::Default<1, 0>>& outputTargets,
                                                    GameCore::PlayerTypes whichPlayer, ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>& iExtraInfo,
                                                    bool bWantToPropose) const {
    outputSenders.clear();
    outputGuys.clear();
    outputTargets.clear();
    ::Types::Vector<const GameCore::Congress::Discussion*, ::Types::LinearAlloc::Default<1, 0>> discussions;
    ::Types::Vector<GameCore::DiscussionTypes, ::Types::LinearAlloc::Default<1, 0>> proposals;
    ::Types::Vector<GameCore::PlayerTypes, ::Types::LinearAlloc::Default<1, 0>> targets;
    ::Types::Vector<GameCore::ProposalRestrictionReasons, ::Types::LinearAlloc::Default<1, 0>> alreadySuggested;
    ::Types::Vector<GameCore::VotingRestrictionReasons, ::Types::LinearAlloc::Default<1, 0>> votingRestrictions;
    auto segment = static_cast<GameCore::TurnSegmentTypes>(-1);
    if (bWantToPropose && !GameCore::Phase::Processor::IsCurrentTurnSegment(static_cast<GameCore::TurnSegmentTypes>(0xb52a667bu))
        && !GameCore::Phase::Processor::IsCurrentTurnSegment(static_cast<GameCore::TurnSegmentTypes>(0x2c2337c1u))) {
        const bool canPropose = GameCore::Congress::Manager::Get().GetDiscussionsToDecideOn(proposals, targets, alreadySuggested, whichPlayer);
        segment = static_cast<GameCore::TurnSegmentTypes>(0x2c2337c1u);
        for (uint i = 0, n_end = proposals.size(); i < n_end; ++i) {
            outputSenders.push_back(whichPlayer);
            outputTargets.push_back(targets[i]);
            iExtraInfo.push_back(static_cast<int>(alreadySuggested[i]));
            outputGuys.push_back(proposals[i]);
        }
    } else {
        if (GameCore::Congress::Manager::Get().GetDiscussionsToVoteOn(discussions, votingRestrictions, whichPlayer)) {
            segment = static_cast<GameCore::TurnSegmentTypes>(0xb52a667bu);
            int index = 0;
            for (const auto* discussion : discussions) {
                outputSenders.push_back(discussion->GetRequestingPlayer());
                outputGuys.push_back(discussion->GetDiscussionType());
                outputTargets.push_back(static_cast<GameCore::PlayerTypes>(discussion->GetTarget()));
                iExtraInfo.push_back(static_cast<int>(votingRestrictions[index]));
                ++index;
            }
        } else if (GameCore::Congress::Manager::Get().GetActiveDiscussions(discussions)) {
            for (const auto* discussion : discussions) {
                outputSenders.push_back(discussion->GetRequestingPlayer());
                outputGuys.push_back(discussion->GetDiscussionType());
                outputTargets.push_back(static_cast<GameCore::PlayerTypes>(discussion->GetTarget()));
                iExtraInfo.push_back(discussion->IsNew());
                for (uint i = 0; i < 64; ++i)
                    iExtraInfo.push_back(discussion->GetPlayerVotes(static_cast<GameCore::PlayerTypes>(i)));
            }
        }
    }
    return segment;
}

// Linux XP2 RVA 0x280c210
int Manager::GetTurnsUntilMeeting() const { return GameCore::Congress::Manager::Get().GetTurnsUntilNextNormalSession(); }

// Linux XP2 RVA 0x280c220
GameCore::FixedPoint Manager::GetTurnPercentage() const {
    const int turns = GameCore::Rules::Diplomacy::Get().GetWorldCongressTurnsBetweenSessions();
    return (turns - GetTurnsUntilMeeting()) * 100.0f / turns;
}

// Linux XP2 RVA 0x280c270
bool Manager::IsInSession() const {
    return GameCore::Phase::Processor::IsCurrentTurnSegment(static_cast<GameCore::TurnSegmentTypes>(0xb52a667bu))
        || GameCore::Phase::Processor::IsCurrentTurnSegment(static_cast<GameCore::TurnSegmentTypes>(0x2c2337c1u));
}

// Linux XP2 RVA 0x280c290
bool Manager::AreResolutionsNew() const {
    return GameCore::Congress::Manager::Get().GetLastCongressTurn() + 1 == GameCore::Game::GetInstance().GetCurrentGameTurn();
}

// Linux XP2 RVA 0x280c2c0
void Manager::GetReviewItems(::Types::Vector<GameCore::DiscussionTypes, ::Types::LinearAlloc::Default<1, 0>>& vOutputDiscussions,
                             ::Types::Vector<GameCore::Cache::Congress::Manager::ReviewItemReturn, ::Types::LinearAlloc::Default<1, 0>>& vDiscussionData,
                             ::Types::Vector<GameCore::ResolutionTypes, ::Types::LinearAlloc::Default<1, 0>>& vOutputResolutions,
                             ::Types::Vector<GameCore::Cache::Congress::Manager::ReviewItemReturn, ::Types::LinearAlloc::Default<1, 0>>& vResolutionsData) const {
    ::Types::Vector<const GameCore::Congress::Discussion*, ::Types::LinearAlloc::Default<1, 0>> discussions;
    GameCore::Congress::Manager::Get().GetItemsFromLastSession(discussions, vOutputResolutions);
    for (const auto type : vOutputResolutions) {
        if (const auto* resolution = GameCore::Congress::Manager::Get().FindResolution(type)) {
            const auto* definition = GameCore::Definitions::GetResolutionDefinitions().Find(static_cast<uint>(resolution->GetResolutionType()));
            ::Types::StaticArray<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, 64> chosenTargets;
            resolution->GetChosenTargetsForUI(chosenTargets);
            ReviewItemReturn entry;
            for (const auto player : GameCore::Player::Manager::GetInstance().GetAliveMajorIDs()) {
                entry.ePlayer.push_back(player);
                entry.NumVotes.push_back(resolution->GetPlayerVotes(player));
                const int option = resolution->GetSelectedOption(player);
                entry.OptionChosen.push_back(option);
                if (option == 1) {
                    entry.OptionChosenLabel.push_back(::String::BasicA(Localization::Lookup("LOC_WORLD_CONGRESS_CHOICE_A").toUTF8()));
                    entry.OptionChosenDescription.push_back(::String::BasicA(definition->GetEffect1Description()));
                    entry.OptionRejectedDescription.push_back(::String::BasicA(definition->GetEffect2Description()));
                } else {
                    entry.OptionChosenLabel.push_back(::String::BasicA(Localization::Lookup("LOC_WORLD_CONGRESS_CHOICE_B").toUTF8()));
                    entry.OptionChosenDescription.push_back(::String::BasicA(definition->GetEffect2Description()));
                    entry.OptionRejectedDescription.push_back(::String::BasicA(definition->GetEffect1Description()));
                }
                entry.ResolutionTarget.push_back(chosenTargets[static_cast<int>(player)]);
            }
            vResolutionsData.push_back(entry);
        }
    }
    for (const auto* discussion : discussions) {
        vOutputDiscussions.push_back(discussion->GetDiscussionType());
        ReviewItemReturn entry;
        for (const auto player : GameCore::Player::Manager::GetInstance().GetAliveMajorIDs()) {
            entry.ePlayer.push_back(player);
            entry.OptionChosen.push_back(discussion->GetTarget());
            entry.NumVotes.push_back(discussion->GetPlayerVotes(player));
        }
        vDiscussionData.push_back(entry);
    }
}

// Linux XP2 RVA 0x280c800
Manager::ReviewItemReturn Manager::GetSingleReviewItem(GameCore::ResolutionTypes eRes) const {
    const auto* definition = GameCore::Definitions::GetResolutionDefinitions().Find(static_cast<uint>(eRes));
    ReviewItemReturn entry;
    if (definition) {
        const auto* resolution = GameCore::Congress::Manager::Get().FindOldResolution(eRes);
        if (resolution && resolution->GetResolutionType() != static_cast<GameCore::ResolutionTypes>(-1)) {
            ::Types::StaticArray<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, 64> chosenTargets;
            resolution->GetChosenTargetsForUI(chosenTargets);
            for (const auto player : GameCore::Player::Manager::GetInstance().GetAliveMajorIDs()) {
                entry.ePlayer.push_back(player);
                entry.NumVotes.push_back(resolution->GetPlayerVotes(player));
                const int option = resolution->GetSelectedOption(player);
                entry.OptionChosen.push_back(option);
                if (option == 1) {
                    entry.OptionChosenLabel.push_back(::String::BasicA(Localization::Lookup("LOC_WORLD_CONGRESS_CHOICE_A").toUTF8()));
                    entry.OptionChosenDescription.push_back(::String::BasicA(definition->GetEffect1Description()));
                    entry.OptionRejectedDescription.push_back(::String::BasicA(definition->GetEffect2Description()));
                } else {
                    entry.OptionChosenLabel.push_back(::String::BasicA(Localization::Lookup("LOC_WORLD_CONGRESS_CHOICE_B").toUTF8()));
                    entry.OptionChosenDescription.push_back(::String::BasicA(definition->GetEffect2Description()));
                    entry.OptionRejectedDescription.push_back(::String::BasicA(definition->GetEffect1Description()));
                }
                entry.ResolutionTarget.push_back(chosenTargets[static_cast<int>(player)]);
            }
        }
    }
    return entry;
}

// Linux XP2 RVA 0x280cb60
int Manager::GetTurnsUntilSpecialMeeting() const {
    const int turnsBetween = GameCore::Rules::Diplomacy::Get().GetWorldCongressTurnsBetweenSpecialSessions();
    const int turns = GameCore::Congress::Manager::Get().GetLastSpecialCongressTurn() - GameCore::Game::GetInstance().GetCurrentGameTurn() + turnsBetween;
    if (turns >= 0) return turns;
    return 0;
}

// Linux XP2 RVA 0x280cba0
void Manager::GetResolutionFavored(GameCore::ResolutionTypes eRes, ::Types::Vector<GameCore::PlayerTypes, ::Types::LinearAlloc::Default<1, 0>>& vFavoredPlayers,
                                   ::Types::Vector<GameCore::PlayerTypes, ::Types::LinearAlloc::Default<1, 0>>& vDisfavoredPlayers) const {
    vFavoredPlayers.clear();
    vDisfavoredPlayers.clear();
    for (auto* player : GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
        if (player->IsAI()) {
            const auto resolution = GameCore::Types::GetIndex(eRes);
            if (resolution != static_cast<GameCore::ResolutionTypes>(-1)) {
                if (player->GetCultureAI().IsResolutionFavored(resolution)) vFavoredPlayers.push_back(player->GetID());
                else if (player->GetCultureAI().IsResolutionDisfavored(resolution)) vDisfavoredPlayers.push_back(player->GetID());
            }
        }
    }
}

// Linux XP2 RVA 0x280b650
const Manager& Manager::Get() {
    return *static_cast<const Manager*>(GameCore::Cache::Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x280b780
Manager::Manager() {}

// Linux XP2 RVA 0x280b820
void Manager::Uninitialize() {}

// Linux XP2 RVA 0x280b830
void Manager::Reset() {}

// Linux XP2 RVA 0x280b840
void Manager::InitializeCache(bool) {}

// Linux XP2 RVA 0x280b850
void Manager::Fill(Values&, bool) {}

// Linux XP2 RVA 0x280b870
void Manager::Check(const Values&) {
    Values scratch;
}

// Linux XP2 RVA 0x280b890
const Manager::Values& Manager::GetCacheValues() const { return m_kValues; }

// Linux XP2 RVA 0x280ba50
::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0>> Manager::GetPossibleResolutionTargets(
    GameCore::PlayerTypes ePlayer, GameCore::ResolutionTypes eRes) const {
    ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0>> targets;
    GameCore::Congress::Manager::Get().GetPossibleResolutionTargets(ePlayer, eRes, targets);
    return targets;
}

} // namespace GameCore::Cache::Congress
