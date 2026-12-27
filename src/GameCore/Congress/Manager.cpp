#include "GameCore/Definition/AiScoutUse.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/UnitOperation.hpp"
#include "GameCore/Congress/Policy.inl"
#include "c6elems.hpp"
#include "GameCore/Congress/Resolution.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "Data/TypedVariantVectorAccess.inl"
#include "String/BasicT.inl"
#include "FAutoVariableArithmetic.inl"
#include "GameCore/Context/Parameters.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoArchiveClassContainer.inl"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Congress/Discussion.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Types/Functions.hpp"
#include "Types/Vector.inl"
#include <algorithm>
#include <EASTL/algorithm.h>
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Logging.inl"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Context/ScriptSystem.inl"
#include "GameAttribute.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Definition/Discussion.inl"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Definition/EmergencyAlliance_XP2.hpp"
#include "GameCore/Definition/Era.inl"
#include "GameCore/Definition/Resolution.inl"
#include "GameCore/Definition/ResolutionEras.inl"
#include "GameCore/Definition/ResolutionEffect.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Emergency/Instance.inl"
#include "GameCore/Emergency/InstanceState.inl"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/GlobalParameters.inl"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/GameSpeed_ScalingTypes.hpp"
#include "GameCore/Lua/Args/Handle.inl"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Phase/Processor.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Congress.inl"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Rules/Diplomacy/Functions.hpp"
#include "GameCore/Rules/Diplomacy/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "AutoVariable/Functions.hpp"
#include "AutoVariableString.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantMap.hpp"
#include "Data/TypedVariantManager.hpp"
#include "Data/TypedVariantKeyedContainer.inl"
#include "Data/TypedVariantVector.hpp"
#include "GameCore/Game/Signals.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/ArgumentDefinition.hpp"
#include "GameEffects/ArgumentList.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/AttachModifierResult.hpp"
#include "GameEffects/ModifierSystem.hpp"
#include "String/Functions.hpp"
#include "fastdelegate/MakeDelegate.inl"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "GameCore/Utilities/WeightedVector.inl"
#ifdef C6_NATIVE_SCRIPTS
#include "Host/Scripting/WorldCongress.hpp"
#include "GameCore/Definition/AiScoutUse.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/UnitOperation.hpp"
#include "au/GameCore/Congress/Manager.cpp.h"
#endif

// The argument allocator is instantiated with ArgumentDefinition in GameEffects (0x2440250).
extern template void GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::construct<
    GameEffects::ArgumentDefinition, const char*, const char*>(
        GameEffects::ArgumentDefinition*, const char*&&, const char*&&);

// The favor read at 0x2c4dad2 needs no cleanup in SubmitDiscussionDecision.
template const int& FAutoVariable<int, GameCore::Player::Congress>::get() const;

namespace GameCore::Congress {

template<class T>
using TargetVector = ::Types::Vector<T, ::Types::LinearAlloc::Default<1, 0>>;

// Linux XP2 RVA 0x2c49cc0
const Manager& Manager::Get() {
    return *static_cast<const Manager*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2c49ce0
Manager& Manager::Edit() {
    return *static_cast<Manager*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2c49d00
void Manager::RegisterComponent(const char* name, Game::CreateComponentFunc factory) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(name, factory);
    ms_uiComponentID = Utilities::MakeHash(name);
}

// Linux XP2 RVA 0x2c49d80
Manager* Manager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/World_Congress.cpp",
        0xcd, 0x33, 0) Manager();
}

// Linux XP2 RVA 0x2c4a330
void Manager::Initialize(Game::IInstance* parent) {
    m_pkParent = parent;
    if (!parent) return;
    m_OnPlayerTurnStart = EditParent()->GetSignals().OnPlayerNewTurnPhaseStarted.Subscribe(
        [this](Player::Instance* player) { OnPlayerTurnStarted(player->GetID()); });
    m_OnNewPhaseStarted = EditParent()->GetSignals().OnTurnPhaseStarted.Subscribe(
        [this](int previous, int) { OnNewPhaseStarted(previous); });
    m_OnPhaseEnded = EditParent()->GetSignals().OnTurnPhaseEnded.Subscribe(
        [this](int) { OnPhaseEnded(); });
    m_Resolutions.edit().clear();
    m_Discussions.edit().clear();
    m_ResolutionsForInjection.edit().clear();
    m_LastResolutionsOfTypes.edit().Reset();
}

// Linux XP2 RVA 0x2c4a520
Game::Instance* Manager::EditParent() { return static_cast<Game::Instance*>(m_pkParent); }

// Linux XP2 RVA 0x2c4a590
void Manager::Uninitialize() {
    m_OnPlayerTurnStart.Unsubscribe();
    m_OnNewPhaseStarted.Unsubscribe();
    m_OnPhaseEnded.Unsubscribe();
}

// Linux XP2 RVA 0x2c4a5c0
void Manager::Reset() {
    auto* parent = m_pkParent;
    Uninitialize();
    Initialize(parent);
}

// Linux XP2 RVA 0x2c4a5f0
const Game::Instance* Manager::GetParent() const { return static_cast<const Game::Instance*>(m_pkParent); }





// Linux XP2 RVA 0x2c4b460
void Manager::OnNewPhaseStarted(int iPreviousPhase) {
    Player::Manager::GetInstance();
    if (!Player::Manager::HasInstance()) return;
    if (Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_1)) {
        m_iLastNormalSession.edit() = GetParent()->GetCurrentGameTurn();
        EditParent()->GetSignals().OnWorldCongressNormalStageThisPhase.Dispatch(*this);

        const auto& pResDefs = Definitions::GetResolutionDefinitions();
        ::Types::Vector<ResolutionTypes, ::Types::LinearAlloc::Default<1, 0>> v_OldResolutions;
        for (const auto& oldRes : m_Resolutions.get()) {
            v_OldResolutions.push_back(oldRes.GetResolutionType());
            m_LastResolutionsOfTypes.edit()[static_cast<int>(oldRes.GetResolutionType())].Copy(oldRes);
        }
        m_Resolutions.edit().clear();

        Context::Globals::GetScriptSystem();
        std::vector<bool> allowed_resolutions;
        allowed_resolutions.resize(pResDefs.size(), true);
#ifdef C6_NATIVE_SCRIPTS
        // The C++ WorldCongress.lua in place of CallProcessor. A loaded
        // script always replaces the mask, with the era-eligible list itself
        // when its handler leaves the list unchanged.
        {
            Host::Scripting::WorldCongress::Hashes values;
            for (const auto& resolution : pResDefs) {
                EraTypes currentEra = Game::Eras::Get().GetCurrentEra();
                const auto* const& currentEraDef = Definitions::GetEraDefinitions().Find(static_cast<uint>(currentEra));
                if (resolution->GetEarliestEra()) {
                    const auto* const& earlyEraDef = Definitions::GetEraDefinitions().Find(resolution->GetEarliestEraHash());
                    if (earlyEraDef && earlyEraDef->GetChronologyIndex() > currentEraDef->GetChronologyIndex()) continue;
                }
                if (resolution->GetLatestEra()) {
                    const auto* const& earlyEraDef = Definitions::GetEraDefinitions().Find(resolution->GetLatestEraHash());
                    if (earlyEraDef && earlyEraDef->GetChronologyIndex() < currentEraDef->GetChronologyIndex()) continue;
                }
                values.push_back(resolution->GetTypeHash());
            }
            if (auto* script = Host::Scripting::WorldCongress::Get()) {
                const auto result = script->CanUseResolutions(values);
                allowed_resolutions.assign(pResDefs.size(), false);
                for (unsigned int hash : result ? *result : values) {
                    const auto* def = pResDefs.Find(hash);
                    if (def) allowed_resolutions[def->GetCollectionIndex()] = true;
                }
            }
        }
#else
        {
            Data::TypedVariantMap map;
            unsigned int key = map.GetManager()->RegisterKey("Resolutions");
            Data::TypedVariant kVariant;
            Data::TypedVariantVector* values = map.GetManager()->CreateVariantVector(kVariant);
            map.SetVariant(key, std::move(kVariant));
            values->BeginChanges();
            for (const auto& resolution : pResDefs) {
                EraTypes currentEra = Game::Eras::Get().GetCurrentEra();
                const auto* const& currentEraDef = Definitions::GetEraDefinitions().Find(static_cast<uint>(currentEra));
                if (resolution->GetEarliestEra()) {
                    const auto* const& earlyEraDef = Definitions::GetEraDefinitions().Find(resolution->GetEarliestEraHash());
                    if (earlyEraDef && earlyEraDef->GetChronologyIndex() > currentEraDef->GetChronologyIndex()) continue;
                }
                if (resolution->GetLatestEra()) {
                    const auto* const& earlyEraDef = Definitions::GetEraDefinitions().Find(resolution->GetLatestEraHash());
                    if (earlyEraDef && earlyEraDef->GetChronologyIndex() < currentEraDef->GetChronologyIndex()) continue;
                }
                values->AddVariant(resolution->GetTypeHash());
            }
            values->EndChanges();
            auto* scriptSystem = Context::Globals::GetScriptSystem();
            GameCore::Lua::Args::Handle args;
            const char* szLua = "CanUseResolutions";
            if (GameCore::Lua::Utility::CallProcessor(scriptSystem, szLua, args.get(), map)) {
                allowed_resolutions.assign(pResDefs.size(), false);
                const Data::TypedVariant* pValuesVariant = map.FindVariant(key);
                if (pValuesVariant) {
                    const Data::TypedVariantMap* pValuesVector = *pValuesVariant;
                    if (pValuesVector) {
                        for (const auto& value : *pValuesVector) {
                            uint32_t hash = value.second;
                            const auto* def = pResDefs.Find(hash);
                            if (def) allowed_resolutions[def->GetCollectionIndex()] = true;
                        }
                    }
                }
            }
        }
#endif

        Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
            Context::Globals::GetGame(), &Game::Instance::GetRandNum);
        Utilities::WeightedVector<ResolutionTypes, 1> resolutions;
        Utilities::WeightedVector<ResolutionTypes, 1> resolutionsForInjection;
        for (const auto& singleDef : pResDefs) {
            if (!allowed_resolutions[singleDef->GetCollectionIndex()]) continue;
            if (singleDef->IsInjectionOnly())
                resolutionsForInjection.push_back(static_cast<ResolutionTypes>(singleDef->GetCollectionIndex()), 1);
            else
                resolutions.push_back(static_cast<ResolutionTypes>(singleDef->GetCollectionIndex()), 1);
        }

        int count = resolutions.size() > 2 ? 2 : resolutions.size();
        int bigCount = count + 1 < resolutions.size() ? count + 1 : resolutions.size();
        ::Types::Vector<ResolutionTypes, ::Types::LinearAlloc::Default<1, 0>> newPossibleResolutions;
        for (int i = 0; i < bigCount; ++i)
            newPossibleResolutions.push_back(resolutions.RemoveAtRandom(&fcn, "World Congress Resolutions"));

        if (static_cast<int>(newPossibleResolutions.size()) > count) {
            int ji = 0;
            for (ResolutionTypes outputRes : newPossibleResolutions) {
                if (ji == 0) {
                    bool isRepeat = false;
                    for (ResolutionTypes repeatRes : v_OldResolutions) {
                        if (repeatRes == outputRes) {
                            isRepeat = true;
                            break;
                        }
                    }
                    if (isRepeat) {
                        ++ji;
                        continue;
                    }
                }
                if (static_cast<int>(m_Resolutions.get().size()) < count) {
                    Resolution newRes(outputRes);
                    newRes.Reset(false);
                    m_Resolutions.edit().push_back(newRes);
                }
                ++ji;
            }
        } else {
            for (ResolutionTypes outputRes : newPossibleResolutions) {
                Resolution newRes(outputRes);
                newRes.Reset(false);
                m_Resolutions.edit().push_back(newRes);
            }
        }

        if (resolutionsForInjection.size() > 0) {
            const auto eDiscussion = resolutionsForInjection.RemoveAtRandom(&fcn, "World Congress Resolutions");
            Resolution newRes(eDiscussion);
            newRes.Reset(false);
            m_Resolutions.edit().push_back(newRes);
        }

        TargetVector<Discussion> vDiscussionCopy(m_Discussions.get());
        m_Discussions.edit().clear();
        for (auto hDiscussion : vDiscussionCopy) {
            const auto* pEmergency = DiscussionToEmergency(hDiscussion);
            if (pEmergency && !pEmergency->IsExpired() && !pEmergency->IsComplete() &&
                pEmergency->GetTarget() != PlayerTypes::NO_PLAYER && hDiscussion.ePassed != 0)
                m_Discussions.edit().push_back(hDiscussion);
        }
        FindDiscussionInjections();
        FindResolutionOptions();
        StoreFavorEnteringCongress();
        EditParent()->GetSignals().OnWorldCongressReadyForStage1.Dispatch(*this);
    } else if (Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_2)) {
        m_iLastSpecialSession.edit() = GetParent()->GetCurrentGameTurn();
        EditParent()->GetSignals().OnWorldCongressSpecialStageThisPhase.Dispatch(*this);
        Reporting::Event::Send(0x3b75bad7);
        {
            TargetVector<Discussion> vDiscussionCopy;
            vDiscussionCopy = m_Discussions.get();
            m_Discussions.edit().clear();
            m_Discussions.edit().reserve(vDiscussionCopy.size());
            for (auto& nDiscussion : vDiscussionCopy) {
                bool duplicated = false;
                for (auto item : m_Discussions.get()) {
                    if (item.GetTarget() == nDiscussion.GetTarget() &&
                        item.eDiscussionPoint == nDiscussion.eDiscussionPoint) {
                        duplicated = true;
                        break;
                    }
                }
                if (!duplicated) m_Discussions.edit().push_back(nDiscussion);
            }
            m_Discussions.edit() = TargetVector<Discussion>(m_Discussions.edit());
        }
        for (const auto& hDiscussion : m_Discussions.get()) {
            const auto* pEmergency = DiscussionToEmergency(hDiscussion);
            if (pEmergency && pEmergency->GetEndingTurn() == -1 && !pEmergency->IsExpired())
                Emergency::Manager::Edit().PrepareEmergencyForCongress(pEmergency->GetTarget(), pEmergency->GetType());
        }
        StoreFavorEnteringCongress();
        EditParent()->GetSignals().OnWorldCongressReadyForStage2.Dispatch(*this);
    } else if (iPreviousPhase == static_cast<int>(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_2) ||
               iPreviousPhase == static_cast<int>(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_1)) {
        Reporting::Event::Send(0x6ed99ee8);
        for (auto ePlayer : Player::Manager::GetInstance().GetAliveMajorIDs())
            Reporting::Notification::Send(ePlayer, Reporting::Notification::Type(0x5c859e1));
    }
}

template<class T>
void Manager::GetPossibleResolutionTargets(PlayerTypes player, ResolutionTypes type, TargetVector<T>& output) const {
    const auto id = Types::GetIndex(type);
    const auto& entries = m_Resolutions.get();
    const auto it = std::find_if(entries.begin(), entries.end(),
        [id](const Resolution& entry) { return entry.GetResolutionType() == id; });
    if (it != entries.end() && it) it->GetResolutionTargets(player, output);
}

template<class T>
void Manager::GetPossibleResolutionTargetsForUI(PlayerTypes player, ResolutionTypes type, TargetVector<T>& output) const {
    const auto id = Types::GetIndex(type);
    const auto& entries = m_Resolutions.get();
    const auto it = std::find_if(entries.begin(), entries.end(),
        [id](const Resolution& entry) { return entry.GetResolutionType() == id; });
    if (it != entries.end() && it) it->GetResolutionTargetsForUI(player, output);
}

template<class T>
bool Manager::SubmitResolutionDecision(PlayerTypes player, ResolutionTypes type, const T& choice, int option) {
    const auto id = Types::GetIndex(type);
    const auto begin = m_Resolutions.edit().begin();
    const auto end = m_Resolutions.edit().end();
    const auto it = std::find_if(begin, end,
        [id](const Resolution& entry) { return entry.GetResolutionType() == id; });
    if (it == m_Resolutions.edit().end() || !it || choice < T{}) return false;
    const auto& target = choice;
    it->SubmitTargetAndOption(player, target, option);
    it->LogOptionsChosen(player, option, static_cast<int>(target));
    return true;
}

template<class T>
bool Manager::SubmitResolutionDecisionFromUi(PlayerTypes player, ResolutionTypes type, const T& choice, int option) {
    const auto id = Types::GetIndex(type);
    const auto begin = m_Resolutions.edit().begin();
    const auto end = m_Resolutions.edit().end();
    const auto it = std::find_if(begin, end,
        [id](const Resolution& entry) { return entry.GetResolutionType() == id; });
    Resolution* actualResolution = it == m_Resolutions.edit().end() ? nullptr : it;
    if (actualResolution && choice >= T{}) {
        TargetVector<T> possibleTargets;
        actualResolution->GetResolutionTargets(player, possibleTargets);
        if (choice < static_cast<T>(possibleTargets.size())) {
            const T actualTarget = possibleTargets[static_cast<std::underlying_type_t<T>>(choice)];
            actualResolution->SubmitTargetAndOption(player, actualTarget, option);
            actualResolution->LogOptionsChosen(player, option, static_cast<int>(actualTarget));
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x204b880
template void Manager::GetPossibleResolutionTargets<DistrictTypes>(PlayerTypes, ResolutionTypes, TargetVector<DistrictTypes>&) const;

// Linux XP2 RVA 0x204bf20
template void Manager::GetPossibleResolutionTargets<FeatureTypes>(PlayerTypes, ResolutionTypes, TargetVector<FeatureTypes>&) const;

// Linux XP2 RVA 0x204c4b0
template void Manager::GetPossibleResolutionTargets<GovernmentTypes>(PlayerTypes, ResolutionTypes, TargetVector<GovernmentTypes>&) const;

// Linux XP2 RVA 0x204c760
template void Manager::GetPossibleResolutionTargets<GreatPersonClassTypes>(PlayerTypes, ResolutionTypes, TargetVector<GreatPersonClassTypes>&) const;

// Linux XP2 RVA 0x204cd20
template void Manager::GetPossibleResolutionTargets<GreatWorkObjectTypes>(PlayerTypes, ResolutionTypes, TargetVector<GreatWorkObjectTypes>&) const;

// Linux XP2 RVA 0x204d2e0
template void Manager::GetPossibleResolutionTargets<MinorCivBonusTypes>(PlayerTypes, ResolutionTypes, TargetVector<MinorCivBonusTypes>&) const;

// Linux XP2 RVA 0x204d870
template void Manager::GetPossibleResolutionTargets<PlayerTypes>(PlayerTypes, ResolutionTypes, TargetVector<PlayerTypes>&) const;

// Linux XP2 RVA 0x204ddc0
template void Manager::GetPossibleResolutionTargets<PolicyTypes>(PlayerTypes, ResolutionTypes, TargetVector<PolicyTypes>&) const;

// Linux XP2 RVA 0x204e070
template void Manager::GetPossibleResolutionTargets<ProjectTypes>(PlayerTypes, ResolutionTypes, TargetVector<ProjectTypes>&) const;

// Linux XP2 RVA 0x204e630
template void Manager::GetPossibleResolutionTargets<ReligionTypes>(PlayerTypes, ResolutionTypes, TargetVector<ReligionTypes>&) const;

// Linux XP2 RVA 0x204ebf0
template void Manager::GetPossibleResolutionTargets<ResourceTypes>(PlayerTypes, ResolutionTypes, TargetVector<ResourceTypes>&) const;

// Linux XP2 RVA 0x204f1b0
template void Manager::GetPossibleResolutionTargets<YieldTypes>(PlayerTypes, ResolutionTypes, TargetVector<YieldTypes>&) const;

// Linux XP2 RVA 0x204f770
template void Manager::GetPossibleResolutionTargets<UnitPromotionClassTypes>(PlayerTypes, ResolutionTypes, TargetVector<UnitPromotionClassTypes>&) const;

// Linux XP2 RVA 0x204fe50
template void Manager::GetPossibleResolutionTargets<BuildingTypes>(PlayerTypes, ResolutionTypes, TargetVector<BuildingTypes>&) const;

// Linux XP2 RVA 0x2050310
template void Manager::GetPossibleResolutionTargets<GovernorTypes>(PlayerTypes, ResolutionTypes, TargetVector<GovernorTypes>&) const;

// Linux XP2 RVA 0x20508d0
template void Manager::GetPossibleResolutionTargets<UnitOperationTypes>(PlayerTypes, ResolutionTypes, TargetVector<UnitOperationTypes>&) const;

// Linux XP2 RVA 0x204b950
template bool Manager::SubmitResolutionDecision<DistrictTypes>(PlayerTypes, ResolutionTypes, const DistrictTypes&, int);

// Linux XP2 RVA 0x204bff0
template bool Manager::SubmitResolutionDecision<FeatureTypes>(PlayerTypes, ResolutionTypes, const FeatureTypes&, int);

// Linux XP2 RVA 0x204c580
template bool Manager::SubmitResolutionDecision<GovernmentTypes>(PlayerTypes, ResolutionTypes, const GovernmentTypes&, int);

// Linux XP2 RVA 0x204c830
template bool Manager::SubmitResolutionDecision<GreatPersonClassTypes>(PlayerTypes, ResolutionTypes, const GreatPersonClassTypes&, int);

// Linux XP2 RVA 0x204cdf0
template bool Manager::SubmitResolutionDecision<GreatWorkObjectTypes>(PlayerTypes, ResolutionTypes, const GreatWorkObjectTypes&, int);

// Linux XP2 RVA 0x204d3b0
template bool Manager::SubmitResolutionDecision<MinorCivBonusTypes>(PlayerTypes, ResolutionTypes, const MinorCivBonusTypes&, int);

// Linux XP2 RVA 0x204d940
template bool Manager::SubmitResolutionDecision<PlayerTypes>(PlayerTypes, ResolutionTypes, const PlayerTypes&, int);

// Linux XP2 RVA 0x204de90
template bool Manager::SubmitResolutionDecision<PolicyTypes>(PlayerTypes, ResolutionTypes, const PolicyTypes&, int);

// Linux XP2 RVA 0x204e140
template bool Manager::SubmitResolutionDecision<ProjectTypes>(PlayerTypes, ResolutionTypes, const ProjectTypes&, int);

// Linux XP2 RVA 0x204e700
template bool Manager::SubmitResolutionDecision<ReligionTypes>(PlayerTypes, ResolutionTypes, const ReligionTypes&, int);

// Linux XP2 RVA 0x204ecc0
template bool Manager::SubmitResolutionDecision<ResourceTypes>(PlayerTypes, ResolutionTypes, const ResourceTypes&, int);

// Linux XP2 RVA 0x204f280
template bool Manager::SubmitResolutionDecision<YieldTypes>(PlayerTypes, ResolutionTypes, const YieldTypes&, int);

// Linux XP2 RVA 0x204f840
template bool Manager::SubmitResolutionDecision<UnitPromotionClassTypes>(PlayerTypes, ResolutionTypes, const UnitPromotionClassTypes&, int);

// Linux XP2 RVA 0x204fef0
template bool Manager::SubmitResolutionDecision<BuildingTypes>(PlayerTypes, ResolutionTypes, const BuildingTypes&, int);

// Linux XP2 RVA 0x20503e0
template bool Manager::SubmitResolutionDecision<GovernorTypes>(PlayerTypes, ResolutionTypes, const GovernorTypes&, int);

// Linux XP2 RVA 0x20509a0
template bool Manager::SubmitResolutionDecision<UnitOperationTypes>(PlayerTypes, ResolutionTypes, const UnitOperationTypes&, int);

// Linux XP2 RVA 0x2038f50
template bool Manager::SubmitResolutionDecisionFromUi<PlayerTypes>(PlayerTypes, ResolutionTypes, const PlayerTypes&, int);

// Linux XP2 RVA 0x20390c0
template bool Manager::SubmitResolutionDecisionFromUi<BuildingTypes>(PlayerTypes, ResolutionTypes, const BuildingTypes&, int);

// Linux XP2 RVA 0x2039230
template bool Manager::SubmitResolutionDecisionFromUi<ReligionTypes>(PlayerTypes, ResolutionTypes, const ReligionTypes&, int);

// Linux XP2 RVA 0x20393a0
template bool Manager::SubmitResolutionDecisionFromUi<ResourceTypes>(PlayerTypes, ResolutionTypes, const ResourceTypes&, int);

// Linux XP2 RVA 0x2039510
template bool Manager::SubmitResolutionDecisionFromUi<UnitPromotionClassTypes>(PlayerTypes, ResolutionTypes, const UnitPromotionClassTypes&, int);

// Linux XP2 RVA 0x2039670
template bool Manager::SubmitResolutionDecisionFromUi<DistrictTypes>(PlayerTypes, ResolutionTypes, const DistrictTypes&, int);

// Linux XP2 RVA 0x20397e0
template bool Manager::SubmitResolutionDecisionFromUi<PolicyTypes>(PlayerTypes, ResolutionTypes, const PolicyTypes&, int);

// Linux XP2 RVA 0x2039950
template bool Manager::SubmitResolutionDecisionFromUi<GovernmentTypes>(PlayerTypes, ResolutionTypes, const GovernmentTypes&, int);

// Linux XP2 RVA 0x2039ac0
template bool Manager::SubmitResolutionDecisionFromUi<ProjectTypes>(PlayerTypes, ResolutionTypes, const ProjectTypes&, int);

// Linux XP2 RVA 0x2039c30
template bool Manager::SubmitResolutionDecisionFromUi<GreatWorkObjectTypes>(PlayerTypes, ResolutionTypes, const GreatWorkObjectTypes&, int);

// Linux XP2 RVA 0x2039da0
template bool Manager::SubmitResolutionDecisionFromUi<GreatPersonClassTypes>(PlayerTypes, ResolutionTypes, const GreatPersonClassTypes&, int);

// Linux XP2 RVA 0x2039f10
template bool Manager::SubmitResolutionDecisionFromUi<MinorCivBonusTypes>(PlayerTypes, ResolutionTypes, const MinorCivBonusTypes&, int);

// Linux XP2 RVA 0x203a080
template bool Manager::SubmitResolutionDecisionFromUi<YieldTypes>(PlayerTypes, ResolutionTypes, const YieldTypes&, int);

// Linux XP2 RVA 0x203a1f0
template bool Manager::SubmitResolutionDecisionFromUi<GovernorTypes>(PlayerTypes, ResolutionTypes, const GovernorTypes&, int);

// Linux XP2 RVA 0x203a360
template bool Manager::SubmitResolutionDecisionFromUi<FeatureTypes>(PlayerTypes, ResolutionTypes, const FeatureTypes&, int);

// Linux XP2 RVA 0x2050a90
template bool Manager::SubmitResolutionDecisionFromUi<UnitOperationTypes>(PlayerTypes, ResolutionTypes, const UnitOperationTypes&, int);

// Linux XP2 RVA 0x2c4db40
bool Manager::CanCallSpecialSession() const {
    (void)Game::Eras::Get().GetCurrentEra();
    const auto elapsed = static_cast<uint>(Game::GetInstance().GetCurrentGameTurn()) - m_iLastSpecialSession.get();
    if (static_cast<int>(elapsed) <= Context::Globals::GetParameters()->WORLD_CONGRESS_MIN_TIME_BETWEEN_SPECIAL_SESSIONS()
        && Game::GetInstance().GetCurrentGameTurn() != m_iLastSpecialSession.get()) return false;
    const int era = static_cast<int>(Game::Eras::Get().GetCurrentEra());
    return era >= Context::Globals::GetParameters()->WORLD_CONGRESS_INITIAL_ERA();
}

// Linux XP2 RVA 0x2c4e060
int Manager::GetTurnsUntilNextNormalSession() const {
    const int turnsBetweenSessions = Rules::Diplomacy::Get().GetWorldCongressTurnsBetweenSessions();
    const int lastSessionTurn = GetLastCongressTurn();
    if (lastSessionTurn == -1) {
        if (turnsBetweenSessions > m_iEstablishedTurns.get())
            return turnsBetweenSessions - m_iEstablishedTurns.get();
        return 0;
    }
    int currentTurnsProgressed = Game::GetInstance().GetCurrentGameTurn() - lastSessionTurn;
    if (lastSessionTurn == Game::GetInstance().GetCurrentGameTurn())
        currentTurnsProgressed = turnsBetweenSessions;
    return std::max(0, turnsBetweenSessions - currentTurnsProgressed);
}

// Linux XP2 RVA 0x2c4e240
const bool Manager::IsInSession() const {
    return Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_1) ||
           Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_2);
}

// Linux XP2 RVA 0x2c4d370
bool Manager::GetResolutionsToDecideOn(ResolutionVector& output, PlayerTypes player) const {
    output.clear();
    if (!Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_RESOLUTION)) return false;
    for (const auto& entry : m_Resolutions.get())
        if (entry.GetWinningPlayer() == player) output.push_back(entry.GetResolutionType());
    return true;
}

// Linux XP2 RVA 0x2c4d420
bool Manager::GetResolutionsToVoteOn(ResolutionVector& output, PlayerTypes) const {
    output.clear();
    if (!Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_1)) return false;
    for (const auto& entry : m_Resolutions.get()) output.push_back(entry.GetResolutionType());
    return true;
}

// Linux XP2 RVA 0x2c4d4c0
bool Manager::GetActiveResolutions(ResolutionVector& output) const {
    output.clear();
    if (Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_1) ||
        Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_2) ||
        Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_RESOLUTION))
        return false;
    for (const auto& entry : m_Resolutions.get()) output.push_back(entry.GetResolutionType());
    return true;
}

// Linux XP2 RVA 0x2c4dec0
bool Manager::GetActiveDiscussions(DiscussionVector& output) const {
    output.clear();
    if (Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_1) ||
        Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_2) ||
        Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_RESOLUTION))
        return false;
    for (const auto& entry : m_Discussions.get()) {
        const auto* emergency = DiscussionToEmergency(entry);
        if (emergency && emergency->IsActive()) output.push_back(&entry);
    }
    return true;
}

// Linux XP2 RVA 0x2c4dbc0
const Discussion* Manager::FindDiscussion(PlayerTypes sender, PlayerTypes receiver) const {
    for (const auto& entry : m_Discussions.get())
        if (entry.eProposingPlayer == sender && entry.eTargetItem == static_cast<int>(receiver))
            return &entry;
    return nullptr;
}

// Linux XP2 RVA 0x2c4df90
const Resolution* Manager::FindResolution(ResolutionTypes type) const {
    const auto id = Types::GetIndex(type);
    for (const auto& entry : m_Resolutions.get())
        if (entry.GetResolutionType() == id) return &entry;
    return nullptr;
}

// Linux XP2 RVA 0x2c4e260
const Resolution* Manager::FindOldResolution(ResolutionTypes type) const {
    const auto id = Types::GetIndex(type);
    const auto& entries = m_LastResolutionsOfTypes.get();
    if (id == ResolutionTypes::NO_RESOLUTION || !entries.IsValidIndex(static_cast<uint>(id))) return nullptr;
    return &entries[static_cast<int>(id)];
}

// Linux XP2 RVA 0x2c4e000
const char* Manager::GetResolutionTypeString(ResolutionTypes type) const {
    return Resolution(Types::GetIndex(type)).GetResolutionTypeString();
}

// Linux XP2 RVA 0x2c4c480
void Manager::FindResolutionOptions() {
    for (auto& entry : m_Resolutions.edit()) entry.FindResolutionOptions();
}

// Linux XP2 RVA 0x2c4b400
const Emergency::Instance* Manager::DiscussionToEmergency(DiscussionTypes type, PlayerTypes receiver) const {
    const auto* row = Definitions::GetDiscussionDefinitions().Find(static_cast<uint>(type));
    if (!row || !row->GetEmergencyType()) return nullptr;
    const auto emergency = Types::GetIndex(static_cast<EmergencyTypes>(row->GetEmergencyTypeHash()));
    return Emergency::Manager::Get().GetEmergency(receiver, emergency);
}

// Linux XP2 RVA 0x2c4c250
const Emergency::Instance* Manager::DiscussionToEmergency(const Discussion& entry) const {
    const auto* row = Definitions::GetDiscussionDefinitions().Find(static_cast<uint>(entry.GetDiscussionType()));
    if (!row || !row->GetEmergencyType()) return nullptr;
    const auto emergency = Types::GetIndex(static_cast<EmergencyTypes>(row->GetEmergencyTypeHash()));
    return Emergency::Manager::Get().GetEmergency(static_cast<PlayerTypes>(entry.GetTarget()), emergency);
}

// Linux XP2 RVA 0x2c4ccc0
Emergency::Instance* Manager::EditDiscussionToEmergency(const Discussion& entry) const {
    const auto* row = Definitions::GetDiscussionDefinitions().Find(static_cast<uint>(entry.GetDiscussionType()));
    if (!row || !row->GetEmergencyType()) return nullptr;
    const auto emergency = Types::GetIndex(static_cast<EmergencyTypes>(row->GetEmergencyTypeHash()));
    return Emergency::Manager::Edit().EditEmergency(static_cast<PlayerTypes>(entry.GetTarget()), emergency);
}

// Linux XP2 RVA 0x2c4ad00
void Manager::StoreFavorEnteringCongress() {
    for (auto id : Context::Globals::GetPlayerManager().GetAliveMajorIDs())
        Player::Congress::Edit(id).StoreDiplomaticFavorEnteringCongress();
}

// Linux XP2 RVA 0x2c4a980
int Manager::CalculateSuzerainFavor(PlayerTypes id) const {
    const auto& player = Player::Congress::Edit(id);
    uint total = 0;
    for (const auto* other : Context::Globals::GetPlayerManager().GetAlive()) {
        if (other->GetInfluence().GetSuzerain() != id) continue;
        uint percent = 100u + player.GetSuzerainFavorMultiplier();
        const auto bonus = other->GetMinorCivBonus();
        if (static_cast<int>(bonus) != -1) percent += player.GetSuzerainFavorByBonusType(bonus);
        total += static_cast<int>(percent * Context::Globals::GetParameters()->WORLD_CONGRESS_SUZERAIN_FAVOR_PER_TURN()) / 100;
    }
    return static_cast<int>(total);
}

// Linux XP2 RVA 0x2c4aa80
int Manager::CalculateGrievancesFavor(PlayerTypes id) const {
    uint balance = Context::Globals::GetParameters()->FAVOR_GRIEVANCES_START();
    for (const auto* other : Player::Manager::GetInstance().GetAliveMajors())
        if (other->GetID() != id) balance -= other->GetDiplomacy().GetGrievancesFromPlayer(id);
    int score = static_cast<int>(balance) / Context::Globals::GetParameters()->FAVOR_GRIEVANCES_DIVISOR();
    score = std::max(Context::Globals::GetParameters()->FAVOR_GRIEVANCES_MINIMUM(), score);
    return std::min(Context::Globals::GetParameters()->FAVOR_GRIEVANCES_MAXIMUM(), score);
}

// Linux XP2 RVA 0x2c4ab50
int Manager::CalculateCO2Favor(PlayerTypes id) const {
    const uint average = Game::Climate::Manager::Get().GetLastTurnAverageCO2();
    const uint thisTurn = Game::Climate::Manager::Get().GetPlayerThisTurnCO2(id);
    const uint lastTurn = Game::Climate::Manager::Get().GetPlayerLastTurnCO2(id);
    const uint balance = average - thisTurn + lastTurn;
    int score = static_cast<int>(balance) / Context::Globals::GetParameters()->FAVOR_CO2_DIVISOR();
    score = std::max(Context::Globals::GetParameters()->FAVOR_CO2_MINIMUM(), score);
    return std::min(Context::Globals::GetParameters()->FAVOR_CO2_MAXIMUM(), score);
}

// Linux XP2 RVA 0x2c4abd0
int Manager::CalculateOriginalCapitalFavor(PlayerTypes id) const {
    const uint penalty = Context::Globals::GetParameters()->FAVOR_PER_OWNED_ORIGINAL_CAPITAL();
    const auto& player = Player::Manager::GetInstance().GetPlayer(id);
    uint count = 0;
    for (auto city = player.GetCities().Begin(); city != player.GetCities().End(); ++city) {
        if (city->IsOriginalCapital() && city->GetOriginalOwner() != id &&
            Player::Manager::GetInstance().IsMajor(city->GetOriginalOwner())) ++count;
    }
    return static_cast<int>(count * penalty);
}

// Linux XP2 RVA 0x2c4a260
// Linux XP2 RVA 0x2c4a310
Manager::~Manager() = default;

// Linux XP2 RVA 0x2c49df0
Manager::Manager()
    : m_syncArchive(*this, "WorldCongress", AutoVariable::GetSyncManager()),
      m_iAccumulateStartVotes("m_iAccumulateStartVotes", m_syncArchive, 0, false),
      m_iLastNormalSession("m_iLastNormalSession", m_syncArchive, -1, false),
      m_iLastSpecialSession("m_iLastSpecialSession", m_syncArchive, -1, false),
      m_iEstablishedTurns("m_iEstablishedTurns", m_syncArchive, 0, false),
      m_Resolutions("m_Resolutions", m_syncArchive),
      m_ResolutionsForInjection("m_ResolutionsForInjection", m_syncArchive),
      m_Discussions("m_Discussions", m_syncArchive),
      m_LastResolutionsOfTypes("m_LastResolutionsOfTypes", m_syncArchive) {
    // XP2 also registers World_Congress.csv through the host logging interface.
    Context::Globals::GetLogging()->SetLogFileName(
        0xab763662u, L"World_Congress.csv", 0,
        "Game Turn, Emergency Type, Action, Player, Target");
    Context::Globals::GetLogging()->SetTypeEnabled(0xab763662u, true);
    m_syncArchive.SetID(Player::ComponentID(PlayerTypes::NO_PLAYER, 0, Player::ComponentID::WORLD_CONGRESS).GetBits());
}

// Linux XP2 RVA 0x2c4ad50
void Manager::RemoveEffects() {
    auto& modifiers = EditParent()->GetGameEffects()->GetModifierSystem();
    auto congress = GameEffects::MakeCongressObject();
    modifiers.ObjectDestroyed(congress);
}

// Linux XP2 RVA 0x2c4cbd0
void Manager::GetDiscussionsToApplyThisTurn(TargetVector<Discussion*>& output) {
    output.clear();
    for (auto& entry : m_Discussions.edit()) {
        const auto* row = Definitions::GetDiscussionDefinitions().Find(static_cast<uint>(entry.GetDiscussionType()));
        if (!row || !row->GetEmergencyType()) continue;
        const auto type = Types::GetIndex(static_cast<EmergencyTypes>(row->GetEmergencyTypeHash()));
        const auto* emergency = Emergency::Manager::Get().GetEmergency(
            static_cast<PlayerTypes>(entry.GetTarget()), type);
        if (emergency && !emergency->bExpired && emergency->iEndingTurn == -1)
            output.push_back(&entry);
    }
}

// Linux XP2 RVA 0x2c4c9b0
void Manager::RefundVotes(Resolution& resolution) {
    for (auto id : Player::Manager::GetInstance().GetAliveMajorIDs()) {
        if (resolution.GetSelectedOption(id) != resolution.GetSelectedOption()) {
            auto& player = Player::Congress::Edit(id);
            const int cost = Rules::Economic::Get().GetFavorCostOfVotes(resolution.GetPlayerVotes(id));
            player.ChangeDiplomaticFavor(cost, FavorChangeReason::REFUND);
            continue;
        }
        const bool won = resolution.DidPlayerChooseWinningTarget(id);
        auto& player = Player::Congress::Edit(id);
        if (!won) {
            const int cost = Rules::Economic::Get().GetFavorCostOfVotes(resolution.GetPlayerVotes(id));
            player.ChangeDiplomaticFavor(cost / 2, FavorChangeReason::REFUND);
            continue;
        }
        const auto type = resolution.GetResolutionType();
        const int percent = player.GetResolutionEffectRefundPercent(type, resolution.GetSelectedOption());
        if (percent) {
            const int cost = Rules::Economic::Get().GetFavorCostOfVotes(resolution.GetPlayerVotes(id));
            const int product = static_cast<int>(static_cast<uint>(cost) * percent);
            player.ChangeDiplomaticFavor(product / 100, FavorChangeReason::REFUND);
        }
        Player::Manager::GetInstance().GetPlayer(id).EditStats().ChangeDiplomaticVictoryPointsBasedOnTooltip(
            "LOC_DVP_TOOLTIP_AGREEING_RESOLUTIONS", 1);
    }
}

// Linux XP2 RVA 0x2c4a600
void Manager::DoTurn() {
    if (!Context::Globals::GetContext()->GetCapabilities()->HasCapability(0x7237dec9)) {
        Phase::Processor::SetTurnSegmentDisabled(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_1, true);
        Phase::Processor::SetTurnSegmentDisabled(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_2, true);
        Phase::Processor::SetTurnSegmentDisabled(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_RESOLUTION, true);
        return;
    }

    int currentTurn = GetParent()->GetCurrentGameTurn();
    EraTypes eGameEra = Game::Eras::Get().GetCurrentEra();
    auto& rPlayerManager = Player::Manager::GetInstance();
    AwardFavor();
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(0xab763662);
    m_iAccumulateStartVotes += 1;
    m_iEstablishedTurns += 1;
    if (static_cast<int>(eGameEra) >= Context::Globals::GetParameters()->WORLD_CONGRESS_INITIAL_ERA() &&
        GetWorldCongressHasDiscussions()) {
        Phase::Processor::SetTurnSegmentDisabled(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_1, true);
        Phase::Processor::SetTurnSegmentDisabled(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_2, false);
        Phase::Processor::SetTurnSegmentDisabled(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_RESOLUTION, true);
        if (log && log->IsEnabled()) log->Message("%d, WORLD CONGRESS, SPECIAL SESSION", currentTurn);
        return;
    }

    if (static_cast<int>(eGameEra) >= Context::Globals::GetParameters()->WORLD_CONGRESS_INITIAL_ERA() &&
        m_iAccumulateStartVotes.get() >= Rules::Diplomacy::Get().GetWorldCongressTurnsBetweenSessions()) {
        m_iAccumulateStartVotes = 0;
        Phase::Processor::SetTurnSegmentDisabled(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_1, false);
        Phase::Processor::SetTurnSegmentDisabled(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_2, true);
        Phase::Processor::SetTurnSegmentDisabled(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_RESOLUTION, true);
        if (log && log->IsEnabled()) log->Message("%d, WORLD CONGRESS, CALLED TO SESSION", currentTurn);
        return;
    }

    Phase::Processor::SetTurnSegmentDisabled(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_1, true);
    Phase::Processor::SetTurnSegmentDisabled(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_2, true);
    Phase::Processor::SetTurnSegmentDisabled(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_RESOLUTION, true);
}

// Linux XP2 RVA 0x2c4a830
void Manager::AwardFavor() {
    auto& rPlayerManager = Player::Manager::GetInstance();
    for (auto* pPlayer : rPlayerManager.GetAliveMajors()) {
        auto& playerCongress = Player::Congress::Edit(pPlayer->GetID());
        const int iFavorToAdd = playerCongress.GetDiplomaticFavorPerTurn(false).Value().AsInt();
        playerCongress.ChangeDiplomaticFavor(iFavorToAdd, static_cast<FavorChangeReason>(-1));
    }
}

// Linux XP2 RVA 0x2c4a900
const bool Manager::GetWorldCongressHasDiscussions() const {
    for (const auto& nDiscussion : m_Discussions.get()) {
        const Emergency::Instance* pEmergency = EditDiscussionToEmergency(nDiscussion);
        if (pEmergency && !pEmergency->bExpired && pEmergency->iEndingTurn == -1 &&
            pEmergency->eTarget != PlayerTypes::NO_PLAYER && nDiscussion.ePassed == -1)
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c4b1c0
bool Manager::GetDiscussionsToDecideOn(TargetVector<DiscussionTypes>& outputVec,
                                        TargetVector<PlayerTypes>& targetsVec,
                                        TargetVector<ProposalRestrictionReasons>& alreadySuggested,
                                        PlayerTypes choosingPlayer) const {
    bool canPropose = CanCallSpecialSession();
    bool haveAny = false;
    if (Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_1) ||
        Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_2)) return haveAny;
    const auto& playerManager = Player::Manager::GetInstance();
    for (const auto& pPlayer : playerManager.GetAliveMajors()) {
        if (pPlayer->GetDiplomacy().HasMet(choosingPlayer) || pPlayer->GetID() == choosingPlayer) {
            Discussion newDiscussion(pPlayer->GetID(), choosingPlayer);
            FindDiscussionOptions(choosingPlayer, pPlayer->GetID(), newDiscussion.vPossibleDiscussions);
            for (auto iDiscussion : newDiscussion.vPossibleDiscussions) {
                const bool existing = FindDiscussion(choosingPlayer, pPlayer->GetID()) != nullptr;
                outputVec.push_back(iDiscussion);
                targetsVec.push_back(pPlayer->GetID());
                if (!canPropose) {
                    alreadySuggested.push_back(static_cast<ProposalRestrictionReasons>(0x4adc9496));
                } else if (existing) {
                    alreadySuggested.push_back(static_cast<ProposalRestrictionReasons>(0xbfae978c));
                } else {
                    alreadySuggested.push_back(static_cast<ProposalRestrictionReasons>(-1));
                    haveAny = true;
                }
            }
        }
    }
    return haveAny;
}

// Linux XP2 RVA 0x2c4d010
bool Manager::SubmitResolutionVotes(PlayerTypes votingPlayer, ResolutionTypes votedOption, int numVotes) {
    const auto resolutionID = Types::GetIndex(votedOption);
    auto* actualOption = std::find_if(m_Resolutions.edit().begin(), m_Resolutions.edit().end(),
        // Linux XP2 RVA 0x2c4e840
        [resolutionID](const Resolution& entry) { return entry.GetResolutionType() == resolutionID; });
    if (actualOption == m_Resolutions.get().end()) return false;
    auto& pPlayerManager = Player::Manager::GetInstance();
    if (!Player::Manager::HasInstance() || !actualOption) return false;
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(0xab763662);
    if (!pPlayerManager.EditValidPlayer(votingPlayer)) return false;
    auto& ourPlayerCongress = Player::Congress::Edit(votingPlayer);
    const uint maxVotes = static_cast<uint>(Rules::Economic::Get().GetMaxVoteswithFavor(ourPlayerCongress.GetDiplomaticFavor()));
    const uint absVotes = static_cast<uint>(numVotes < 0 ? -numVotes : numVotes);
    const uint ourVotes = eastl::min(maxVotes, absVotes);
    const int finalVotes = numVotes < 0 ? -static_cast<int>(ourVotes) : static_cast<int>(ourVotes);
    if (!actualOption->IsVotingAllowed() || !actualOption->SetPlayerVotes(votingPlayer, finalVotes)) return false;
    ourPlayerCongress.ChangeDiplomaticFavor(-Rules::Economic::Get().GetFavorCostOfVotes(static_cast<int>(ourVotes)),
        static_cast<FavorChangeReason>(1));
    actualOption->LogVotes(log, votingPlayer, finalVotes);
    return true;
}

// Linux XP2 RVA 0x2c4d1b0
bool Manager::SubmitVotes(PlayerTypes votingPlayer, const Policy& rvotedOption, int numVotes) {
    Policy* pVotedOption = EditPolicy(rvotedOption);
    if (!pVotedOption) return false;
    auto& pPlayerManager = Player::Manager::GetInstance();
    if (!Player::Manager::HasInstance()) return false;
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(0xab763662);
    if (!pPlayerManager.EditValidPlayer(votingPlayer)) return false;
    auto& ourPlayerCongress = Player::Congress::Edit(votingPlayer);
    uint maxVotes = static_cast<uint>(
        Rules::Economic::Get().GetMaxVoteswithFavor(ourPlayerCongress.GetDiplomaticFavor()));
    uint absVotes = static_cast<uint>(numVotes < 0 ? -numVotes : numVotes);
    uint ourVotes = static_cast<uint>(eastl::min<int>(
        static_cast<int>(maxVotes), static_cast<int>(absVotes)));
    const int finalVotes = numVotes < 0 ? -static_cast<int>(ourVotes) : static_cast<int>(ourVotes);
    if (!pVotedOption->IsVotingAllowed() || !pVotedOption->SetPlayerVotes(votingPlayer, finalVotes)) return false;
    ourPlayerCongress.ChangeDiplomaticFavor(-Rules::Economic::Get().GetFavorCostOfVotes(ourVotes),
        static_cast<FavorChangeReason>(2));
    pVotedOption->LogVotes(log, votingPlayer, finalVotes);
    return true;
}

// Linux XP2 RVA 0x2c4d2f0
Policy* Manager::EditPolicy(const Policy& PolicyToEdit) {
    if (PolicyToEdit.GetPolicyType() != CongressPolicyTypes::DISCUSSION) return nullptr;
    const auto* pDiscussion = static_cast<const Discussion*>(&PolicyToEdit);
    if (pDiscussion < m_Discussions.get().begin() || pDiscussion >= m_Discussions.get().end()) return nullptr;
    const std::ptrdiff_t index = pDiscussion - m_Discussions.get().begin();
    return &m_Discussions.edit()[static_cast<size_t>(index)];
}

// Linux XP2 RVA 0x2c4d580
template<>
void Manager::GetPossibleResolutionTargets<String::Basic>(
    PlayerTypes player, ResolutionTypes type, TargetVector<String::Basic>& output) const {
    const auto id = Types::GetIndex(type);
    const auto& entries = m_Resolutions.get();
    const auto it = std::find_if(entries.begin(), entries.end(),
        // Linux XP2 RVA 0x2c4e860
        [id](const Resolution& entry) { return entry.GetResolutionType() == id; });
    if (it != entries.end() && it) it->GetResolutionTargets(player, output);
}

// Linux XP2 RVA 0x2c4d630
template<>
void Manager::GetPossibleResolutionTargetsForUI<String::Basic>(
    PlayerTypes player, ResolutionTypes type, TargetVector<String::Basic>& output) const {
    const auto id = Types::GetIndex(type);
    const auto& entries = m_Resolutions.get();
    const auto it = std::find_if(entries.begin(), entries.end(),
        // Linux XP2 RVA 0x2c4e880
        [id](const Resolution& entry) { return entry.GetResolutionType() == id; });
    if (it != entries.end() && it) it->GetResolutionTargetsForUI(player, output);
}

// Linux XP2 RVA 0x2c4d6e0
void Manager::FindDiscussionOptions(PlayerTypes sendingPlayer, PlayerTypes targetPlayer,
                                    TargetVector<DiscussionTypes>& outputDiscussions) const {
    const auto& definitions = Definitions::GetDiscussionDefinitions();
    for (const auto& kDiscussion : definitions) {
        if (!kDiscussion->GetEmergencyType()) continue;
        auto* pEmergency = Emergency::Manager::Edit().EditEmergency(
            targetPlayer, Types::GetIndex(static_cast<EmergencyTypes>(kDiscussion->GetEmergencyTypeHash())));
        if (!pEmergency) continue;
        if (pEmergency->iEndingTurn == -1) {
            if (Emergency::Manager::Get().ConfirmEmergency(pEmergency, false) != -1) {
                pEmergency->bComplete = true;
                pEmergency->iEndingTurn = pEmergency->iStartingTurn;
                continue;
            }
        }
        if (!pEmergency->ContainsPlayerID(sendingPlayer) || pEmergency->GetTarget() == PlayerTypes::NO_PLAYER ||
            pEmergency->iEndingTurn != -1) continue;
        const auto* emergencyXP2Def = Definitions::GetEmergencyAlliance_XP2Definitions().Find(kDiscussion->GetEmergencyTypeHash());
        if (!emergencyXP2Def) continue;
        if (emergencyXP2Def->IsHostile() && sendingPlayer != targetPlayer) {
            outputDiscussions.push_back(static_cast<DiscussionTypes>(kDiscussion->GetDiscussionTypeHash()));
        } else if (!emergencyXP2Def->IsHostile() && sendingPlayer == targetPlayer) {
            outputDiscussions.push_back(static_cast<DiscussionTypes>(kDiscussion->GetDiscussionTypeHash()));
        }
    }
}

// Linux XP2 RVA 0x2c4d880
void Manager::FilterDiscussionOptions() {
    TargetVector<DiscussionTypes> outputVector;
    for (auto& nDiscussion : m_Discussions.edit()) {
        outputVector.resize(nDiscussion.vPossibleDiscussions.size());
        outputVector = nDiscussion.vPossibleDiscussions;
        nDiscussion.vPossibleDiscussions.clear();
        nDiscussion.vPossibleDiscussions.reserve(outputVector.size());
        for (auto eDisc : outputVector) {
            if (static_cast<int>(eDisc) < static_cast<int>(Definitions::GetDiscussionDefinitions().GetCount()))
                (void)Definitions::GetDiscussionDefinitions().At(static_cast<uint>(eDisc));
            else
                (void)Definitions::GetDiscussionDefinitions().Find(static_cast<uint>(eDisc));
            nDiscussion.vPossibleDiscussions.push_back(eDisc);
        }
        nDiscussion.vPossibleDiscussions = TargetVector<DiscussionTypes>(nDiscussion.vPossibleDiscussions);
    }
}

// Linux XP2 RVA 0x2c4da20
bool Manager::SubmitDiscussionDecision(PlayerTypes eSubmitted, PlayerTypes eTarget, DiscussionTypes chosenType) {
    if (!CanCallSpecialSession()) return false;
    const auto* pDefinition = Definitions::GetDiscussionDefinitions().Find(static_cast<uint>(chosenType));
    if (!pDefinition) return false;
    Discussion newDiscussion(eTarget, eSubmitted);
    newDiscussion.vPossibleDiscussions.clear();
    newDiscussion.vPossibleDiscussions.push_back(
        static_cast<DiscussionTypes>(pDefinition->GetCollectionIndex()));
    newDiscussion.eDiscussionPoint = static_cast<DiscussionTypes>(pDefinition->GetCollectionIndex());
    m_Discussions.edit().push_back(newDiscussion);
    auto& playerCongress = Player::Congress::Edit(eSubmitted);
    playerCongress.ChangeDiplomaticFavor(-std::min(playerCongress.GetDiplomaticFavor(),
        Context::Globals::GetParameters()->FAVOR_COST_FOR_EMERGENCY()),
                                         static_cast<FavorChangeReason>(2));
    return true;
}

// Linux XP2 RVA 0x2c4e0e0
void Manager::GetItemsFromLastSession(DiscussionVector& outputDiscussions, ResolutionVector& outputResolutions) const {
    outputDiscussions.clear();
    outputResolutions.clear();
    if (m_iLastNormalSession.get() > m_iLastSpecialSession.get() && m_iLastNormalSession.get() != -1) {
        for (const auto& reso : m_Resolutions.get()) outputResolutions.push_back(reso.GetResolutionType());
        for (const auto& disc : m_Discussions.get())
            if (disc.iActivatedTurn >= m_iLastNormalSession.get()) outputDiscussions.push_back(&disc);
    } else if (m_iLastSpecialSession.get() > m_iLastNormalSession.get() && m_iLastSpecialSession.get() != -1) {
        for (const auto& disc : m_Discussions.get())
            if (disc.iActivatedTurn >= m_iLastSpecialSession.get()) outputDiscussions.push_back(&disc);
    }
}

// Linux XP2 RVA 0x2c4adb0
void Manager::OnPlayerTurnStarted(PlayerTypes pP) {
    if (!Phase::Processor::IsTurnSegmentDisabled(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_2)) {
        TargetVector<DiscussionTypes> outputVec;
        TargetVector<PlayerTypes> targetsVec;
        TargetVector<ProposalRestrictionReasons> alreadySuggested;
        bool bAnythingToPropose = GetDiscussionsToDecideOn(outputVec, targetsVec, alreadySuggested, pP);
        bool didpropose = false;
        if (bAnythingToPropose) {
            Reporting::Event::Send(0xfdc05d8b, static_cast<int>(pP));
            Reporting::Notification::Send(pP, Reporting::Notification::Type(0x35600c64));
            didpropose = true;
        }
        if (!didpropose) {
            Reporting::Notification::Send(pP, Reporting::Notification::Type(0x7179594d));
        }
    } else {
        const int currentTurn = Game::GetInstance().GetCurrentGameTurn();
        const int elapsed = currentTurn - m_iLastSpecialSession.get();
        const int minimum = Context::Globals::GetParameters()->WORLD_CONGRESS_MIN_TIME_BETWEEN_SPECIAL_SESSIONS();
        if (elapsed - minimum == 1) {
            TargetVector<DiscussionTypes> outputVec;
            TargetVector<PlayerTypes> targetsVec;
            TargetVector<ProposalRestrictionReasons> alreadySuggested;
            bool bAnythingToPropose = GetDiscussionsToDecideOn(outputVec, targetsVec, alreadySuggested, pP);
            if (bAnythingToPropose) {
                Reporting::Event::Send(0x54e4377b, static_cast<int>(pP));
                Reporting::Notification::Send(pP, Reporting::Notification::Type(0xe3fdab07));
            }
        } else {
            TargetVector<DiscussionTypes> outputVec;
            TargetVector<PlayerTypes> targetsVec;
            TargetVector<ProposalRestrictionReasons> alreadySuggested;
            bool bAnythingToPropose = GetDiscussionsToDecideOn(outputVec, targetsVec, alreadySuggested, pP);
            if (bAnythingToPropose) {
                for (uint i = 0; i < alreadySuggested.size(); ++i) {
                    if (static_cast<int>(alreadySuggested[i]) != -1) continue;
                    const auto* pEmergency = DiscussionToEmergency(outputVec[i], targetsVec[i]);
                    if (pEmergency->GetStartingTurn() + 1 == Game::GetInstance().GetCurrentGameTurn() ||
                        pEmergency->GetStartingTurn() == Game::GetInstance().GetCurrentGameTurn()) {
                        Reporting::Event::Send(0x54e4377b, static_cast<int>(pP));
                        Reporting::Notification::Send(pP, Reporting::Notification::Type(0x363b8805));
                    }
                }
            }
        }
    }

    if (Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_1)) {
        Reporting::Event::Send(0xdabc2341, static_cast<int>(pP));
        Reporting::Notification::Send(pP, Reporting::Notification::Type(0x3b627e38));
    } else if (Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_2)) {
        Reporting::Event::Send(0x43b572fb, static_cast<int>(pP));
        Reporting::Notification::Send(pP, Reporting::Notification::Type(0x3b627e38));
    } else if (Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_RESOLUTION)) {
        Reporting::Event::Send(0x34b2426d, static_cast<int>(pP));
    }
}

// Linux XP2 RVA 0x2c4c2c0
void Manager::FindDiscussionInjections() {
    Discussion newDiscussion(PlayerTypes::NO_PLAYER, PlayerTypes::NO_PLAYER);
    Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
        Context::Globals::GetGame(), &Game::Instance::GetRandNum);
    Utilities::WeightedVector<DiscussionTypes, 1> wvDiscussions;
    for (const auto& kDiscussion : Definitions::GetDiscussionDefinitions()) {
        if (!kDiscussion->GetEmergencyType()) continue;
        const Emergency::Instance* pEmergency = Emergency::Manager::Get().GetEmergency(
            PlayerTypes::NO_PLAYER, Types::GetIndex(static_cast<EmergencyTypes>(kDiscussion->GetEmergencyTypeHash())));
        if (pEmergency && pEmergency->GetTarget() == PlayerTypes::NO_PLAYER && pEmergency->iEndingTurn == -1) {
            wvDiscussions.push_back(static_cast<DiscussionTypes>(kDiscussion->GetDiscussionTypeHash()), 1);
            newDiscussion.vPossibleDiscussions.push_back(
                static_cast<DiscussionTypes>(kDiscussion->GetDiscussionTypeHash()));
        }
    }
    if (newDiscussion.vPossibleDiscussions.size() > 0) {
        const auto chosen = wvDiscussions.RemoveAtRandom(&fcn, "World Congress Resolutions");
        newDiscussion.eDiscussionPoint = chosen;
        m_Discussions.edit().push_back(newDiscussion);
    }
}

// Linux XP2 RVA 0x2c4c4d0
void Manager::OnPhaseEnded() {
    if (Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_1)) {
        RemoveEffects();
        for (auto& resolution : m_Resolutions.edit()) resolution.CalculateWinningPlayer();
        for (auto& rRes : m_Resolutions.edit()) {
            EditParent()->GetSignals().OnWorldCongressResolutionApply.Dispatch(*this, rRes, rRes.GetWinningPlayer());
            ApplyResolution(rRes);
            RefundVotes(rRes);
        }
        TargetVector<Discussion*> discussionsToApply;
        GetDiscussionsToApplyThisTurn(discussionsToApply);
        for (auto* thisDiscussion : discussionsToApply) {
            Emergency::Instance* pEmergency = EditDiscussionToEmergency(*thisDiscussion);
            if (pEmergency && pEmergency->GetTarget() == PlayerTypes::NO_PLAYER) {
                for (const PlayerTypes* ePlayer = pEmergency->GetMemberPlayers();
                     ePlayer != pEmergency->GetMemberPlayersEnd(); ++ePlayer) {
                    if (thisDiscussion->iPlayerVotes[static_cast<int>(*ePlayer)] == 0)
                        thisDiscussion->iPlayerVotes[static_cast<int>(*ePlayer)] = -1;
                }
                ApplyDiscussion(*thisDiscussion);
                RefundVotes(*thisDiscussion);
            }
        }
    } else if (Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_2)) {
        TargetVector<Discussion*> discussionsToApply;
        GetDiscussionsToApplyThisTurn(discussionsToApply);
        for (auto* thisDiscussion : discussionsToApply) {
            ApplyDiscussion(*thisDiscussion);
            RefundVotes(*thisDiscussion);
        }
    }
}

// Linux XP2 RVA 0x2c4c750
void Manager::ApplyResolution(Resolution& resolution) {
    GameEffects::ArgumentList v_Args;
    GameEffects::Instance* pGameEffects = EditParent()->GetGameEffects();
    GameEffects::ModifierSystem& modifierSystem = pGameEffects->GetModifierSystem();
    auto congressObject = GameEffects::MakeCongressObject();
    v_Args.emplace_back(resolution.GetResolutionTypeString(), resolution.GetTargetTypeString().c_str());
    const auto& effects = Definitions::GetResolutionDefinitions().At(
        static_cast<uint>(resolution.GetResolutionType()))->GetEffects();
    for (const auto& effect : effects) {
        if (resolution.GetSelectedOption() == effect->GetWhichEffect())
            modifierSystem.AttachModifier(congressObject, effect->GetModifierId(), v_Args, true);
    }
}

// Linux XP2 RVA 0x2c4cd30
void Manager::ApplyDiscussion(Discussion& pPolicy) {
    pPolicy.iActivatedTurn = GetParent()->GetCurrentGameTurn();
    int iTotalVotes = 0;
    for (uint i = 0; i < pPolicy.iPlayerVotes.size(); ++i) iTotalVotes += pPolicy.iPlayerVotes[i];
    const Emergency::Instance* pEmergency = DiscussionToEmergency(pPolicy);
    int iMemberVotes = 0;
    if (pEmergency) {
        for (const PlayerTypes* eMember = pEmergency->GetMemberPlayers();
             eMember != pEmergency->GetMemberPlayersEnd(); ++eMember)
            iMemberVotes += std::max(0, pPolicy.iPlayerVotes[static_cast<int>(*eMember)]);
    }
    if (iTotalVotes <= 0 || iMemberVotes == 0) {
        pPolicy.ePassed = 0;
        Emergency::Instance* pEditableEmergency = EditDiscussionToEmergency(pPolicy);
        if (pEditableEmergency) {
            pEditableEmergency->bComplete = true;
            pEditableEmergency->iEndingTurn = pEditableEmergency->iStartingTurn;
        }
        return;
    }

    pPolicy.ePassed = 1;
    Emergency::Instance* pEditableEmergency = EditDiscussionToEmergency(pPolicy);
    if (!pEditableEmergency) return;
    for (uint i = 0; i < pPolicy.iPlayerVotes.size(); ++i) {
        if (pPolicy.iPlayerVotes[i] > 0) continue;
        Emergency::Manager::Edit().RejectEmergency(static_cast<PlayerTypes>(i),
            static_cast<PlayerTypes>(pPolicy.GetTarget()), pEmergency->GetType());
    }
    const auto* const& pEmDef =
        Definitions::GetEmergencyAllianceDefinitions().At(static_cast<uint>(pEmergency->GetType()));
    if (pEmDef) {
        pEditableEmergency->iStartingTurn = GetParent()->GetCurrentGameTurn();
        pEditableEmergency->iEndingTurn = GetParent()->GetCurrentGameTurn() +
            Rules::Economic::Get().AdjustForGameSpeed(
                pEmDef->GetDuration(), static_cast<GameSpeed_ScalingTypes>(0xafc894aa)) + 1;
    }
}

// Linux XP2 RVA 0x2c4cf40
void Manager::RefundVotes(Discussion& pPolicy) {
    auto& pPlayerManager = Player::Manager::GetInstance();
    for (auto ePlayer : pPlayerManager.GetAliveMajorIDs()) {
        if ((pPolicy.ePassed && pPolicy.GetPlayerVotes(ePlayer) > 0) ||
            (!pPolicy.ePassed && pPolicy.GetPlayerVotes(ePlayer) < 0)) continue;
        Player::Congress::Edit(ePlayer).ChangeDiplomaticFavor(
            Rules::Economic::Get().GetFavorCostOfVotes(pPolicy.GetPlayerVotes(ePlayer)), FavorChangeReason::REFUND);
    }
}

// Linux XP2 RVA 0x2c4dc20
bool Manager::GetDiscussionsToVoteOn(DiscussionVector& outputVec,
                                     TargetVector<VotingRestrictionReasons>& eVotingRestrictions,
                                     PlayerTypes choosingPlayer) const {
    outputVec.clear();
    if (Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_1)) {
        for (const auto& disc : m_Discussions.get()) {
            const Emergency::Instance* pEmergency = DiscussionToEmergency(disc);
            if (!pEmergency || pEmergency->bExpired || pEmergency->GetEndingTurn() != -1 ||
                pEmergency->eTarget != PlayerTypes::NO_PLAYER) continue;
            outputVec.push_back(&disc);
            eVotingRestrictions.push_back(static_cast<VotingRestrictionReasons>(0x16032d43));
        }
        return true;
    }
    if (!Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_2)) return false;

    const Player::Instance& cPlayer = Player::Manager::GetInstance().GetPlayer(choosingPlayer);
    for (const auto& disc : m_Discussions.get()) {
        const Emergency::Instance* pEmergency = DiscussionToEmergency(disc);
        if (!pEmergency || pEmergency->bExpired || pEmergency->GetEndingTurn() != -1 ||
            pEmergency->eTarget == PlayerTypes::NO_PLAYER) continue;
        const uint emergencyHash = Definitions::GetEmergencyAllianceDefinitions().At(
            static_cast<uint>(pEmergency->GetType()))->GetTypeHash();
        const auto* pEmergencyXP2Definition = Definitions::GetEmergencyAlliance_XP2Definitions().Find(
            emergencyHash);
        if (!pEmergencyXP2Definition) continue;
        if (!cPlayer.GetDiplomacy().HasMet(pEmergency->GetTarget()) &&
            pEmergency->GetTarget() != choosingPlayer)
            eVotingRestrictions.push_back(static_cast<VotingRestrictionReasons>(0x132c85af));
        else if (pEmergencyXP2Definition->IsHostile() && pEmergency->eTarget == choosingPlayer)
            eVotingRestrictions.push_back(static_cast<VotingRestrictionReasons>(0xe828215b));
        else if (!pEmergency->ContainsPlayerID(choosingPlayer))
            eVotingRestrictions.push_back(static_cast<VotingRestrictionReasons>(0x3b9d34a2));
        else if (!pEmergencyXP2Definition->IsHostile() && pEmergency->eTarget == choosingPlayer)
            eVotingRestrictions.push_back(static_cast<VotingRestrictionReasons>(0x40aeebb6));
        else
            eVotingRestrictions.push_back(static_cast<VotingRestrictionReasons>(0x16032d43));
        outputVec.push_back(&disc);
    }
    return true;
}

} // namespace GameCore::Congress

namespace GameCore::Congress {

uint Manager::ms_uiComponentIndex = ~0u;

// Linux XP2 RVA 0x3c068ac
uint Manager::ms_uiComponentID;

} // namespace GameCore::Congress

#include "AutoVariableBodies.hpp"
