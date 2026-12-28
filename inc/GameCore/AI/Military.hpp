#pragma once

#include "Libraries.hpp"

class FAutoArchive;
class FAutoArchiveHeader;
namespace GameCore::AI { class MilitaryDefense; }
namespace GameCore::AI::Operation { class Operation; }
namespace GameCore::AI::Operation { struct OperationDef; }
namespace GameCore::AI::Operation { class OperationEvaluator; }
namespace GameCore::Barbarian { class Manager; }
namespace GameCore::City { class Instance; }
namespace GameCore::Definition { class AiScoutUse; }
namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FAutoArchiveClassContainer.hpp"
#include "FAutoVariable.hpp"
#include "FixedPointT.hpp"
#include "GameCore/AI/Control/ControlPriority.hpp"
#include "GameCore/AI/OffTurnProcessingStatus.hpp"
#include "GameCore/AI/Operation/OPERATION_POINTS.hpp"
#include "GameCore/AI/Operation/OperationDefList.hpp"
#include "GameCore/AI/ShouldContinueFunction.hpp"
#include "GameCore/AgendaTypes.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definitions/GetAiScoutUseDefinitions.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/IDType.hpp"
#include "GameCore/IndexList.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/PseudoYieldTypes.hpp"
#include "GameCore/TechTypes.hpp"
#include "GameCore/UnitPromotionClassTypes.hpp"
#include "RecycledIDContainer.hpp"
#include "String/Basic.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/LinearAlloc/DefaultInline.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"
#include "GameCore/Definition/AiScoutUse.hpp"

namespace GameCore::AI { class Military; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::Military &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::Military &);
}

namespace GameCore::AI {

class Military {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::Military &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::Military &);
    friend class GameCore::Barbarian::Manager;
    using OperationContainer = RecycledIDContainer<GameCore::AI::Operation::Operation, 8, 16>;
    using OpEvalList = ::Types::Vector<GameCore::AI::Operation::OperationEvaluator, ::Types::LinearAlloc::Default<1, 0> >;
    static const int AI_MILITARY = -1383754548;
    static const int AI_OPERATION_EVAL = 1424274763;
    static const int OBSOLETE_ALLOWED_NUM_OPERATIONS = 5;
    FAutoArchiveClassContainer<GameCore::AI::Military> m_syncArchive;
    GameCore::Player::Instance * m_player;
    FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Military> m_priority;
    GameCore::Message::Handle m_turnActivateSignal;
    GameCore::Message::Handle m_startNewTurnSignal;
    GameCore::Message::Handle m_offturnProcessingSignal;
    GameCore::Message::Handle m_playerDiedSignal;
    GameCore::Message::Handle m_cityConqueredSignal;
    GameCore::Message::Handle m_connectionSignal;
    GameCore::Message::Handle m_disconnectionSignal;
    bool m_doneOffTurn;
    GameCore::AI::Operation::OperationDefList m_allowedOperations;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Military> m_allowedOperationTypes;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Military> m_perWarOperationTypes;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Military> m_currentOperationTypes;
    GameCore::AI::Military::OperationContainer m_activeOperations;
    GameCore::AI::Military::OpEvalList m_opEvaluators;
    FAutoVariable<int, GameCore::AI::Military> m_regionalCombatStrength;
    FAutoVariable<int, GameCore::AI::Military> m_regionalEnemyStrength;
    FAutoVariable<int, GameCore::AI::Military> m_regionalOtherStrength;
    FAutoVariable<bool, GameCore::AI::Military> m_onWarFooting;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Military> m_turnsCitiesTaken;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::DefaultInline<int, 64, 1, 0> >, GameCore::AI::Military> m_regionalMilitaryStrength;
    FAutoVariable<::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Military> m_defaultUnitPreferences;
    FAutoVariable<::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Military> m_modifiedUnitPreferences;
    FAutoVariable<::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Military> m_pseudoYieldPreferences;
    FAutoVariable<GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>, &GameCore::Definitions::GetAiScoutUseDefinitions, void>, GameCore::AI::Military> m_scoutUsePreferences;
    FAutoVariable<FixedPointT<8>, GameCore::AI::Military> m_genericUnitPreference;
    FAutoVariable<int, GameCore::AI::Military> m_desiredNumExplorers;
    FAutoVariable<int, GameCore::AI::Military> m_desiredNumNavalExplorers;
    FAutoVariable<int, GameCore::AI::Military> m_currentExplorers;
    FAutoVariable<int, GameCore::AI::Military> m_currentNavalExplorers;
    FAutoVariable<::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Military> m_levyMilitaryCost;
    FAutoVariable<::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Military> m_levyMilitaryValue;
    ::Types::Vector<GameCore::AI::MilitaryDefense, ::Types::LinearAlloc::Default<1, 0> > m_civDefense;
    FAutoVariable<bool, GameCore::AI::Military> m_allowUnitConstruction;
    FAutoVariable<::Types::Vector<bool, ::Types::LinearAlloc::DefaultInline<bool, 64, 1, 0> >, GameCore::AI::Military> m_prepareForWarWith;
    FAutoVariable<::Types::Vector<bool, ::Types::LinearAlloc::DefaultInline<bool, 64, 1, 0> >, GameCore::AI::Military> m_playerRivals;
    FAutoVariable<GameCore::TechTypes, GameCore::AI::Military> m_mostDesiredTech;
public:
    // XP2 declaration 0x2146900
    Military();
    // XP2 declaration 0x2147540
    ~Military();
    // XP2 declaration 0x2147700
    void Initialize(GameCore::Player::Instance * player);
    // XP2 declaration 0x214d2b0
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
    // XP2 declaration 0x2147880
    void Uninitialize();
    // XP2 declaration 0x2147a50
    GameCore::AI::Operation::Operation * StartMilitaryOperation(uint opHash, GameCore::PlotCoord target, bool allowInvalidStart);
    // XP2 declaration 0x2147d40
    GameCore::AI::Operation::Operation * StartMilitaryOperation(const GameCore::AI::Operation::OperationDef & op, GameCore::PlayerTypes enemy, const GameCore::PlotCoord & target, const GameCore::PlotCoord & rally);
    // XP2 declaration 0x2147e70
    GameCore::AI::Operation::Operation * StartEmergencyOperation(uint operationTypeHash, const ::String::Basic & targetType, GameCore::PlayerTypes enemy, const GameCore::PlotCoord & target, const GameCore::PlotCoord & rally);
    // XP2 declaration 0x2148410
    const GameCore::AI::Operation::Operation * GetOperation(GameCore::IDType id) const;
    // XP2 declaration 0x2148450
    GameCore::AI::Operation::Operation * EditOperation(GameCore::IDType id);
    // XP2 declaration 0x2148300
    bool HasActiveOperationAgainst(GameCore::PlayerTypes player, bool mustBeReady, GameCore::PlotCoord location, int range) const;
    // XP2 declaration 0x2148490
    bool IsActivelyTargeting(const GameCore::PlotCoord & location) const;
    // XP2 declaration 0x2148540
    void EndOperationsAgainst(GameCore::PlayerTypes player);
    // XP2 declaration 0x2148600
    void EndNonwarOperations();
    // XP2 declaration 0x21486f0
    void EndOperation(GameCore::IDType id);
    // XP2 declaration 0x2148770
    GameCore::FixedPoint GetOperationAdvantage(GameCore::FixedPoint multiplier, const GameCore::Player::Instance * enemy, GameCore::FixedPoint enemyStrength) const;
    // XP2 declaration 0x2148880
    GameCore::FixedPoint GetUnitPreference(GameCore::UnitPromotionClassTypes unitClass) const;
    // XP2 declaration 0x2127f10
    GameCore::FixedPoint PseudoYieldBonus(GameCore::PseudoYieldTypes yield) const;
    // XP2 declaration 0x210f9d0
    ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> > & GetScoutUses();
    // XP2 declaration 0x2148990
    bool NeedsMoreMilitary() const;
    // XP2 declaration 0x1fe4a80
    bool IsOnWarFooting() const;
    // XP2 declaration 0x21d6320
    GameCore::TechTypes GetDesiredTech() const;
    // XP2 declaration 0x206df40
    int GetRegionalStrengthOf(GameCore::PlayerTypes player) const;
    int GetCurrentNumberExplorers() const;
    int GetDesiredNumberExplorers() const;
    // XP2 declaration 0x206da10
    bool HasAnalyzedForces() const;
    // XP2 declaration 0x2702c10
    const ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> > & GetLevyCosts() const;
    // XP2 declaration 0x2702c20
    const ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> > & GetLevyValues() const;
    // XP2 declaration 0x21490f0
    void WarUpdateOps();
    // XP2 declaration 0x21143c0
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & GetAllowedOperationTypes();
    // XP2 declaration 0x214c670
    GameCore::AI::Operation::Operation * GetOperationForTree(GameCore::IDType treeId);
    // XP2 declaration 0x208e970
    const RecycledIDContainer<GameCore::AI::Operation::Operation, 8, 16> & GetAllOperations() const;
    // XP2 declaration 0x2149d00
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    // XP2 declaration 0x214c710
    void PrepareForWarWith(GameCore::PlayerTypes player, bool prepare);
    // XP2 declaration 0x208e930
    bool IsPreparingForWarWith(GameCore::PlayerTypes player) const;
    // XP2 declaration 0x214c780
    bool HasOperationAgainst(GameCore::PlayerTypes player, bool mustBeReady, int unitRange, GameCore::AI::Operation::OPERATION_POINTS position) const;
    // XP2 declaration 0x2c9ff00
    void AllowUnitConstruction(bool allow);
    // XP2 declaration 0x1fe2650
    bool CanConstructUnits() const;
    // XP2 declaration 0x214c940
    void SetRival(GameCore::PlayerTypes rival);
    // XP2 declaration 0x214c970
    GameCore::IDType StartScriptedOperationWithTargetAndRally(const char * operationName, GameCore::PlayerTypes enemy, int targetPlotIndex, int rallyPlotIndex);
    // XP2 declaration 0x214cd10
    GameCore::IDType StartScriptedOperation(const char * operationName, GameCore::PlayerTypes enemy);
    // XP2 declaration 0x214ce70
    void SetScriptedTargetAndRally(GameCore::IDType operationId, int targetPlotIndex, int rallyPlotIndex);
    // XP2 declaration 0x214d0e0
    void SetScriptedOperationReady(GameCore::IDType operationId);
    // XP2 declaration 0x214d100
    void AddUnitToScriptedOperation(GameCore::IDType operationId, GameCore::IDType unitId);
    // XP2 declaration 0x214d150
    void ScriptForceUpdateTargets();
    // XP2 declaration 0x214d170
    static FAutoArchive * CreateOperation(FAutoArchiveHeader & archiveHeader, ::Serialization::IStream & archiveData);
    // XP2 declaration 0x214d200
    static bool DestroyOperation(FAutoArchiveHeader & destroyArchive);
private:
    // XP2 declaration 0x2146360
    void InitArchive();
    // XP2 declaration 0x2145be0
    void InitializeLists(const GameCore::Player::Instance * player);
    // XP2 declaration 0x214a100
    GameCore::AI::OffTurnProcessingStatus UpdateOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue);
    // XP2 declaration 0x214a360
    void AnalyzeForces();
    // XP2 declaration 0x214bcd0
    void AnalyzeExplorers();
    // XP2 declaration 0x214b9a0
    void AnalyzeDefenses();
    // XP2 declaration 0x21489c0
    void EvaluateNewOps();
    // XP2 declaration 0x2148ff0
    void OnPlayerConnectionChanged(GameCore::PlayerTypes player);
    // XP2 declaration 0x21490a0
    void OnCityConquered(GameCore::PlayerTypes previousOwner, const GameCore::City::Instance * city);
    // XP2 declaration 0x2149190
    void UpdateOps();
    // XP2 declaration 0x2149ac0
    void UpgradeUnits();
};

} // namespace GameCore::AI
