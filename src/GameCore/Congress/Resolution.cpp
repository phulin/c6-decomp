#include "GameCore/Congress/Resolution.hpp"
#include "AutoVariableString.hpp"
#include "Data/TypedVariantKeyedContainer.inl"
#include "GameCore/Congress/Resolution.inl"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Congress/ResolutionBuildingTarget.hpp"
#include "GameCore/Congress/ResolutionDistrictTarget.hpp"
#include "GameCore/Congress/ResolutionFeatureTarget.hpp"
#include "GameCore/Congress/ResolutionGovernmentTarget.hpp"
#include "GameCore/Congress/ResolutionGovernorTarget.hpp"
#include "GameCore/Congress/ResolutionGreatPersonClassTarget.hpp"
#include "GameCore/Congress/ResolutionGreatWorkObjectTarget.hpp"
#include "GameCore/Congress/ResolutionMinorCivBonusTarget.hpp"
#include "GameCore/Congress/ResolutionPlayerTarget.hpp"
#include "GameCore/Congress/ResolutionPolicyTarget.hpp"
#include "GameCore/Congress/ResolutionProjectTarget.hpp"
#include "GameCore/Congress/ResolutionReligionTarget.hpp"
#include "GameCore/Congress/ResolutionResourceTarget.hpp"
#include "GameCore/Congress/ResolutionTarget.hpp"
#include "GameCore/Congress/ResolutionUnitOperationTarget.hpp"
#include "GameCore/Congress/ResolutionUnitPromotionTarget.hpp"
#include "GameCore/Congress/ResolutionYieldTarget.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/ScriptSystem.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/ResolutionEffect.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.inl"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Congress.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Interfaces/IScriptSystem1.hpp"
#include "GameCore/Lua/Args/Handle.inl"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantVectorAccess.inl"
#include "Data/TypedVariantMap.hpp"
#include "Data/TypedVariantManager.hpp"
#include "Data/TypedVariantVector.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "GameCore/Definition/Resolution.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Phase/Processor.hpp"
#include "Platform/Memory.hpp"
#include "String/BasicT.inl"
#include "Types/StaticArrayIterators.inl"
#include "Types/Vector.inl"

#include <algorithm>
#include <cstring>
#ifdef C6_NATIVE_SCRIPTS
#include "Host/Scripting/WorldCongress.hpp"
#include "au/GameCore/Congress/Resolution.cpp.h"
#endif

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c566d0
void Resolution::Copy(const GameCore::Congress::Resolution & other) {
    eResolution = other.eResolution;
    const auto* selectedOptions = &other.iSelectedOption;
    auto* selectedOptionCopy = &iSelectedOption;
    std::memcpy(selectedOptionCopy, selectedOptions, sizeof(iSelectedOption));
    const auto* playerVotes = &other.iPlayerVotes;
    auto* playerVoteCopy = &iPlayerVotes;
    std::memcpy(playerVoteCopy, playerVotes, sizeof(iPlayerVotes));
    eWinningPlayer = other.eWinningPlayer;
    m_target = other.m_target;
}

} // namespace GameCore::Congress

// Linux XP2 RVA 0x280cdf0
GameCore::PlayerTypes GameCore::Congress::Resolution::GetWinningPlayer() const { return eWinningPlayer; }

namespace GameCore::Congress {

template<class T>
using TargetVector = ::Types::Vector<T, ::Types::LinearAlloc::Default<1, 0>>;

// Linux XP2 RVA 0x2c56520
Resolution::Resolution() {
    eResolution = ResolutionTypes::NO_RESOLUTION;
    for (int& option : iSelectedOption) option = -1;
    for (int& votes : iPlayerVotes) votes = 0;
    eWinningPlayer = PlayerTypes::NO_PLAYER;
}

// Linux XP2 RVA 0x2c565d0
Resolution::Resolution(ResolutionTypes resolution) {
    eResolution = resolution;
    for (int& option : iSelectedOption) option = -1;
    for (int& votes : iPlayerVotes) votes = 0;
    eWinningPlayer = PlayerTypes::NO_PLAYER;
    InitializeTarget(resolution == ResolutionTypes::NO_RESOLUTION ? UINT32_MAX
        : Definitions::GetResolutionDefinitions().At(static_cast<uint>(resolution))->GetTargetKindHash());
}

// Linux XP2 RVA 0x2c55c90
void Resolution::InitializeTarget(uint hash) {
    if (hash == UINT32_MAX) {
        if (eResolution == ResolutionTypes::NO_RESOLUTION) return;
        hash = Definitions::GetResolutionDefinitions().At(static_cast<uint>(eResolution))->GetTargetKindHash();
    }
    const char* const source = "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.cpp";
    switch (hash) {
    case 0x971e421c: m_target.reset(new (Platform::GetMemBlockType(), source, 0xb5, 51, 0) ResolutionPlayerTarget()); break;
    case 0x2999974a: m_target.reset(new (Platform::GetMemBlockType(), source, 0xb8, 51, 0) ResolutionReligionTarget()); break;
    case 0x855d97a5: m_target.reset(new (Platform::GetMemBlockType(), source, 0xbb, 51, 0) ResolutionResourceTarget()); break;
    case 0x3fb57bdb: m_target.reset(new (Platform::GetMemBlockType(), source, 0xbe, 51, 0) ResolutionUnitPromotionTarget()); break;
    case 0x080d3734: m_target.reset(new (Platform::GetMemBlockType(), source, 0xc1, 51, 0) ResolutionDistrictTarget()); break;
    case 0xff7a3d6f: m_target.reset(new (Platform::GetMemBlockType(), source, 0xc4, 51, 0) ResolutionPolicyTarget()); break;
    case 0x5f149060: m_target.reset(new (Platform::GetMemBlockType(), source, 0xc7, 51, 0) ResolutionGovernmentTarget()); break;
    case 0xef09d10b: m_target.reset(new (Platform::GetMemBlockType(), source, 0xca, 51, 0) ResolutionProjectTarget()); break;
    case 0x9ecbb9d8: m_target.reset(new (Platform::GetMemBlockType(), source, 0xcd, 51, 0) ResolutionGreatWorkObjectTarget()); break;
    case 0xa0ac91ec: m_target.reset(new (Platform::GetMemBlockType(), source, 0xd0, 51, 0) ResolutionGreatPersonClassTarget()); break;
    case 0x12739664: m_target.reset(new (Platform::GetMemBlockType(), source, 0xd3, 51, 0) ResolutionMinorCivBonusTarget()); break;
    case 0xa886d6d0: m_target.reset(new (Platform::GetMemBlockType(), source, 0xd6, 51, 0) ResolutionGovernorTarget()); break;
    case 0xb1ee7844: m_target.reset(new (Platform::GetMemBlockType(), source, 0xd9, 51, 0) ResolutionYieldTarget()); break;
    case 0xd8a30267: m_target.reset(new (Platform::GetMemBlockType(), source, 0xdc, 51, 0) ResolutionBuildingTarget()); break;
    case 0xdf6d7483: m_target.reset(new (Platform::GetMemBlockType(), source, 0xdf, 51, 0) ResolutionFeatureTarget()); break;
    case 0x9bccf485: m_target.reset(new (Platform::GetMemBlockType(), source, 0xe2, 51, 0) ResolutionUnitOperationTarget()); break;
    }
}
// Linux XP2 RVA 0x2c58360
void Resolution::Reset(bool forBidding) {
    std::fill(iPlayerVotes.begin(), iPlayerVotes.end(), -static_cast<int>(forBidding));
}

// Linux XP2 RVA 0x2c56cf0
int Resolution::GetPlayerVotes(PlayerTypes voter) const {
    return static_cast<uint>(voter) < 64 ? iPlayerVotes[static_cast<int>(voter)] : 0;
}

// Linux XP2 RVA 0x2c56d10
bool Resolution::SetPlayerVotes(PlayerTypes voter, int votes) {
    if (static_cast<uint>(voter) >= 64) return false;
    iPlayerVotes[static_cast<int>(voter)] = votes < 0 ? 0 : votes;
    return true;
}

// Linux XP2 RVA 0x2c56d40
int Resolution::GetTotalVotes() const {
    unsigned total = 0;
    for (int votes : iPlayerVotes) total += static_cast<unsigned>(votes);
    return static_cast<int>(total);
}

// Linux XP2 RVA 0x280d040
int Resolution::GetSelectedOption(PlayerTypes player) const {
    if (static_cast<uint>(player) >= 64) return -1;
    return iSelectedOption[static_cast<int>(player)];
}

// Linux XP2 RVA 0x2c583c0
bool Resolution::DidPlayerChooseWinningTarget(PlayerTypes player) const {
    if (m_target && static_cast<uint>(player) < 64) {
        ::Types::StaticArray<uint, 64> hashes;
        m_target->GetChosenTargetIndices(hashes);
        return m_target->GetFinalTargetIndex() == hashes[static_cast<int>(player)];
    }
    return false;
}

// Linux XP2 RVA 0x2907860
const char* Resolution::GetResolutionTypeString() const {
    return m_target ? m_target->GetResolutionTypeString() : nullptr;
}

// Linux XP2 RVA 0x2c4f950
String::Basic Resolution::GetTargetTypeString() const {
    return m_target ? m_target->GetTargetTypeString() : String::Basic();
}

// Linux XP2 RVA 0x2c58340
bool Resolution::IsVotingAllowed() const {
    return Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_1);
}

// Linux XP2 RVA 0x2c58350
bool Resolution::IsBiddingAllowed() const {
    return Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_2);
}

// Linux XP2 RVA 0x2c58440
void Resolution::GetResolutionTargetsForUI(PlayerTypes player, TargetVector<String::Basic>& output) const {
    if (static_cast<uint>(player) < 64 && m_target)
        m_target->GetPossibleResolutionTargetStringsForUI(player, output);
}

template<class T>
void Resolution::GetResolutionTargets(PlayerTypes player, PossibleResolutionVector<T>& output) const {
    if (static_cast<uint>(player) >= 64 || !m_target) return;
    C6If(std::is_same<T, String::Basic>(),
        [&](auto id) { m_target->GetPossibleResolutionTargetStrings(player, id(output)); },
        [&](auto id) { id(output) = m_target->GetPossibleResolutionTargetsFor(player, T{}); });
}

template<class T>
void Resolution::SubmitTargetAndOption(PlayerTypes player, const T& target, int option) {
    if (static_cast<uint>(player) < 64) iSelectedOption[static_cast<int>(player)] = option;
    if (m_target) m_target->SubmitTarget(player, target);
}

// Linux XP2 RVA 0x204bb00
template void Resolution::GetResolutionTargets<DistrictTypes>(PlayerTypes, TargetVector<DistrictTypes>&) const;

// Linux XP2 RVA 0x204c170
template void Resolution::GetResolutionTargets<FeatureTypes>(PlayerTypes, TargetVector<FeatureTypes>&) const;

// Linux XP2 RVA 0x204c660
template void Resolution::GetResolutionTargets<GovernmentTypes>(PlayerTypes, TargetVector<GovernmentTypes>&) const;

// Linux XP2 RVA 0x204c9b0
template void Resolution::GetResolutionTargets<GreatPersonClassTypes>(PlayerTypes, TargetVector<GreatPersonClassTypes>&) const;

// Linux XP2 RVA 0x204cf70
template void Resolution::GetResolutionTargets<GreatWorkObjectTypes>(PlayerTypes, TargetVector<GreatWorkObjectTypes>&) const;

// Linux XP2 RVA 0x204d530
template void Resolution::GetResolutionTargets<MinorCivBonusTypes>(PlayerTypes, TargetVector<MinorCivBonusTypes>&) const;

// Linux XP2 RVA 0x204da20
template void Resolution::GetResolutionTargets<PlayerTypes>(PlayerTypes, TargetVector<PlayerTypes>&) const;

// Linux XP2 RVA 0x204df70
template void Resolution::GetResolutionTargets<PolicyTypes>(PlayerTypes, TargetVector<PolicyTypes>&) const;

// Linux XP2 RVA 0x204e2c0
template void Resolution::GetResolutionTargets<ProjectTypes>(PlayerTypes, TargetVector<ProjectTypes>&) const;

// Linux XP2 RVA 0x204e880
template void Resolution::GetResolutionTargets<ReligionTypes>(PlayerTypes, TargetVector<ReligionTypes>&) const;

// Linux XP2 RVA 0x204ee40
template void Resolution::GetResolutionTargets<ResourceTypes>(PlayerTypes, TargetVector<ResourceTypes>&) const;

// Linux XP2 RVA 0x204f400
template void Resolution::GetResolutionTargets<YieldTypes>(PlayerTypes, TargetVector<YieldTypes>&) const;

// Linux XP2 RVA 0x204f9b0
template void Resolution::GetResolutionTargets<UnitPromotionClassTypes>(PlayerTypes, TargetVector<UnitPromotionClassTypes>&) const;

// Linux XP2 RVA 0x204ffe0
template void Resolution::GetResolutionTargets<BuildingTypes>(PlayerTypes, TargetVector<BuildingTypes>&) const;

// Linux XP2 RVA 0x2050560
template void Resolution::GetResolutionTargets<GovernorTypes>(PlayerTypes, TargetVector<GovernorTypes>&) const;

// Linux XP2 RVA 0x2050c90
template void Resolution::GetResolutionTargets<UnitOperationTypes>(PlayerTypes, TargetVector<UnitOperationTypes>&) const;

// Linux XP2 RVA 0x204be50
template void Resolution::SubmitTargetAndOption<DistrictTypes>(PlayerTypes, const DistrictTypes&, int);

// Linux XP2 RVA 0x204c430
template void Resolution::SubmitTargetAndOption<FeatureTypes>(PlayerTypes, const FeatureTypes&, int);

// Linux XP2 RVA 0x204c6b0
template void Resolution::SubmitTargetAndOption<GovernmentTypes>(PlayerTypes, const GovernmentTypes&, int);

// Linux XP2 RVA 0x204cc70
template void Resolution::SubmitTargetAndOption<GreatPersonClassTypes>(PlayerTypes, const GreatPersonClassTypes&, int);

// Linux XP2 RVA 0x204d230
template void Resolution::SubmitTargetAndOption<GreatWorkObjectTypes>(PlayerTypes, const GreatWorkObjectTypes&, int);

// Linux XP2 RVA 0x204d7f0
template void Resolution::SubmitTargetAndOption<MinorCivBonusTypes>(PlayerTypes, const MinorCivBonusTypes&, int);

// Linux XP2 RVA 0x204dd40
template void Resolution::SubmitTargetAndOption<PlayerTypes>(PlayerTypes, const PlayerTypes&, int);

// Linux XP2 RVA 0x204dfc0
template void Resolution::SubmitTargetAndOption<PolicyTypes>(PlayerTypes, const PolicyTypes&, int);

// Linux XP2 RVA 0x204e580
template void Resolution::SubmitTargetAndOption<ProjectTypes>(PlayerTypes, const ProjectTypes&, int);

// Linux XP2 RVA 0x204eb40
template void Resolution::SubmitTargetAndOption<ReligionTypes>(PlayerTypes, const ReligionTypes&, int);

// Linux XP2 RVA 0x204f100
template void Resolution::SubmitTargetAndOption<ResourceTypes>(PlayerTypes, const ResourceTypes&, int);

// Linux XP2 RVA 0x204f6c0
template void Resolution::SubmitTargetAndOption<YieldTypes>(PlayerTypes, const YieldTypes&, int);

// Linux XP2 RVA 0x204fc70
template void Resolution::SubmitTargetAndOption<UnitPromotionClassTypes>(PlayerTypes, const UnitPromotionClassTypes&, int);

// Linux XP2 RVA 0x2050260
template void Resolution::SubmitTargetAndOption<BuildingTypes>(PlayerTypes, const BuildingTypes&, int);

// Linux XP2 RVA 0x2050820
template void Resolution::SubmitTargetAndOption<GovernorTypes>(PlayerTypes, const GovernorTypes&, int);

// Linux XP2 RVA 0x2050f50
template void Resolution::SubmitTargetAndOption<UnitOperationTypes>(PlayerTypes, const UnitOperationTypes&, int);

// Linux XP2 RVA 0x2c58420
template void Resolution::GetResolutionTargets<String::Basic>(PlayerTypes, TargetVector<String::Basic>&) const;

// Linux XP2 RVA 0x2c56970
void Resolution::FindResolutionOptions() {
    if (m_target) m_target->FindResolutionOptions();

    const GameCore::Definition::Resolution* const& resDef =
        Definitions::GetResolutionDefinitions().At(static_cast<uint>(eResolution));
    if (!resDef->GetValidationLua()) return;

    for (const PlayerTypes& aliveId : Player::Manager::GetInstance().GetAliveMajorIDs()) {
        Data::TypedVariantMap map;
        unsigned int key = map.GetManager()->RegisterKey("ResolutionOptions");
        Data::TypedVariant kVariant;
        Data::TypedVariantVector* values = map.GetManager()->CreateVariantVector(kVariant);
        map.SetVariant(key, std::move(kVariant));
        values->BeginChanges();

        ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0>> targetHashes;
        m_target->GetPossibleResolutionTargetHashesFor(aliveId, targetHashes);
        for (const unsigned int& hash : targetHashes) values->AddVariant(hash);
        values->EndChanges();

#ifdef C6_NATIVE_SCRIPTS
        // The C++ WorldCongress.lua in place of CallProcessor. As there, a
        // handler that leaves the options unchanged still stores them.
        auto* script = Host::Scripting::WorldCongress::Get();
        const char* szLua = resDef->GetValidationLua();
        if (script && Host::Scripting::WorldCongress::Script::Handles(szLua)) {
            const Host::Scripting::WorldCongress::Hashes input(targetHashes.begin(), targetHashes.end());
            const auto result = script->Call(szLua, static_cast<int>(aliveId), input);
            targetHashes.clear();
            for (unsigned int hash : result ? *result : input) targetHashes.push_back(hash);
            m_target->SetPossibleResolutionTargetsByHashFor(aliveId, targetHashes);
        }
#else
        GameCore::Interfaces::IScriptSystem1* scriptSystem = Context::Globals::GetScriptSystem();
        GameCore::Lua::Args::Handle args;
        const char* szResolutionType = resDef->GetResolutionType();
        args->Push(szResolutionType, std::strlen(szResolutionType));
        args->Push(static_cast<int>(aliveId));
        const char* szLua = resDef->GetValidationLua();
        if (GameCore::Lua::Utility::CallProcessor(scriptSystem, szLua, args.get(), map)) {
            targetHashes.clear();
            const Data::TypedVariant* pValuesVariant = map.FindVariant(key);
            if (pValuesVariant) {
                const Data::TypedVariantMap* pValuesVector = *pValuesVariant;
                if (pValuesVector) {
                    for (const auto& value : *pValuesVector) {
                        uint32_t hash = value.second;
                        targetHashes.push_back(hash);
                    }
                }
            }
            m_target->SetPossibleResolutionTargetsByHashFor(aliveId, targetHashes);
        }
#endif
    }
}

// Linux XP2 RVA 0x2c56d90
PlayerTypes Resolution::CalculateWinningPlayer() {
    eWinningPlayer = PlayerTypes::NO_PLAYER;

    for (PlayerTypes ePlayer : Player::Manager::GetInstance().GetAliveMajorIDs()) {
        if (iPlayerVotes[static_cast<size_t>(ePlayer)] != 0) continue;
        iPlayerVotes[static_cast<size_t>(ePlayer)] = 1;
        iSelectedOption[static_cast<size_t>(ePlayer)] = 1;
        m_target->SetPlayerChoiceToDefault(ePlayer);
    }

    TargetVector<PlayerTypes> option1Players;
    TargetVector<PlayerTypes> option2Players;
    int twoOptions[2] = {0, 0};
    int fi = 0;
    for (int iChoice : iSelectedOption) {
        if (iChoice == 1 || iChoice == 2) {
            twoOptions[iChoice - 1] += iPlayerVotes[static_cast<size_t>(fi)];
            if (iChoice == 1) option1Players.push_back(static_cast<PlayerTypes>(fi));
            else option2Players.push_back(static_cast<PlayerTypes>(fi));
        }
        ++fi;
    }

    ::Types::StaticArray<uint, 64> targetIndices;
    int iCollectionSize;
    iCollectionSize = m_target->GetChosenTargetIndices(targetIndices);
    TargetVector<int> vCollectionVotesOption1;
    vCollectionVotesOption1.resize(iCollectionSize, 0);
    TargetVector<int> vCollectionVotesOption2;
    vCollectionVotesOption2.resize(iCollectionSize, 0);
    for (PlayerTypes ePlayer : option1Players) {
        vCollectionVotesOption1[targetIndices[static_cast<size_t>(ePlayer)]] +=
            iPlayerVotes[static_cast<size_t>(ePlayer)];
    }
    for (PlayerTypes ePlayer : option2Players) {
        vCollectionVotesOption2[targetIndices[static_cast<size_t>(ePlayer)]] +=
            iPlayerVotes[static_cast<size_t>(ePlayer)];
    }

    int maxVotesOption1 = *std::max_element(vCollectionVotesOption1.begin(), vCollectionVotesOption1.end());
    int maxVotesOption2 = *std::max_element(vCollectionVotesOption2.begin(), vCollectionVotesOption2.end());
    TargetVector<uint> winningTargetsOption1;
    TargetVector<uint> winningTargetsOption2;
    for (uint iTarget = 0; iTarget < vCollectionVotesOption1.size(); ++iTarget) {
        if (vCollectionVotesOption1[iTarget] == maxVotesOption1) winningTargetsOption1.push_back(iTarget);
    }
    for (uint iTarget = 0; iTarget < vCollectionVotesOption2.size(); ++iTarget) {
        if (vCollectionVotesOption2[iTarget] == maxVotesOption2) winningTargetsOption2.push_back(iTarget);
    }

    int trueWinnerOption1 = -1;
    int trueWinnerOption2 = -1;
    if (winningTargetsOption1.size() == 1 && maxVotesOption1 != 0)
        trueWinnerOption1 = static_cast<int>(winningTargetsOption1[0]);
    if (winningTargetsOption2.size() == 1 && maxVotesOption2 != 0)
        trueWinnerOption2 = static_cast<int>(winningTargetsOption2[0]);

    if (maxVotesOption1 != 0 && trueWinnerOption1 == -1) {
        TargetVector<uint> vWinnerTemp;
        TargetVector<TargetVector<PlayerTypes>> votingPlayers;
        votingPlayers.resize(static_cast<size_t>(iCollectionSize));
        for (PlayerTypes ePlayer : option1Players) {
            votingPlayers[targetIndices[static_cast<size_t>(ePlayer)]].push_back(ePlayer);
        }
        TargetVector<int> vPlayerSpentFavor;
        vPlayerSpentFavor.resize(iCollectionSize, 0);
        TargetVector<int> vPlayerTotalFavor;
        vPlayerTotalFavor.resize(iCollectionSize, 0);
        for (uint winningTarget : winningTargetsOption1) {
            for (PlayerTypes ePlayer : votingPlayers[winningTarget]) {
                int iThisPlayerVote = iPlayerVotes[static_cast<size_t>(ePlayer)];
                vPlayerSpentFavor[winningTarget] +=
                    Rules::Economic::Get().GetFavorCostOfVotes(iThisPlayerVote);
                vPlayerTotalFavor[winningTarget] += vPlayerSpentFavor[winningTarget] +
                    Player::Congress::Get(ePlayer).GetDiplomaticFavor();
            }
        }
        TargetVector<float> vPlayerFavorPercentages;
        vPlayerFavorPercentages.resize(iCollectionSize, 0.0f);
        float winningPercent;
        for (uint winningTarget : winningTargetsOption1) {
            if (vPlayerTotalFavor[winningTarget] != 0) {
                winningPercent = static_cast<float>(vPlayerSpentFavor[winningTarget]) /
                    static_cast<float>(vPlayerTotalFavor[winningTarget]);
            } else {
                winningPercent = 0.0f;
            }
            vPlayerFavorPercentages[winningTarget] = winningPercent;
        }
        vWinnerTemp.clear();
        winningPercent = *std::max_element(vPlayerFavorPercentages.begin(), vPlayerFavorPercentages.end());
        for (uint winningTarget : winningTargetsOption1) {
            if (vPlayerFavorPercentages[winningTarget] == winningPercent)
                vWinnerTemp.push_back(winningTarget);
            else
                vPlayerSpentFavor[winningTarget] = 0;
        }
        winningTargetsOption1 = vWinnerTemp;
        if (winningTargetsOption1.size() >= 2) {
            vWinnerTemp.clear();
            int highestFavor = *std::max_element(vPlayerSpentFavor.begin(), vPlayerSpentFavor.end());
            for (uint winningTarget : winningTargetsOption1) {
                if (vPlayerSpentFavor[winningTarget] == highestFavor) vWinnerTemp.push_back(winningTarget);
            }
            winningTargetsOption1 = vWinnerTemp;
        }
        if (winningTargetsOption1.size() >= 2) {
            vWinnerTemp.clear();
            TargetVector<int> vSpecialTotalFavor;
            for (uint winningTarget : winningTargetsOption1)
                vSpecialTotalFavor.push_back(vPlayerTotalFavor[winningTarget]);
            int lowestFavor = *std::min_element(vSpecialTotalFavor.begin(), vSpecialTotalFavor.end());
            for (uint winningTarget : winningTargetsOption1) {
                if (vPlayerTotalFavor[winningTarget] == lowestFavor) vWinnerTemp.push_back(winningTarget);
            }
            winningTargetsOption1 = vWinnerTemp;
        }
        trueWinnerOption1 = static_cast<int>(winningTargetsOption1[0]);
    }

    if (maxVotesOption2 != 0 && trueWinnerOption2 == -1) {
        TargetVector<uint> vWinnerTemp;
        TargetVector<TargetVector<PlayerTypes>> votingPlayers;
        votingPlayers.resize(static_cast<size_t>(iCollectionSize));
        for (PlayerTypes ePlayer : option1Players) {
            votingPlayers[targetIndices[static_cast<size_t>(ePlayer)]].push_back(ePlayer);
        }
        TargetVector<int> vPlayerSpentFavor;
        vPlayerSpentFavor.resize(iCollectionSize, 0);
        TargetVector<int> vPlayerTotalFavor;
        vPlayerTotalFavor.resize(iCollectionSize, 0);
        for (uint winningTarget : winningTargetsOption2) {
            for (PlayerTypes ePlayer : votingPlayers[winningTarget]) {
                int iThisPlayerVote = iPlayerVotes[static_cast<size_t>(ePlayer)];
                vPlayerSpentFavor[winningTarget] +=
                    Rules::Economic::Get().GetFavorCostOfVotes(iThisPlayerVote);
                vPlayerTotalFavor[winningTarget] += vPlayerSpentFavor[winningTarget] +
                    Player::Congress::Get(ePlayer).GetDiplomaticFavor();
            }
        }
        TargetVector<float> vPlayerFavorPercentages;
        vPlayerFavorPercentages.resize(iCollectionSize, 0.0f);
        float winningPercent;
        for (uint winningTarget : winningTargetsOption2) {
            if (vPlayerTotalFavor[winningTarget] != 0) {
                winningPercent = static_cast<float>(vPlayerSpentFavor[winningTarget]) /
                    static_cast<float>(vPlayerTotalFavor[winningTarget]);
            } else {
                winningPercent = 0.0f;
            }
            vPlayerFavorPercentages[winningTarget] = winningPercent;
        }
        vWinnerTemp.clear();
        winningPercent = *std::max_element(vPlayerFavorPercentages.begin(), vPlayerFavorPercentages.end());
        for (uint winningTarget : winningTargetsOption2) {
            if (vPlayerFavorPercentages[winningTarget] == winningPercent)
                vWinnerTemp.push_back(winningTarget);
            else
                vPlayerSpentFavor[winningTarget] = 0;
        }
        winningTargetsOption2 = vWinnerTemp;
        if (winningTargetsOption2.size() >= 2) {
            vWinnerTemp.clear();
            int highestFavor = *std::max_element(vPlayerSpentFavor.begin(), vPlayerSpentFavor.end());
            for (uint winningTarget : winningTargetsOption2) {
                if (vPlayerSpentFavor[winningTarget] == highestFavor) vWinnerTemp.push_back(winningTarget);
            }
            winningTargetsOption2 = vWinnerTemp;
        }
        if (winningTargetsOption2.size() >= 2) {
            vWinnerTemp.clear();
            TargetVector<int> vSpecialTotalFavor;
            for (uint winningTarget : winningTargetsOption2)
                vSpecialTotalFavor.push_back(vPlayerTotalFavor[winningTarget]);
            int lowestFavor = *std::min_element(vSpecialTotalFavor.begin(), vSpecialTotalFavor.end());
            for (uint winningTarget : winningTargetsOption2) {
                if (vPlayerTotalFavor[winningTarget] == lowestFavor) vWinnerTemp.push_back(winningTarget);
            }
            winningTargetsOption2 = vWinnerTemp;
        }
        trueWinnerOption2 = static_cast<int>(winningTargetsOption2[0]);
    }

    if (twoOptions[0] == twoOptions[1]) {
        if (maxVotesOption1 > maxVotesOption2) {
            eWinningPlayer = option1Players[0];
            m_target->SetFinalTarget(static_cast<uint>(trueWinnerOption1));
        } else if (maxVotesOption2 > maxVotesOption1) {
            eWinningPlayer = option2Players[0];
            m_target->SetFinalTarget(static_cast<uint>(trueWinnerOption2));
        } else if (option1Players[0] < option2Players[0]) {
            eWinningPlayer = option1Players[0];
            m_target->SetFinalTarget(static_cast<uint>(trueWinnerOption1));
        } else {
            eWinningPlayer = option2Players[0];
            m_target->SetFinalTarget(static_cast<uint>(trueWinnerOption2));
        }
    } else if (twoOptions[0] > twoOptions[1]) {
        eWinningPlayer = option1Players[0];
        m_target->SetFinalTarget(static_cast<uint>(trueWinnerOption1));
    } else {
        eWinningPlayer = option2Players[0];
        m_target->SetFinalTarget(static_cast<uint>(trueWinnerOption2));
    }

    GameCore::Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(0xab763662);
    if (log && log->IsEnabled()) {
        log->Message("%d, RESOLUTION DECIDED, %s, , %d, %d",
            Game::GetInstance().GetCurrentGameTurn(),
            Definitions::GetResolutionDefinitions().At(static_cast<uint>(eResolution))->GetResolutionType(),
            GetSelectedOption(), m_target->GetFinalTargetIndex());
    }
    return eWinningPlayer;
}

} // namespace GameCore::Congress

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c56780
void Resolution::LogVotes(Interfaces::ILogFile1* log, PlayerTypes player, int votes) {
    if (log && log->IsEnabled())
        log->Message("%d, VOTES, %s, %d, %d", Game::GetInstance().GetCurrentGameTurn(),
                     Definitions::GetResolutionDefinitions().At(uint(eResolution))->GetResolutionType(), player, votes);
}

// Linux XP2 RVA 0x2c568c0
void Resolution::LogOptionsChosen(PlayerTypes player, int option, int target) {
    auto* log = Context::Globals::GetLogging()->GetLogFile(0xab763662u);
    if (log && log->IsEnabled())
        log->Message("%d, OPTIONS, %s, %d, %d, %d", Game::GetInstance().GetCurrentGameTurn(),
                     Definitions::GetResolutionDefinitions().At(uint(eResolution))->GetResolutionType(), player, option,
                     target);
}

} // namespace GameCore::Congress

// Linux XP2 RVA 0x2c49c60
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Congress::Resolution & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("Congress Resolution");
    return saveTo;
}
