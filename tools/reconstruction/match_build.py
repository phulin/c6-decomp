"""Incremental object code generation for XP2 comparisons, separate from test builds."""
import fcntl
import json
from hashlib import sha256
from pathlib import Path
import re
import shlex
import subprocess
import sys

from check import ROOT, quote, update
from eastl_flags import INCLUDE, eastl_flags

BUILD = ROOT / "target/cpp"
WORK = BUILD / "match"
TREE = ROOT / "target/reconstruction/generated"
DEFAULT_PROFILE = "O1-dwarf"
PROFILES = {
    **{opt: [f"-{opt}"] for opt in ("O0", "O1", "O2", "O3", "Os", "Oz")},
    "O1-no-inline": ["-O1", "-fno-inline"],
    "O1-noalias": ["-O1", "-fno-strict-aliasing"],
    "O1-dwarf": ["-O1", "-fno-strict-aliasing", "-g"],
    "O1-ndebug": ["-O1", "-DNDEBUG"],
    "O1-sse42": ["-O1", "-msse4.2"],
    "O1-inline": ["-O1", "-finline-functions"],
    "O1-threshold0": ["-O1", "-mllvm", "-inline-threshold=0"],
    **{f"O2-neg{n}": ["-O2", "-mllvm", f"-inline-threshold=-{n}"] for n in (5, 15, 40, 100)},
    "O2-threshold0": ["-O2", "-mllvm", "-inline-threshold=0"],
    "O2-threshold25": ["-O2", "-mllvm", "-inline-threshold=25"],
    "O2-no-inline": ["-O2", "-fno-inline"],
    "O2-no-unroll": ["-O2", "-fno-inline", "-fno-unroll-loops"],
    "O2-no-vector": ["-O2", "-fno-inline", "-fno-vectorize", "-fno-slp-vectorize"],
    "O2-no-alias": ["-O2", "-fno-inline", "-fno-strict-aliasing"],
    "O2-restricted": ["-O2", "-fno-inline", "-fno-vectorize", "-fno-slp-vectorize",
                      "-fno-unroll-loops", "-fno-strict-aliasing"],
    "O2-frame": ["-O2", "-fno-omit-frame-pointer"],
    "O2-stack": ["-O2", "-fstack-protector-strong"],
    "O2-sse42": ["-O2", "-msse4.2"],
    "O2-fast": ["-O2", "-ffast-math"],
}
# Entire source files, chosen before measuring matches. Reserve other owners for validation.
CALIBRATION = ("Player/Influence", "Map/Player/Visibility/Instance", "Trade/Manager",
               "Combat/Manager", "Game/Eras", "Definition/Boost")
VALIDATION = ("City/Districts", "Player/Units")


# Additional independent set with frequent source loops to distinguish optimization passes.
LOOPS = ("City/Buildings", "Player/Culture", "City/BuildQueue", "Emergency/Manager",
         "Trade/Graph", "Diplomacy/Session/Instance", "Map/River/RiverDataModel")
LOOP_VALIDATION = ("Reporting/Notification/PlayerNotifications", "Player/Cities",
                   "Congress/Manager", "Map/Feature/Manager", "Map/StartPositioner", "Map/MapAnalysis")


def sample(loops=False):
    first, second = (LOOPS, LOOP_VALIDATION) if loops else (CALIBRATION, VALIDATION)
    return {f"src/GameCore/{name}.cpp": split for split, names in
            [("calibration", first), ("validation", second)] for name in names}


def inline_overlay(overlay, header, inline_get, inline_assign):
    """Expose selected FAutoVariable definitions before any instantiations."""
    original = ROOT / "native/src/FAutoVariableAccess.inl"
    content = original.read_text()
    for enabled, signature in (
        (inline_get, "const T& FAutoVariable<T, Owner>::get() const"),
        (inline_assign, "FAutoVariable<T, Owner>& FAutoVariable<T, Owner>::operator=(const T& rhs)"),
    ):
        if enabled:
            if content.count(signature) != 1:
                raise ValueError(f"expected one definition of {signature}")
            annotated = "__attribute__((always_inline)) " + signature
            if annotated not in content:
                content = content.replace(signature, annotated)
    update(header, content)
    update(overlay, json.dumps({"version": 0, "roots": [
        {"type": "file", "name": str(original), "external-contents": str(header)}]}))


def compiler_options(tree, eastl=INCLUDE, common_text=False):
    wrapper = Path(__file__).with_name("clang6.sh").resolve()
    WORK.mkdir(exist_ok=True)
    options = [str(wrapper), *eastl_flags(BUILD, eastl), "-I" + str(ROOT / "native/src"),
               "-I" + str(tree.resolve() / "include"), "-fPIC", "-ffunction-sections",
               "-fdata-sections", "-fno-color-diagnostics", "-x", "c++"]
    if common_text:
        options.remove("-ffunction-sections")
    return options


def source_contexts(sources, tree, includes=()):
    """Yield each source with the definitions visible in its XP2 translation unit."""
    for source in sources:
        # The original _GameEffects_XP2_All.cpp contains both GetSignals
        # (0x2329200) and its callers, e.g. 0x2375050. With the definition
        # visible Clang can eliminate the unused receiver, even at -O1.
        # These are isolated comparison objects and are never linked.
        context = []
        # Route_Instance.cpp defines AreaInstance::Read before Manager.
        # Its local callbacks precede the sparse portal table helpers
        # reached from RemovePortalAtPlot (0x2bd06c0).
        portal = "GameCore/Map/Route/Portal/AreaInstance.cpp"
        if (source.resolve() == ROOT / "native/src/GameCore/Map/Route/Manager.cpp"
                and portal not in includes):
            context.extend(["-include", portal])
        # XP2 AI/Trade.cpp defines City::HasTradePathTo (246) before
        # Player::ManageTradeRoutes (371), so its cleanup behavior is visible.
        trade_city = "GameCore/AI/Trade/City.cpp"
        if (source.resolve() == ROOT / "native/src/GameCore/AI/Trade/Player.cpp"
                and trade_city not in includes):
            context.extend(["-include", trade_city])
        # CityBuild.cpp contains both BestNetPresentValue (0x1fd5b30,
        # line 838) and its caller AnalyzeTerrain (0x1fd8e00, line 2124).
        # Compile them together to retain the original call context.
        if source.resolve() == ROOT / "native/src/GameCore/AI/CityBuild.cpp":
            for path in ("FAutoVariableCopy.inl", "GameCore/AI/CityPlotEvaluation.cpp"):
                if path not in includes:
                    context.extend(["-include", path])
        # CultureAi.cpp (DWARF unit 0x004389e7) defines both DoOffTurn
        # (0x2030810) and ResolutionAnalyzer::Execute (0x202b640).
        # Execute ignores the thread ID, omitted at the call at 0x2030da6.
        analyzer = "GameCore/AI/ResolutionAnalyzer.cpp"
        if (source.resolve() == ROOT / "native/src/GameCore/AI/CultureAi.cpp"
                and analyzer not in includes):
            context.extend(["-include", analyzer])
        # Culture_GreatWorks.cpp defines CanCombine (0x2054730, line 252)
        # before operator+ (0x20548a0) and Execute (0x2054d10, line 349).
        combo = "GameCore/AI/GreatWorkComboInfoCombine.cpp"
        if source.resolve() in {
                ROOT / "native/src/GameCore/AI/CultureAi_GreatWorks.cpp",
                ROOT / "native/src/GameCore/AI/GreatWorkComboInfo.cpp",
        } and combo not in includes:
            context.extend(["-include", combo])
        # CultureAi.cpp defines Initialize (0x202b440, line 724)
        # before RockBandAnalyzer::Execute (0x202b6d0, line 849).
        analysis = "GameCore/AI/RockBandAnalysis.cpp"
        if (source.resolve() == ROOT / "native/src/GameCore/AI/RockBandAnalyzer.cpp"
                and analysis not in includes):
            context.extend(["-include", analysis])
        # XP2 Operation.cpp (DWARF unit 0x012e1418) defines OperationTeam's
        # IsFullStrengfth (0x215e410) alongside IsFullStrength (0x2163060).
        # Clang omits the unused player argument when it sees both bodies.
        # UpdateUnits (0x2162df5) and UpdateEnemyInfo (0x2162805) inline
        # FAutoVariable.h:462. Expose arithmetic before Operation.hpp first
        # instantiates the operation's auto variables in OperationTeam.cpp.
        team = "GameCore/AI/Operation/OperationTeam.cpp"
        # Operation.cpp emits PlotXToX(PlotCoord const&) at 0x2166b00.
        # The battle line calculations at 0x21604b0 see the definition.
        # OperationSupport.cpp also sees it at 0x26fa1d0 + 0x69a and + 0x6b7.
        hexspace = "GameCore/Map/Hexspace/Functions.cpp"
        if (source.resolve() in (ROOT / "native/src" / team,
                                 ROOT / "native/src/GameCore/AI/BehaviorTree/OperationMoveNode.cpp",
                                 ROOT / "native/src/GameCore/AI/Operation/Operation.cpp")
                and hexspace not in includes):
            context.extend(["-include", hexspace])
        if (source.resolve() == ROOT / "native/src/GameCore/AI/Operation/Operation.cpp"
                and team not in includes):
            if "FAutoVariableArithmetic.inl" not in includes:
                context.extend(["-include", "FAutoVariableArithmetic.inl"])
            context.extend(["-include", team])
        # The Barbarian unity build sees the archived owner read before
        # GetOwner at 0x2827d6c and the character pointer conversion before
        # c_str at 0x2830412. This determines the exception cleanup order.
        for consumer, accessor in (("Instance.cpp", "GameCore/Unit/ArchivedOwner.inl"),
                                   ("Manager.cpp", "Types/CharPointer.inl")):
            if (source.resolve() == ROOT / "native/src/GameCore/Barbarian" / consumer
                    and accessor not in includes):
                context.extend(["-include", accessor])
        # Unit_Instance.h:542 and :587 read archived integers. Share the
        # instantiation for the tribe index at Tactical.cpp:1628 (0x21993ab)
        # and unit damage at Combat_Manager.cpp:2044 (0x28cfd2b).
        unit_int = "GameCore/Unit/ArchivedInt.cpp"
        if (source.resolve() in (ROOT / "native/src/GameCore/AI/Tactical.cpp",
                                 ROOT / "native/src/GameCore/Combat/Manager.cpp")
                and unit_int not in includes):
            context.extend(["-include", unit_int])
        # Tactical.cpp:113 constructs the callbacks (0x2195b40) in the
        # same translation unit, without a cleanup at 0x21958f3.
        # The UnitID temporary in ExecuteLeaderFormationMoves (0x219fb79)
        # also has no cleanup when both weak constructors are visible.
        callbacks = "GameCore/AI/TacticalAiControlCallbacks.cpp"
        if (source.resolve() == ROOT / "native/src/GameCore/AI/Tactical.cpp"
                and callbacks not in includes):
            for path in ("FAutoVariableAccess.inl", callbacks, "GameCore/Player/UnitID.cpp",
                         "GameCore/Player/ComponentIDConstructors.cpp"):
                if path not in includes:
                    context.extend(["-include", path])
        # GameAttribute.h:462 and :467 define the weak constructor
        # (0x2126a00) and Value (0x1fe53a0). DoBuilds (0x284dea0) sees
        # both definitions in XP2, including the constructor's cleanup.
        if (source.resolve() == ROOT / "native/src/GameCore/City/BuildQueue.cpp"
                and "GameAttribute.cpp" not in includes):
            context.extend(["-include", "GameAttribute.cpp"])
        # City_CulturalIdentity.cpp (DWARF unit 0x06714556) contains the
        # trade route lambda (0x2875b90) before the governor visitor
        # (0x2876440). Make the accessors visible before Trade instantiates
        # the city's FAutoVariable members.
        trade = "GameCore/City/CulturalIdentity/Trade.cpp"
        if (source.resolve() == ROOT / "native/src/GameCore/City/CulturalIdentity.cpp"
                and trade not in includes):
            if "FAutoVariableAccess.inl" not in includes:
                context.extend(["-include", "FAutoVariableAccess.inl"])
            context.extend(["-include", trade])
        # IInstance::GetID (0x2021490) is defined in Unit_IInstance.h:64.
        # In RansomClan::Start the visible getter lets Clang form the
        # UnitList address before calling GetID at 0x26a6779.
        unit_instance = "GameCore/Unit/IInstance.cpp"
        if (source.resolve() == ROOT / "native/src/GameCore/Player/Operations/RansomClan.cpp"
                and unit_instance not in includes):
            context.extend(["-include", unit_instance])
        # The district reader (0x2884a90) immediately precedes InitializeLists
        # (0x2884c20). Its call at 0x2884aac omits the unused receiver.
        districts = "GameCore/City/Districts.cpp"
        if (source.resolve() == ROOT / "native/src/Serialization/GameCore/City/Districts.cpp"
                and districts not in includes):
            context.extend(["-include", districts])
        # CreateDualGraph (0x2cf3e70) shares MapAnalysis's file-local
        # CircumCircleFunc. Its address is PC-relative in the original.
        analysis = "GameCore/Map/MapAnalysis.cpp"
        if (source.resolve() == ROOT / "native/src/GameCore/Map/MergeRegion.cpp"
                and analysis not in includes):
            context.extend(["-include", analysis])
        standalone_plot_resource_requirement = (
            source.resolve() == ROOT / "native/src/GameEffects/Requirements/PlotImprovedResourceClassTypeMatches.cpp")
        # CityCommand::Init assigns a ComponentID (0x1fcd6d0). The XP2
        # constructor at 0x2d21070 sees the nonthrowing assignment and
        # tail-calls Init after constructing its request member.
        # ObjectPairing's Manager and GetParent also see the constructors
        # in GameCore_PlayerComponentID.h:143-144. At 0x2696bb0 the
        # default constructor needs no exception path to abort the guard.
        # Map::Instance also sees ComponentID's inline bodies. Its LSDA
        # skips the constructor and GetBits at 0x2a477b4 and 0x2a477bc,
        # then resumes cleanup coverage for FAutoArchive::SetID.
        # ExpelOptions is inline. At 0x2882f20 the XP2 LSDA starts
        # cleanup at +0x29 (Clear), after both ComponentID constructors.
        # CityOperation (0x2d21610) also sees the default constructor.
        # BaseQuest::StartQuest and CompleteQuest (0x2c95310, 0x2c95530)
        # construct the notification player ID without a cleanup edge.
        # Trade::Manager (0x2c05300) sees the player constructor and
        # GetBits, but its generated CityID assignments call through
        # to the base assignment without tail-call optimization.
        # The game component constructors likewise have no cleanup for
        # ComponentID or GetBits before FAutoArchive::SetID (e.g. Religion
        # at 0x2a15d60 and Techs at 0x2a2c6c0).
        if (source.resolve() in (ROOT / "native/src/GameCore/City/Placement.cpp",
                                 ROOT / "native/src/GameCore/Quests/Logic/BaseQuest.cpp",
                                 ROOT / "native/src/GameCore/Game/Climate/ClimateData.cpp",
                                 ROOT / "native/src/GameCore/Game/Climate/Manager.cpp",
                                 ROOT / "native/src/GameCore/Game/GreatPeople.cpp",
                                 # Culture, economic, quest, history and park
                                 # initialization also construct the archive ID
                                 # before entering their first cleanup range.
                                 ROOT / "native/src/GameCore/Congress/Manager.cpp",
                                 ROOT / "native/src/GameCore/Game/Culture.cpp",
                                 ROOT / "native/src/GameCore/Game/Economic/Manager.cpp",
                                 ROOT / "native/src/GameCore/Quests/Manager.cpp",
                                 ROOT / "native/src/GameCore/Game/History/Manager.cpp",
                                 ROOT / "native/src/GameCore/Game/Instance.cpp",
                                 ROOT / "native/src/GameCore/Game/NationalParks.cpp",
                                 ROOT / "native/src/GameCore/Game/NameManager.cpp",
                                 ROOT / "native/src/GameCore/Game/RandomEvents.cpp",
                                 ROOT / "native/src/GameCore/Game/Religion.cpp",
                                 ROOT / "native/src/GameCore/Game/SecretSocietyManager.cpp",
                                 ROOT / "native/src/GameCore/Game/Techs.cpp",
                                 ROOT / "native/src/GameCore/Trade/Manager.cpp",
                                 ROOT / "native/src/GameCore/Trade/Graph.cpp",
                                 ROOT / "native/src/GameCore/Messages/CityOperation.cpp",
                                 ROOT / "native/src/GameCore/Map/Instance.cpp",
                                 ROOT / "native/src/GameCore/Messages/CityCommand.cpp",
                                 ROOT / "native/src/GameCore/ObjectPairing/Manager.cpp")
                and "GameCore/Player/ComponentID.cpp" not in includes):
            context.extend(["-include", "GameCore/Player/ComponentID.cpp"])
        # Game_EconomicManager.cpp:723,785,822 uses the weak CityID
        # constructor from GameCore_PlayerComponentID.h:290. The same
        # storage register reaches both CityID and GetPurchasedPlots.
        if (source.resolve() == ROOT / "native/src/GameCore/Game/Economic/Manager.cpp"
                and "GameCore/Player/CityID.cpp" not in includes):
            context.extend(["-include", "GameCore/Player/CityID.cpp"])
        # GameCore_PlayerComponentID.h defines both ID constructors. While
        # iterating purchased plots (0x2b6e4f4), XP2 sees the base constructor
        # as well as CityID. Keep the standalone definitions for other callers.
        if source.resolve() == ROOT / "native/src/GameCore/Player/Resources.cpp":
            for path in ("GameCore/Player/CityID.cpp", "GameCore/Player/ComponentIDConstructors.cpp"):
                if path not in includes:
                    context.extend(["-include", path])
        # CollectTargets (0x21a9160) sees the weak ID and exploration
        # constructors. Its exception table skips those calls. GetBits
        # is still opaque in Targets::InitArchive (0x21a8570).
        if source.resolve() == ROOT / "native/src/GameCore/AI/Targets.cpp":
            for path in ("GameCore/Player/ComponentIDConstructors.cpp", "GameCore/Player/UnitID.cpp",
                         "GameCore/AI/ExplorationInfo.cpp"):
                if path not in includes:
                    context.extend(["-include", path])
        # PlayerAllowances::Set (0x29652d0) belongs to the capabilities
        # unit. Its call at 0x29655fb has no cleanup edge.
        allowances = "GameCore/Game/Capabilities/PlayerAllowances.cpp"
        if (source.resolve() == ROOT / "native/src/GameCore/Game/Capabilities/Manager.cpp"
                and allowances not in includes):
            context.extend(["-include", allowances])
        # The default DroughtID at 0x296a120 also sees its default
        # base constructor. Neither needs an unwind edge.
        drought = "GameCore/DroughtID.cpp"
        if (source.resolve() == ROOT / "native/src/GameCore/Game/Climate/ClimateData.cpp"
                and drought not in includes):
            context.extend(["-include", drought])
        # XP2 sees the SetFailureAction body at 0x2bf1090 while
        # passing the same ExpelOptions to ExpelFromCity at 0x2bf0750.
        expel = "GameCore/Rules/Placement/ExpelOptions.cpp"
        if (source.resolve() == ROOT / "native/src/GameCore/Rules/Placement/Instance.cpp"
                and expel not in includes):
            context.extend(["-include", expel])
        # CreateTempRoute (0x2c0ab70) sees the default UnitID constructor
        # when initializing its temporary route.
        unit_id = "GameCore/Player/UnitID.cpp"
        if source.resolve() == ROOT / "native/src/GameCore/Trade/Manager.cpp" and unit_id not in includes:
            context.extend(["-include", unit_id])
        # Trade_Graph.cpp defines Edge::GetAutoArchive (0x2bf9570)
        # alongside Graph::CreateEdge (0x2bfbc80).
        edge = "GameCore/Trade/Edge.cpp"
        # The same unit defines PathfinderCachingJob::Initialize at
        # line 478. UpdatePaths (0x2bfb180, line 1265) has no cleanup
        # for Initialize and omits the unused thread ID for Execute.
        if source.resolve() == ROOT / "native/src/GameCore/Trade/Graph.cpp":
            for path in (edge, "GameCore/Trade/PathfinderCachingJob.cpp"):
                if path not in includes:
                    context.extend(["-include", path])
        # The action vector and handler both come from DiplomaticActions.cpp.
        # At 0x208642f the callee (0x2085ad0) ignores the thread ID.
        handler = "GameCore/AI/DiplomaticActionHandler.cpp"
        if (source.resolve() == ROOT / "native/src/GameCore/AI/ActionEvalVector.cpp"
                and handler not in includes):
            context.extend(["-include", handler])
        # In XP2 DiplomaticActions.cpp (DWARF unit 0x0071fb23), the
        # callbacks at 0x2092710, 0x2092820 and 0x2092920 can see that
        # SurpriseWarEvaluator ignores its WarTypes argument.
        surprise = "GameCore/AI/SurpriseWarEvaluator.cpp"
        if (source.resolve() == ROOT / "native/src/GameCore/AI/DiplomaticActionEvaluators.cpp"
                and surprise not in includes):
            context.extend(["-include", surprise])
        # Deal_Item_Agreements.cpp also defines the agreement methods
        # at 0x2c6bf10 used by CreatePossible (0x2c6c0f0).
        agreements = "GameCore/Diplomacy/Deal/Item/AgreementsMethods.cpp"
        if (source.resolve() == ROOT / "native/src/GameCore/Diplomacy/Deal/Item/Agreements.cpp"
                and agreements not in includes):
            context.extend(["-include", agreements])
        # Both knapsack specializations in CanBuildDeal (0x20677f0,
        # 0x2067b30) see the DealItemEval methods in Diplomatic.cpp.
        item = "GameCore/AI/DealItemEval.cpp"
        if (source.resolve() == ROOT / "native/src/GameCore/AI/Diplomatic.cpp"
                and item not in includes):
            context.extend(["-include", item])
        # DiplomaticActions.cpp defines GetThreatValue (0x20849e0) and
        # ProposeDealEvaluator::Desirability (0x208a8b0). Clang omits the
        # unused player argument when compiling the two together.
        diplomatic = "GameCore/AI/DiplomaticActions.cpp"
        if (source.resolve() == ROOT / "native/src/GameCore/AI/ProposeDealEvaluator.cpp"
                and diplomatic not in includes):
            context.extend(["-include", diplomatic])
        # The same XP2 unit defines PeaceDealValue at 0x2086db0. Seeing
        # the unused diplomacy argument eliminates redundant zeroing in
        # the proposal paths at 0x20879d0 and 0x208ab70.
        ai_functions = "GameCore/AI/Functions.cpp"
        if (source.resolve() in (ROOT / "native/src/GameCore/AI/ProposePeaceEvaluator.cpp",
                                 ROOT / "native/src/GameCore/AI/ProposeDealEvaluator.cpp")
                and ai_functions not in includes):
            context.extend(["-include", ai_functions])
        # GameEffectAnalyzers.cpp instantiates the unit lookup in Find
        # at 0x20c3e50 before the At call at 0x20cf4b8. The latter has
        # no exception cleanup in XP2.
        entry = "GameCore/AI/AdjustBlockUnitEntryEffect.cpp"
        if (source.resolve() == ROOT / "native/src/GameCore/AI/AdjustUnitProductionEffect.cpp"
                and entry not in includes):
            context.extend(["-include", entry])
        # BarbarianManagement.cpp defines BarbarianRecruiter at lines 57
        # and 66 before the recruit node at line 209. The node (0x26b2ac0)
        # sees the constructor and GetNeededUnitTags during EH generation.
        recruiter = "GameCore/AI/BehaviorTree/BarbarianRecruiter.cpp"
        if (source.resolve() == ROOT / "native/src/GameCore/AI/BehaviorTree/BarbarianRecruitNode.cpp"
                and recruiter not in includes):
            context.extend(["-include", recruiter])
        # OperationCityAttack.cpp defines the city attack filter before
        # the airstrike filter at line 363, in the same translation unit.
        attack_city = "GameCore/AI/BehaviorTree/OperationAttackCityNode.cpp"
        if (source.resolve() == ROOT / "native/src/GameCore/AI/BehaviorTree/OperationAirstrikeCityNode.cpp"
                and attack_city not in includes):
            context.extend(["-include", attack_city])
        # Homeland.cpp and BtMoveUnit.cpp see equality (0x1fe29c0) before
        # instantiating operator!= (0x2127f00). In particular the call at
        # 0x26d8b28 has no cleanup. Share a single explicit instantiation.
        equality = "GameCore/TPlotCoord2.cpp"
        if (source.resolve() in (ROOT / "native/src/GameCore/AI/Homeland.cpp",
                                 ROOT / "native/src/GameCore/AI/BehaviorTree/OperationAirstrikeCityNode.cpp",
                                 ROOT / "native/src/GameCore/AI/BehaviorTree/MoveUnitNode.cpp",
                                 ROOT / "native/src/GameCore/AI/BehaviorTree/MakeFormationNode.cpp")
                and equality not in includes):
            context.extend(["-include", equality])
        # BtMoveUnit.cpp defines MoveUnitNode::Execute (0x26d8880, line 217)
        # before MakeFormationNode::Execute (0x26d9e20, line 653). The latter
        # sees the earlier coordinate comparison instantiations.
        move_unit = "GameCore/AI/BehaviorTree/MoveUnitNode.cpp"
        if (source.resolve() == ROOT / "native/src/GameCore/AI/BehaviorTree/MakeFormationNode.cpp"
                and move_unit not in includes):
            context.extend(["-include", move_unit])
        # Both site record constructors are visible during the moment loop
        # and candidate sort preparation at 0x295f060.
        if source.resolve() == ROOT / "native/src/GameCore/Game/Archaeology.cpp":
            for record in ("GameCore/Game/TempArchaeologicalRecord.cpp",
                           "GameCore/Game/TempVectorRecord.cpp"):
                if record not in includes:
                    context.extend(["-include", record])
        # Fractal_Instance.cpp defines EstimateDirection (0x2d32a60)
        # at line 20. RidgeBuilder sees its body at line 514.
        fractal = "GameCore/Fractal/Functions.cpp"
        if (source.resolve() == ROOT / "native/src/GameCore/Fractal/Instance.cpp"
                and fractal not in includes):
            context.extend(["-include", fractal])
        # PlotCoord's inline definitions occur in multiple XP2 units. Both
        # SecretSociety constructors (0x2dcbe30, 0x2dcbea0) see the body of
        # SetInvalid, so the vector cleanup path for that call is absent.
        # The portal closures also copy PlotCoord without a throwing path
        # in the std::function constructors at 0x23cca80 and 0x23ccb90.
        # At 0x2c15fae the Espionage constructor also tail-calls the
        # nonthrowing PlotCoord constructor after constructing both vectors.
        # The camp-distance callback at 0x2831600 also copies PlotCoord
        # into the heap closure without a cleanup edge after allocation.
        # InfluenceMap's district callback at 0x2141d10 does the same
        # through its generated move constructor at 0x21427c0.
        # NearestCityJob (0x26d8130) constructs its PlotCoord without
        # an unwind edge to Platform::Job::~Job. ProtectUnitNode (0x26d8f30)
        # and MakeFormationNode (0x26d9e20 + 0x143) also see the constructor.
        # At 0x21676d0 the OperationTeam copy keeps its FormationPairs
        # vector alive across six PlotCoord copies without cleanup edges.
        # CityLocationMatches (0x2377770) has no cleanup for construction
        # at +0x1a or the subsequent IsValid call at +0xcf.
        # The XP1 spy CanStart paths (e.g. 0x2dbe290 and 0x2dc09d0)
        # see the PlotCoord copy constructor and its base initializer.
        # SwapUnits::Start (0x2db7800) likewise sees both constructors.
        # The garrison node (0x26f6360) constructs its local coordinate
        # at +0x43b without cleanup. The attack node has different coverage.
        # ExecuteForcedUnitRebase (0x2bef910) copies its destination
        # without cleanup at the PlotCoord copy constructor.
        # AttemptDiscoverSociety (0x2dccb90) sees the coordinate copy
        # constructor at +0x37f. JoinSociety (0x2dcd310) and OnGameEraChanged
        # (0x2dcda30) keep cleanup edges for the default constructor.
        societies = ROOT / "native/src/GameCore/Game/SecretSocietyManager.cpp"
        if (source.resolve() in (societies, ROOT / "native/src/GameCore/Game/SecretSociety.cpp",
                                 # DesignatePark copies its base tile into the
                                 # construction signal at 0x2a05142.
                                 ROOT / "native/src/GameCore/Game/NationalParks.cpp",
                                 # The second moment at 0x29e2c89 constructs its
                                 # coordinate without an unwind edge.
                                 ROOT / "native/src/GameCore/Game/History/OnPlayersMet/Functions.cpp",
                                 # AnnexPlot copies coordinates for city ownership and expulsion
                                 # at 0x2880641, 0x2880696 and 0x28807e9 (City_Culture.cpp).
                                 ROOT / "native/src/GameCore/City/Culture.cpp",
                                 ROOT / "native/src/GameEffects/Requirements/CityLocationMatches.cpp",
                                 # CityBuild.cpp emits the PlotCoord copy and (int, int)
                                 # constructors at 0x1fe4d10 and 0x1fe6b30.
                                 ROOT / "native/src/GameCore/AI/CityBuild.cpp",
                                 # PlotBuilderResourceGrab (0x2139dd0) copies the
                                 # unit location into the callback without cleanup.
                                 ROOT / "native/src/GameCore/AI/Homeland.cpp",
                                 ROOT / "native/src/GameCore/AI/InfluenceMap.cpp",
                                 # ExecuteIndex in InfluenceMap.cpp (0x2142b40) copies
                                 # coordinates at +0x216 and +0x58b without cleanup.
                                 ROOT / "native/src/GameCore/AI/UnitInfluenceJob.cpp",
                                 ROOT / "native/src/GameCore/AI/Military.cpp",
                                 ROOT / "native/src/GameCore/AI/Operation/Operation.cpp",
                                 ROOT / "native/src/GameCore/AI/BehaviorTree/NearestCityJob.cpp",
                                 ROOT / "native/src/GameCore/AI/BehaviorTree/OperationGarrisonCityNode.cpp",
                                 ROOT / "native/src/GameCore/AI/BehaviorTree/ProtectUnitNode.cpp",
                                 ROOT / "native/src/GameCore/AI/BehaviorTree/MakeFormationNode.cpp",
                                 ROOT / "native/src/GameCore/Rules/Placement/Instance.cpp",
                                 # DoCultureBombAt (0x2be46c0) creates the
                                 # tile record at +0x11f without a cleanup
                                 # and copies its location at +0x17e.
                                 ROOT / "native/src/GameCore/Rules/Economic/Instance.cpp",
                                 # GetConcertResult (0x2bf3690) copies the
                                 # band's position without an unwind edge.
                                 ROOT / "native/src/GameCore/Rules/Tourism.cpp",
                                 ROOT / "native/src/GameCore/Barbarian/Manager.cpp",
                                 # ChangeOwner (0x26af340) and city destruction
                                 # (0x2a591e0) construct a coordinate without
                                 # an unwind edge in the original object.
                                 ROOT / "native/src/GameCore/Unit/Manager.cpp",
                                 ROOT / "native/src/GameCore/Player/Cities.cpp",
                                 # Both expulsion paths construct their
                                 # location without a cleanup at +0xf5 / +0xed.
                                 ROOT / "native/src/GameCore/Player/Diplomacy.cpp",
                                 # Movement constructs the normalized point and invalid
                                 # paradrop point without cleanup (+0x970, +0x776).
                                 ROOT / "native/src/GameCore/AI/BehaviorTree/OperationMoveNode.cpp",
                                 # Route construction (0x2bce500) and the move
                                 # to safety (0x219fe60) see coordinate copies.
                                 ROOT / "native/src/GameCore/AI/Tactical.cpp",
                                 ROOT / "native/src/GameCore/Map/Route/Builder.cpp",
                                 # EruptVolcano (0x2dd4d20) copies a coordinate
                                 # at +0x280 without a cleanup edge.
                                 ROOT / "native/src/GameCore/Map/Feature/Manager.cpp",
                                 ROOT / "native/src/GameCore/Map/Terrain/CoastalLowlandDataHandler.cpp",
                                 ROOT / "native/src/GameCore/Unit/Espionage.cpp",
                                 # Both formation commands copy the siege location
                                 # twice within one cleanup range (0x2d81562, 0x2d825c2).
                                 ROOT / "native/src/GameCore/Unit/Commands/FormArmy.cpp",
                                 ROOT / "native/src/GameCore/Unit/Commands/FormCorps.cpp",
                                 ROOT / "native/src/GameCore/Unit/Operations/SpyZombify.cpp",
                                 ROOT / "native/src/GameCore/Unit/Operations/SwapUnits.cpp",
                                 ROOT / "native/src/GameCore/Unit/Operations/XP1/SpyCounterspy.cpp",
                                 ROOT / "native/src/GameCore/Unit/Operations/XP1/SpyDisruptRocketry.cpp",
                                 ROOT / "native/src/GameCore/Unit/Operations/XP1/SpyGreatWorkHeist.cpp",
                                 ROOT / "native/src/GameCore/Unit/Operations/XP1/SpyRecruitPartisans.cpp",
                                 ROOT / "native/src/GameCore/Unit/Operations/XP1/SpySabotageProduction.cpp",
                                 ROOT / "native/src/GameCore/Unit/Operations/XP1/SpySiphonFunds.cpp",
                                 ROOT / "native/src/GameCore/Unit/Operations/XP1/SpyStealTechBoost.cpp",
                                 ROOT / "native/src/GameCore/Unit/Operations/XP2/BuildImprovementAdjacent.cpp",
                                 ROOT / "native/src/GameEffects/Effects/AddMountainPortal.cpp")
                and "GameCore/PlotCoord.cpp" not in includes):
            context.extend(["-include", "GameCore/PlotCoord.cpp"])
        # Trade clears coordinates at city destruction (0x2c0c2d0),
        # but its other route updates do not see the fixed-point
        # operations used in the coordinate template instantiations.
        # CheckNewPurchases (0x2b5f550) sees the weak default constructor
        # in GameCoreTypes.h:2688 at both faith notification calls.
        invalid = "GameCore/PlotCoordInvalid.cpp"
        if (("GameCore/PlotCoord.cpp" in context or "GameCore/PlotCoord.cpp" in includes
             # Project valuation constructs two invalid building locations without
             # a cleanup edge at 0x21cbfd0 + 0x9a4 and + 0xaa4.
             or source.resolve() == ROOT / "native/src/GameCore/AI/ValueManager.cpp"
             # The loyalty visitor's std::function constructor (0x2875760)
             # deletes its allocation if moving the captured coordinate throws.
             or source.resolve() == ROOT / "native/src/GameCore/City/CulturalIdentity.cpp"
             # UnitDeath (0x2373150) constructs m_PlotID without cleanup.
             or source.resolve() == ROOT / "native/src/GameEffects/Objects/UnitDeath.cpp"
             # CityAttackUnitsNode (0x26ddf50) constructs attackPos without a cleanup edge.
             or source.resolve() == ROOT / "native/src/GameCore/AI/BehaviorTree/CityAttackUnitsNode.cpp"
             # OperationAttack.cpp creates the fallback destination at 0x26f41cf.
             or source.resolve() == ROOT / "native/src/GameCore/AI/BehaviorTree/OperationProtectUnits.cpp"
             # Siege planning (0x26f7690 + 0x264) constructs adjacentLocation here.
             or source.resolve() == ROOT / "native/src/GameCore/AI/BehaviorTree/OperationSiegeCityNode.cpp"
             or source.resolve() == ROOT / "native/src/GameCore/Trade/Manager.cpp"
             or source.resolve() == ROOT / "native/src/GameCore/Player/Religion.cpp")
                # GetBestQueueItems (0x1fdfed0) and PlotFirstTurnSettlerMoves (0x2136150)
                # can unwind through the default constructor.
                and source.resolve() not in (societies, ROOT / "native/src/GameCore/AI/CityBuild.cpp",
                                              ROOT / "native/src/GameCore/AI/Homeland.cpp")
                and invalid not in includes and source.name != "PlotCoordInvalid.cpp"):
            context.extend(["-include", invalid])
        # ChooseForRecruiting (Operation.cpp:969,971) sees both copies
        # of the filter origin. OperationTeam construction (0x215e180)
        # still has cleanup edges for the default coordinate constructor.
        if (source.resolve() == ROOT / "native/src/GameCore/AI/Operation/OperationTeam.cpp"
                and "GameCore/PlotCoord.cpp" not in includes):
            context.extend(["-include", "GameCore/PlotCoord.cpp"])
        # XP2 compiles this requirement as its own DWARF unit at 0x2641540.
        # Keep its callees opaque: visible GetSignals drops `this`, while the
        # ArgumentProcessor unit shifts its callback closure ordinals.
        if (source.resolve().is_relative_to(ROOT / "native/src/GameEffects")
                and not standalone_plot_resource_requirement
                and "GameEffects.GetSignals(" in source.read_text()):
            context = ["-include", "GameEffects/Instance.cpp"]
            # GetGame (0x1fcc320) is defined in Context_Globals.h. GetMap
            # (0x290b8a0) lives in Context_Globals.cpp and must stay opaque
            # here, e.g. at 0x238c9d0. GetSignals (0x1fe3900) is a header
            # getter visible in the original game effects compilation unit.
            body = source.read_text()
            # Only the signal accessors belong here. Pulling in the game
            # destructor also emits every signal destructor in subscribers.
            # Weak captures also require the nonthrowing getter during
            # subscription (0x2386840, 0x23b0970).
            if ("ArgumentProcessor " in body or "std::weak_ptr<" in body
                    or re.search(r"\bauto owner = GetOwner\(\);", body)):
                if "GameCore/Game/Signals.cpp" not in includes:
                    context.extend(["-include", "GameCore/Game/Signals.cpp"])
        # GetGameEventHandler is in that same GameEffects unity source.
        # Its getter is visible when Clang schedules the virtual unit ID
        # lookup before the handler call at 0x238bf39 and 0x238bfb9.
        if (source.resolve().is_relative_to(ROOT / "native/src/GameEffects")
                and "GameEffects.GetGameEventHandler(" in source.read_text()
                and "GameEffects/Instance.cpp" not in includes
                and "GameEffects/Instance.cpp" not in context):
            context.extend(["-include", "GameEffects/Instance.cpp"])
        # The same unity source exposes GetModifierSystem during modifier
        # attachment. At 0x23d92a0 the first cleanup starts after the getter.
        # AttachUnitModifier::Remove (0x23aba50) also sees it during the
        # search through the attached modifiers.
        if (source.resolve().parent == ROOT / "native/src/GameEffects/Effects"
                and source.name.startswith(("AttachModifier", "AttachUnitModifier"))
                and "GetModifierSystem(" in source.read_text()
                and "GameEffects/Instance.cpp" not in includes
                and "GameEffects/Instance.cpp" not in context):
            context.extend(["-include", "GameEffects/Instance.cpp"])
        # The shared argument function registry lives in _GameEffects_XP2_All.cpp.
        # GetArgumentDependencies (0x23262a0) and ProcessNumeric (0x2326530)
        # use the address of the static vector after calling GetFunctions.
        if (source.resolve() == ROOT / "native/src/GameEffects/ArgumentProcessor.cpp"
                and "GameEffects/ArgumentFunction.cpp" not in includes):
            context.extend(["-include", "GameEffects/ArgumentFunction.cpp"])
        # _GameEffects_XP2_All.cpp has the getter (0x2329280) and
        # GetDynamicModifiers (0x232eed0) in the same unit as Initialize
        # (0x232eca0). The database query does not use its receiver.
        if source.resolve() == ROOT / "native/src/GameEffects/ModifierLibrary.cpp":
            for path in ("GameEffects/Instance.cpp", "GameEffects/DatabaseUtility.cpp"):
                if path not in includes and path not in context:
                    context.extend(["-include", path])
        # WorldBuilder_Mod_Manager.cpp defines these constructors in the
        # same unit. With both bodies visible, the final construction at
        # 0x2d67ca0 needs no cleanup for WorldBuilderSettings.
        if source.resolve() == ROOT / "native/src/GameCore/WorldBuilder/Mod/Manager.cpp":
            for path in ("GameCore/WorldBuilder/Mod/CommonData.cpp",
                         "GameCore/WorldBuilder/Mod/LocalizationStringTable.cpp"):
                if path not in includes:
                    context.extend(["-include", path])
        # Cache_Player_Techs.cpp contains Values (0x27ecba0) and Variants1
        # (0x27ecd80). The call at 0x27ecc2f has no GameAttribute cleanup.
        variants = "GameCore/PlayerTechs/Reflection/Variants1.cpp"
        if (source.resolve() == ROOT / "native/src/GameCore/Cache/Player/Techs.cpp"
                and variants not in includes):
            context.extend(["-include", variants])
        # The same owner read instantiation as in OpponentWasKilled
        # is visible to UnitDeath and Great Person action modifiers
        # (0x23732b3, 0x23e54ae) in _GameEffects_XP2_All.cpp.
        modifier = "GameEffects/Effects/AttachUnitModifier.cpp"
        if (source.resolve() in {ROOT / "native/src/GameEffects/Objects/UnitDeath.cpp",
                                 ROOT / "native/src/GameEffects/GameEventHandler.cpp"}
                and modifier not in includes):
            context.extend(["-include", modifier])
        # The game effects unity build also sees the Instance accessors
        # and log priority getter. Their nonthrowing bodies affect cleanup
        # at 0x23de346 and in the modifier attachment loops (0x23e2fc0).
        # At 0x262ae50 the allocator sees the nonthrowing two-string
        # ArgumentDefinition constructor and omits its exception cleanup.
        if source.resolve() == ROOT / "native/src/GameEffects/GameEventHandler.cpp":
            # PlotUnitFlanked iterates a copy before the const iterator
            # at 0x23e591d reads the same component ID pointer.
            for path in ("GameEffects/Requirements/PlotUnitFlanked.cpp",
                         "GameCore/Game/Signals.cpp", "GameEffects/ArgumentDefinition.cpp",
                         "GameEffects/Instance.cpp",
                         "GameEffects/Logging/Functions.cpp", "GameEffects/ObjectPool.cpp"):
                if path not in includes and path not in context:
                    context.extend(["-include", path])
        # The same unity source puts GetObjectPool (0x23289e0) and
        # Validation::PreInit_Database_CheckDynamicModifiers (0x2328ad0)
        # beside Instance::Initialize (0x2328480). Its two GetSignals
        # accessors also see the header-defined game getter (0x1fe3900).
        # Its constructor (0x23282d0) omits cleanup for the three provider
        # constructors. The destructor (0x23284e0) likewise sees the clear
        # operations in both systems in the original unity translation unit.
        if source.resolve() == ROOT / "native/src/GameEffects/Instance.cpp":
            # The allocator at 0x25e0070 also sees the five-string
            # ArgumentDefinition constructor (0x2325dd0) in this unit.
            for path in ("GameEffects/ArgumentDefinition.cpp", "GameEffects/DatabaseUtility.cpp",
                         "GameEffects/MetaDataProvider.cpp",
                         "GameEffects/TextProvider.cpp", "GameEffects/ModifierSystem.cpp",
                         "GameEffects/RequirementSystem.cpp",
                         "GameEffects/Validation.cpp", "GameEffects/ObjectPool.cpp",
                         "GameCore/Game/Signals.cpp"):
                if path not in includes:
                    context.extend(["-include", path])
        # The parameter constructors are visible to requirement creation
        # at 0x2332844 and 0x2336b97 in _GameEffects_XP2_All.cpp.
        if source.resolve() == ROOT / "native/src/GameEffects/RequirementSystem.cpp":
            for path in ("GameEffects/RequirementParameters.cpp", "GameEffects/RequirementSetParameters.cpp"):
                if path not in includes:
                    context.extend(["-include", path])
        # Cached modifier validation (0x2328db0) in the same unit sees
        # that GetLogPriority cannot unwind.
        # The same unit exposes the post-reconciliation logger to LoadState
        # (0x2333620), so Clang omits its unused modifier definition argument.
        if (source.resolve() in (ROOT / "native/src/GameEffects/Validation.cpp",
                                 ROOT / "native/src/GameEffects/Modifiers/DynamicModifier.cpp",
                                 ROOT / "native/src/GameEffects/ModifierSystem.cpp")
                and "GameEffects/Logging/Functions.cpp" not in includes):
            context.extend(["-include", "GameEffects/Logging/Functions.cpp"])
        # The modifier attachment and restore paths share _GameEffects_XP2_All.cpp.
        # XP2 omits cleanup at the result constructors (0x232f500)
        # and the instance and modifier accessors (0x2330041, 0x2330054).
        if source.resolve() == ROOT / "native/src/GameEffects/ModifierSystem.cpp":
            for path in ("GameEffects/AttachModifierResult.cpp", "GameEffects/Instance.cpp",
                         "GameEffects/Modifiers/DynamicModifier.cpp"):
                if path not in includes and path not in context:
                    context.extend(["-include", path])
        # Game_GreatPeople.cpp emits the timeline streams (0x29cdf90,
        # 0x29ce020) before CheckGuarantees. Its GreatPersonClass lookup
        # at 0x29cf724 has no cleanup edge.
        if (source.resolve() == ROOT / "native/src/GameCore/Game/GreatPeople.cpp"
                and "Serialization/GameCore/Game/GreatPeople.cpp" not in includes):
            context.extend(["-include", "Serialization/GameCore/Game/GreatPeople.cpp"])
        # Player_Treasury.cpp emits the stream operators (0x2b99260 and
        # 0x2b99350) before the diplomatic deal loops. Keep the arithmetic
        # overloads visible when the stream code first uses FAutoVariable.
        if source.resolve() == ROOT / "native/src/GameCore/Player/Treasury.cpp":
            for path in ("FAutoVariableArithmetic.inl", "Serialization/GameCore/Player/Treasury.cpp"):
                if path not in includes:
                    context.extend(["-include", path])
        # The archive readers share their gameplay translation units.
        # Each initializes a record before extraction without an unwind
        # edge at the constructor (0x29ce0b0 and 0x2a9d6c5).
        if (source.resolve() == ROOT / "native/src/Serialization/GameCore/Game/GreatPeople.cpp"
                and "GameCore/Game/GreatPeople.cpp" not in includes):
            context.extend(["-include", "GameCore/Game/GreatPeople.cpp"])
        if (source.resolve() == ROOT / "native/src/Serialization/GameCore/Player/Diplomacy.cpp"
                and "GameCore/Player/PromiseData.cpp" not in includes):
            context.extend(["-include", "GameCore/Player/PromiseData.cpp"])
        # Unit_Instance.cpp contains both the reader (0x2c231f0) and
        # the unit methods it calls during legacy promotion conversion.
        if (source.resolve() == ROOT / "native/src/Serialization/GameCore/Unit/Instance.cpp"
                and "GameCore/Unit/Instance.cpp" not in includes):
            context.extend(["-include", "GameCore/Unit/Instance.cpp"])
        # _GameEffects_XP2_All.cpp exposes ModifierFlags construction
        # at 0x23caf8d. The instance reader in that unit also sees both
        # system accessors and ReleaseTemporaryRequirements at 0x23f6085.
        if (source.resolve() == ROOT / "native/src/GameEffects/DatabaseUtility.cpp"
                and "GameEffects/ModifierFlags.cpp" not in includes):
            context.extend(["-include", "GameEffects/ModifierFlags.cpp"])
        if source.resolve() == ROOT / "native/src/Serialization/GameEffects/Instance.cpp":
            for path in ("GameEffects/Instance.cpp", "GameEffects/RequirementSystem.cpp"):
                if path not in includes and path not in context:
                    context.extend(["-include", path])
        # OnInitialize (0x23397e0) and the CollectionParameters
        # constructor share _GameEffects_XP2_All.cpp. Construction at
        # +0x1ae has no cleanup edge in that unit.
        # UpdateRequirements (0x2339bc0) also sees GetRequirementSystem.
        if source.resolve() == ROOT / "native/src/GameEffects/Requirements/CollectionRequirement.cpp":
            for path in ("GameEffects/CollectionParameters.cpp", "GameEffects/Instance.cpp"):
                if path not in includes:
                    context.extend(["-include", path])
        # The four Validation::Check_No*References methods (0x233d790
        # through 0x233dde0) and MakeObject overloads (e.g. 0x233e320)
        # use the same translation-unit-local pool.
        # Clang folds GetObjectPool into the address of s_ObjectPool.
        # The stream operators also address s_ObjectPool directly at
        # 0x23f4b81, 0x23f5f3f, 0x23f716f and 0x23f7e01.
        if (source.resolve() in (ROOT / "native/src/GameEffects/Validation.cpp",
                                 ROOT / "native/src/GameEffects/Functions.cpp",
                                 ROOT / "native/src/Serialization/GameEffects/Instance.cpp",
                                 ROOT / "native/src/Serialization/GameEffects/ModifierSystem.cpp",
                                 ROOT / "native/src/Serialization/GameEffects/RequirementSystem.cpp")
                and "GameEffects/ObjectPool.cpp" not in includes):
            context.extend(["-include", "GameEffects/ObjectPool.cpp"])
        # The modifier reader at 0x23f7030 can see the ID accessors
        # (0x232f070 and 0x232f080) in _GameEffects_XP2_All.cpp.
        if (source.resolve() == ROOT / "native/src/Serialization/GameEffects/ModifierSystem.cpp"
                and "GameEffects/ModifierSystem.cpp" not in includes):
            context.extend(["-include", "GameEffects/ModifierSystem.cpp"])
        # The Congress writer only serializes its version. In XP2 the
        # dispatch at 0x23f5379 can see that it ignores its second argument.
        if (source.resolve() == ROOT / "native/src/Serialization/GameEffects/ModifierObjectReference.cpp"
                and "Serialization/GameEffects/Objects.cpp" not in includes):
            context.extend(["-include", "Serialization/GameEffects/Objects.cpp"])
        # Both definitions are in _GameEffects_XP2_All.cpp. The count query
        # at 0x2331500 only reads its two explicit arguments. At 0x23a1dbe
        # the call remains but the unused receiver lookup is eliminated.
        # DynamicModifier also calls this query when attaching or
        # removing an effect (0x23348b0, 0x2334060).
        if (source.resolve().parent in (ROOT / "native/src/GameEffects/Effects",
                                        ROOT / "native/src/GameEffects/Modifiers")
                and "GetModifierAffectedByCount(" in source.read_text()):
            # Include the accessors before ModifierSystem instantiates
            # FAutoVariable for the dynamic modifier fields (0x2330670).
            if source.name == "DynamicModifier.cpp" and "FAutoVariableAccess.inl" not in includes:
                context.extend(["-include", "FAutoVariableAccess.inl"])
            for path in ("GameEffects/ModifierSystem.cpp", "GameEffects/Instance.cpp"):
                if path not in includes and path not in context:
                    context.extend(["-include", path])
        # _Definitions_XP2_All.cpp defines the SQL getters and their consumers
        # together (e.g. 0x21e7ca0 and 0x224a0a0). Expose their actual bodies
        # so the collection builder can see constant query strings.
        if source.resolve() == ROOT / "native/src/GameCore/Definition/Repository.cpp":
            for stem in re.findall(r'^#include "(GameCore/Definition/\w+CollectionBuilder)\.hpp"',
                                   source.read_text(), re.MULTILINE):
                path = stem + ".cpp"
                if path not in includes and (ROOT / "native/src" / path).is_file():
                    context.extend(["-include", path])
        # _GameEffects_XP2_All.cpp instantiates the mutable ComponentID
        # vector access used by PlotUnitFlanked (0x23901c0). The const
        # access in CityLevyUnitsInTerritory (0x235efa0) sees its pointer
        # conversion without an additional exception cleanup.
        flanked = "GameEffects/Requirements/PlotUnitFlanked.cpp"
        if (source.resolve() == ROOT / "native/src/GameEffects/Effects/CityLevyUnitsInTerritory.cpp"
                and flanked not in includes):
            context.extend(["-include", flanked])
        # The factories and these definitions share _GameEffects_XP2_All.cpp.
        # Seeing the getters and constructors changes exception cleanup and
        # whether the vector end pointer can be reused after the getter calls.
        # _GameEffects_XP2_All.cpp defines ArgumentDefinition (0x2325d80)
        # before the factory allocator (0x2440250), so the two strings
        # need no cleanup around the nonthrowing constructor call.
        # DatabaseUtility and ModifierLibrary use the five-string form
        # (0x25e0070) from the same unit.
        if (source.resolve() in (ROOT / "native/src/GameEffects/Factories/DynamicModifierFactory.cpp",
                                 ROOT / "native/src/GameEffects/DatabaseUtility.cpp",
                                 ROOT / "native/src/GameEffects/ModifierLibrary.cpp")
                and "GameEffects/ArgumentDefinition.cpp" not in includes):
            context.extend(["-include", "GameEffects/ArgumentDefinition.cpp"])
        if source.resolve().parent == ROOT / "native/src/GameEffects/Factories":
            body = source.read_text()
            for use, definition in (("HasDefaultValue(", "TypeInfo"),
                                    ("CollectionParameters ", "CollectionParameters"),
                                    ("EffectParameters ", "EffectParameters")):
                path = f"GameEffects/{definition}.cpp"
                if use in body and path not in includes:
                    context.extend(["-include", path])
        # The requirements and TextProvider::PushKnownArguments (0x233c460)
        # share a unit with ArgumentProcessor. Its base constructor is
        # directly visible at the call at 0x233c494.
        processor = "GameEffects/ArgumentProcessor.cpp"
        if ((source.resolve().parent == ROOT / "native/src/GameEffects/Requirements"
             or source.resolve() == ROOT / "native/src/GameEffects/TextProvider.cpp")
                and not standalone_plot_resource_requirement
                and processor not in includes
                and re.search(r"\bArgumentProcessor[ (]", source.read_text())):
            context.extend(["-include", processor])
        # The diplomacy base and agenda share _GameEffects_XP2_All.cpp.
        # At 0x2362530 Clang sees the SetModifierValue body (0x235f5b0)
        # when ordering the district count and score loads.
        diplomacy = "GameEffects/Effects/DiplomacyModifiers.cpp"
        if (source.resolve() == ROOT / "native/src/GameEffects/Effects/DiplomacyAgendaHammurabiDistricts.cpp"
                and diplomacy not in includes):
            context.extend(["-include", diplomacy])
        # _GameEffects_XP2_All.cpp includes the final accessors for both
        # requirement bases. XP2 omits cleanup for GetSubject both when
        # it follows GetContext (0x2386fd0) and when used alone during
        # initialization (0x2389490, 0x2377770).
        if source.resolve().parent == ROOT / "native/src/GameEffects/Requirements":
            body = source.read_text()
            # AdjacentPlotRequirement::TestPlot (0x2373ca0) reuses the
            # captured center pointer across IsFixedPlot (0x2373e70).
            # Both are defined in _GameEffects_XP2_All.cpp.
            plot = "GameEffects/Requirements/PlotRequirement.cpp"
            if source.stem == "AdjacentPlotRequirement" and plot not in includes:
                context.extend(["-include", plot])
            # XP2 unit 0x0033e173 defines AttachUnitModifier before
            # the opponent requirements. Their GetOwner calls (0x23b6d20,
            # 0x23b62b0) see the earlier instantiation of the owner read.
            modifier = "GameEffects/Effects/AttachUnitModifier.cpp"
            if (source.stem in {"OpponentWasKilled", "OpponentEraAgeMatches"}
                    and modifier not in includes):
                context.extend(["-include", modifier])
            # CombatVersusTypeMatches calls GetVersusType at 0x23b4c90.
            # The getter follows it in the XP2 unity build (0x23b4d70),
            # where Clang can see that it needs no exception cleanup.
            combat = "GameEffects/ProposedCombat.cpp"
            if "GetVersusType(" in body and combat not in includes:
                context.extend(["-include", combat])
            # In _GameEffects_XP2_All.cpp, Find instantiates the vector
            # subscript before At, so the latter needs no cleanup pad.
            # Reuse the callers from the same unit for each row type.
            for getter, definition in (
                    ("GetEraDefinitions()", "GameEffects/Requirements/GameEraIs.cpp"),
                    ("GetUnitDefinitions()", "GameEffects/Effects/AdjustUnitBuildCharges.cpp")):
                if (getter in body and ".At(" in body and definition not in includes
                        and source.resolve() != ROOT / "native/src" / definition):
                    context.extend(["-include", definition])
            header = tree / "include/GameEffects/Requirements" / source.with_suffix(".hpp").name
            if "GetSubject(" in body and header.is_file():
                declaration = header.read_text()
                for base in ("ConstRequirement", "SimpleRequirement"):
                    definition = f"GameEffects/Requirements/{base}.cpp"
                    if (source.stem != base and definition not in includes
                            and f": public GameEffects::Requirements::{base} " in declaration):
                        context.extend(["-include", definition])
        # XP2's object queries see the definitions of the interface GUID
        # getters in _GameEffects_XP2_All.cpp. Each definition comes from
        # either a standalone interface file or the event interfaces unit.
        if source.resolve().parent == ROOT / "native/src/GameEffects/Objects":
            # Governor assigns a GovernorID without an exception cleanup
            # at 0x23ebac0. As in CityCommand, expose ComponentID::operator=.
            # CityID::operator= (0x20b3ce0) needs the opaque base call.
            # In the XP2 exception tables for City (0x23e8d70), Unit
            # (0x23f0b90) and District (0x23e9e40), ComponentID construction
            # and assignment have no cleanup. GetComponentID still does.
            # Only the CityID fallback also has cleanup in those three.
            component = "GameCore/Player/ComponentID.cpp"
            if source.stem in {"Governor", "City", "Unit", "District"} and component not in includes:
                context.extend(["-include", component])
            if source.stem in {"Unit", "District"}:
                identifier = f"GameCore/Player/{source.stem}ID.cpp"
                if identifier not in includes:
                    context.extend(["-include", identifier])
            # The earlier TradeRoute assignments emit CityID::operator=
            # before PotentialTradeRoute's constructor in the same unit.
            # At 0x23ee650 the second assignment is a tail call.
            route = "GameEffects/Objects/TradeRoute.cpp"
            if source.name == "PotentialTradeRoute.cpp" and route not in includes:
                context.extend(["-include", route])
            # The unity source also contains PlotYieldData's constructor
            # (0x23f1c80). At 0x23edd30 Clang can therefore tail-call it
            # without emitting a cleanup for the ModifierObject base.
            if source.name == "PlotYields.cpp" and "GameEffects/PlotYieldData.cpp" not in includes:
                context.extend(["-include", "GameEffects/PlotYieldData.cpp"])
            interfaces = re.findall(r"\b(I\w+Interface)::GetInterfaceTypeId\(", source.read_text())
            for interface in sorted(set(interfaces)):
                path = f"GameEffects/{interface}.cpp"
                if not (ROOT / "native/src" / path).is_file():
                    path = "GameEffects/EventInterfaces.cpp"
                if path not in includes and path not in context:
                    context.extend(["-include", path])
        # SharedParameters.cpp contains the empty base destructor
        # (0x2d51fd0) alongside the concrete parameters (0x2d52030,
        # 0x2d51e50). Their deleting destructors omit the empty call.
        if (source.resolve().parent == ROOT / "native/src/GameCore/SharedParameters"
                and source.name in ("SingleLocation.cpp", "SingleUnit.cpp")
                and "GameCore/SharedParameters/Instance.cpp" not in includes):
            context.extend(["-include", "GameCore/SharedParameters/Instance.cpp"])
        # XP2's Game_History_MomentHandlers.cpp defines HasMoment et al.
        # alongside the listeners. Their unused receiver disappears at -O1.
        dispatcher = "GameCore/Game/History/IHistoricMomentDispatcher.cpp"
        if (source.resolve().parent == ROOT / "native/src/GameCore/Game/History"
                and dispatcher not in includes and source.name != "IHistoricMomentDispatcher.cpp"
                and "Listen(" in source.read_text()):
            context = ["-include", dispatcher]
        # Game_Diplomacy.cpp (unit 0x078922f1) defines the archive reader's
        # index lambda at 0x2980e80 before the five signal callbacks in
        # DiplomaticRelations::Initialize (0x29819d0).
        relations = "Serialization/GameCore/Game/DiplomaticRelations.cpp"
        if (source.resolve() == ROOT / "native/src/GameCore/Game/DiplomaticRelations.cpp"
                and relations not in includes):
            context.extend(["-include", relations])
        # The same Game_Diplomacy.cpp reader (0x29808e0) calls GetWarType
        # at +0x368 without a cleanup for its live joint-war array.
        game_relations = "GameCore/Game/DiplomaticRelations.cpp"
        if (source.resolve() == ROOT / "native/src" / relations
                and game_relations not in includes):
            context.extend(["-include", game_relations])
        # DiscoveryOrderToString (0x269c3c0) sees the HeroClass vector
        # subscript instantiated in HeroesManager.cpp. Its At lookup has
        # no unwind edge while the temporary string is live.
        heroes = "GameCore/Game/HeroesManager.cpp"
        if (source.resolve() == ROOT / "native/src/GameCore/Player/HeroesLogging.cpp"
                and heroes not in includes):
            context.extend(["-include", heroes])
        # SparsePlotData::Size uses the integer index vector for river
        # queries. Diplomatic.cpp:256 (0x205bf6b) reads that vector without
        # cleanup, and its IndexList assignment only guards edit().
        # Emergency_Manager.cpp also indexes the score vector without
        # cleanup at 0x2930ad0 + 0x77 and + 0x88.
        vector_int = "Types/VectorInt.inl"
        if (source.resolve() in (ROOT / "native/src/GameCore/Map/River/RiverDataModel.cpp",
                                 ROOT / "native/src/GameCore/Emergency/Instance.cpp",
                                 ROOT / "native/src/Serialization/GameCore/AI/Diplomatic.cpp")
                and vector_int not in includes):
            context.extend(["-include", vector_int])
        # The promise turn helpers and ProcessPromises (0x2aadb50)
        # share Player_Diplomacy.cpp, XP2 compilation unit 0x0866d505.
        diplomacy = ROOT / "native/src/GameCore/Player/Diplomacy.cpp"
        # The archive reader contributes lambda $_0 before the expulsion
        # predicate and the six ApplyWarWeariness comparators ($_2 to $_7).
        # The same unit emits the amenity caps at 0x2ab7b50, 0x2ab7bb0
        # and 0x2ab7bf0, called without cleanup from 0x2aa2f80.
        if source.resolve() == diplomacy:
            for path in ("GameCore/Player/Functions.cpp",
                         "Serialization/GameCore/Player/Diplomacy.cpp",
                         "GameCore/Game/GlobalParameters.cpp"):
                if path not in includes:
                    context.extend(["-include", path])
        # OnPlayerEraChanged (0x2b97ae0) constructs the player ID without
        # an unwind edge before sending the route upgrade notification.
        # The promise notifications at 0x2aafd10 and 0x2ab03b0 also
        # see these constructors from GameCore_PlayerComponentID.h:143-144.
        # The same header supplies the temporary ID for Meet in
        # ConvertTribeToMinorCiv (0x2637fc2).
        # Influence also constructs notification IDs at 0x2b238e0 and 0x2b24460.
        # SetSimultaneousTurns (0x2b5be80) sees the same notification ID constructor.
        # Player connection and snapshot notifications (0x2d26580, 0x2d271c0)
        # also omit cleanup edges on all three ComponentID constructions.
        # Combat_Manager.cpp:5857 constructs cityPopulation at 0x28dcccf
        # without an unwind edge on the default ComponentID constructor.
        constructors = "GameCore/Player/ComponentIDConstructors.cpp"
        if (("GameCore/Player/ComponentID.cpp" in context
             or source.resolve() in (diplomacy, ROOT / "native/src/GameCore/Player/Trade.cpp",
                                    ROOT / "native/src/GameCore/Messages/PlayerConnectionChange.cpp",
                                    ROOT / "native/src/GameCore/Messages/PlayerSnapshotStatus.cpp",
                                    ROOT / "native/src/GameCore/Barbarian/ClansManager.cpp",
                                    ROOT / "native/src/GameCore/Combat/Manager.cpp",
                                    ROOT / "native/src/GameCore/Player/Influence.cpp",
                                    ROOT / "native/src/GameCore/Player/Processor.cpp"))
                and constructors not in includes):
            context.extend(["-include", constructors])
        # In BtFindAvailableUnit.cpp FindAvailableUnitNode::Update (0x26d5500) instantiates
        # Unit lookups before At (0x26d7a1c, no unwind edge). The PlotCoord
        # copy at 0x26d77d3 shares the cleanup for GetLocation.
        nearest_city = source.resolve() == ROOT / "native/src/GameCore/AI/BehaviorTree/NearestCityJob.cpp"
        find_unit = "GameCore/AI/BehaviorTree/FindAvailableUnitNode.cpp"
        if nearest_city and find_unit not in includes:
            context.extend(["-include", find_unit])
        # GetTourismAt copies coordinates at 0x2a7aaef and 0x2a7ac69
        # without cleanup edges. Player_Culture.cpp does not see the
        # fixed-point template instantiations in PlotCoord.cpp.
        copy_coord = "GameCore/PlotCoordCopy.cpp"
        if (("GameCore/PlotCoord.cpp" in context or "GameCore/PlotCoord.cpp" in includes
             # The lake and sea loops at 0x2d1ae86 and 0x2d1b0a0 also
             # see the copy initializer, but not the two-int constructor.
             # MarkMapCells also copies both endpoints without cleanup.
             or source.resolve() in (ROOT / "native/src/GameCore/Player/Culture.cpp",
                                     ROOT / "native/src/GameCore/Map/Territory/Builder.cpp",
                                     ROOT / "native/src/GameCore/Map/MapAnalysis.cpp"))
                # OperationSupport.cpp retains cleanup for the goal and starting
                # position copies at 0x26fbae0 + 0x3b8 and + 0x5ba.
                and source.resolve() != ROOT / "native/src/GameCore/AI/BehaviorTree/OperationMoveNode.cpp"
                and not nearest_city and copy_coord not in includes and source.name != "PlotCoordCopy.cpp"):
            context.extend(["-include", copy_coord])
        # Tactical.cpp sees coordinate equality and the promotion discount
        # copy before their uses at 0x219db00 and 0x21a0590. Reuse their
        # explicit instantiations without duplicating them in the library.
        if source.resolve() == ROOT / "native/src/GameCore/AI/Tactical.cpp":
            for helper in ("GameCore/TPlotCoord2.cpp", "FixedPointTCopy.inl"):
                if helper not in includes and helper not in context:
                    context.extend(["-include", helper])
        if context and len(sources) <= 20:
            print(f"Automatic includes for {source.relative_to(ROOT) if source.is_relative_to(ROOT) else source}"
                  f" {shlex.join(context)}", file=sys.stderr)
        yield source, context


def compile_sources(sources, profiles, tree, jobs, *, eastl=INCLUDE, inline_get=False,
                    inline_assign=False, includes=(), common_text=False):
    """Ninja tracks the full include graph. Serialize changes to the per-checkout log."""
    if not (BUILD / "build.ninja").is_file():
        raise SystemExit("Configure target/cpp first (see AGENTS.md)")
    options = compiler_options(tree, eastl, common_text)
    wrapper = Path(options[0])
    dependencies = [wrapper]
    if inline_get or inline_assign:
        tag = "inline" + ("-get" if inline_get else "") + ("-assign" if inline_assign else "")
        overlay, header = WORK / (tag + ".json"), WORK / (tag + ".inl")
        dependencies.extend((overlay, header))
        options.extend(["-ivfsoverlay", str(overlay), "-include", "FAutoVariableAccess.inl"])
    for include in includes:
        options.extend(["-include", include])
    implicit = " ".join(map(quote, dependencies))
    lines = ["builddir = match", "compiler = " + shlex.join(options).replace("$", "$$"),
             "rule codegen",
             "  command = $compiler $flags -MD -MF $out.d -MT $out -c $in -o $out",
             "  depfile = $out.d", "  deps = gcc", "  description = Codegen $flags $in"]
    objects = {}
    sources = sorted(set(sources))
    for source, context in source_contexts(sources, tree, includes):
        inputs = (str(source.resolve()), str(eastl.resolve()), inline_get, str(tree.resolve()))
        if inline_assign:
            inputs += ("assign",)
        if includes:
            inputs += (tuple(includes),)
        # Preserve the existing per-file objects for default builds. Ninja
        # tracks changes to the compiler command and include paths.
        key_input = (str(source.resolve()) if eastl == INCLUDE and not (inline_get or inline_assign or includes)
                     else json.dumps(inputs))
        key = sha256(key_input.encode()).hexdigest()[:16]
        for profile in profiles:
            directory = profile + "-common-text" if common_text else profile
            obj = Path("match") / directory / (key + ".o")
            lines += [f"build {obj}: codegen {quote(source.resolve())} | {implicit}",
                      "  flags = " + shlex.join([*PROFILES[profile], *context])]
            objects[profile, source] = BUILD / obj
    with (WORK / "lock").open("a") as lock:
        fcntl.flock(lock, fcntl.LOCK_EX)
        if inline_get or inline_assign:
            inline_overlay(overlay, header, inline_get, inline_assign)
        # Ninja compacts its dependency log against the active manifest.
        # Keep inactive cached outputs visible, without building them or
        # changing their recorded compiler commands during a focused run.
        selected = set(objects.values())
        lines.append("default " + " ".join(quote(p.relative_to(BUILD)) for p in sorted(selected)))
        for cached in sorted(WORK.glob("*/*.o")):
            if cached not in selected:
                lines += [f"build {quote(cached.relative_to(BUILD))}: phony", "  deps = gcc"]
        update(WORK / "codegen.ninja", "\n".join(lines) + "\n")
        # A focused comparison can invoke Ninja again for an ABI alias.
        # Identify exactly which object a cache hit or rebuild belongs to.
        focused = len(objects) == 1
        if focused:
            (profile, source), obj = next(iter(objects.items()))
            before = obj.stat().st_mtime_ns if obj.exists() else None
        subprocess.run(["ninja", "-C", str(BUILD), "-f", "match/codegen.ninja", "-j", str(jobs), "-k", "0",
                        "--quiet"], check=True)
        if focused:
            after = obj.stat().st_mtime_ns
            action = "cached" if before == after else "rebuilt"
            print(f"{profile} {action} {source} (source {source.stat().st_mtime_ns}, object {after})",
                  file=sys.stderr)
    return objects
