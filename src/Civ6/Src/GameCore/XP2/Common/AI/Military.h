#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::AI { class Military; }
namespace GameCore::City { class Instance; }
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::AI { class MilitaryDefense; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::MilitaryDefense &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::MilitaryDefense &);
}

namespace GameCore::AI {

class MilitaryDefense : public ::Platform::Job {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::MilitaryDefense &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::MilitaryDefense &);
    friend class Military;
public:
    struct Assignment;
private:
    enum class DefenseType : int { INVALID = 0, CITY = 1, CHOKE = 2, NUM_TYPES = 3, };
public:
    struct Assignment {
        GameCore::PlotCoord Location;
        GameCore::IDType AssignedUnit;
        // XP2 declaration 0x214fe20
        Assignment();
    };
private:
    const GameCore::Player::Instance * m_player;
    GameCore::AI::MilitaryDefense::DefenseType m_type;
    GameCore::IDType m_subject;
    int m_desiredNumUnits;
    int m_currentNumUnits;
    ::Types::Vector<GameCore::AI::MilitaryDefense::Assignment, ::Types::LinearAlloc::Default<1, 0> > m_assignments;
public:
    // XP2 declaration 0x2146480
    MilitaryDefense();
    // XP2 declaration 0x21464e0
    MilitaryDefense(GameCore::AI::MilitaryDefense && other);
    // XP2 declaration 0x2146560
    GameCore::AI::MilitaryDefense & operator=(GameCore::AI::MilitaryDefense && other);
    // XP2 declaration 0x2146610
    // XP2 declaration 0x2146640
    virtual ~MilitaryDefense();
    // XP2 declaration 0x2146660
    void Initialize(const GameCore::City::Instance * city);
    // XP2 declaration 0x21466a0
    void Initialize(const GameCore::Player::Instance * player, GameCore::IDType chokepointRegion);
    // XP2 declaration 0x214f290
    void SetNeededDefenders(int num);
    // XP2 declaration 0x2159a50
    bool IsType(GameCore::AI::MilitaryDefense::DefenseType defType) const;
    // XP2 declaration 0x2159a60
    GameCore::IDType GetId() const;
    // XP2 declaration 0x21466c0
    virtual void Execute(const uint threadId);
};

} // namespace GameCore::AI

namespace Serialization {

// XP2 declaration 0x2145270
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::MilitaryDefense::Assignment & readFrom);
// XP2 declaration 0x21452b0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::MilitaryDefense::Assignment & writeTo);

} // namespace Serialization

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

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definitions/GetAiScoutUseDefinitions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"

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

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
namespace GameCore::AI {
inline void MilitaryDefense::SetNeededDefenders(int num) {
    m_desiredNumUnits = num;
}
}
namespace GameCore::AI {
inline MilitaryDefense::MilitaryDefense()
    : m_player(nullptr), m_type(DefenseType::INVALID), m_subject(UINT32_MAX),
      m_desiredNumUnits(0), m_currentNumUnits(0) {}
}
namespace GameCore::AI {
inline MilitaryDefense::MilitaryDefense(MilitaryDefense&& other)
    : m_player(nullptr), m_type(DefenseType::INVALID), m_subject(UINT32_MAX),
      m_desiredNumUnits(0) {
    // XP2 leaves m_currentNumUnits unset before the swap in move assignment.
    *this = std::move(other);
}
}
namespace GameCore::AI {
inline void MilitaryDefense::Initialize(const GameCore::Player::Instance * player, GameCore::IDType chokepointRegion) {
    m_player = player;
    m_subject = chokepointRegion;
    m_type = DefenseType::CHOKE;
    m_desiredNumUnits = 1;
}
}
namespace GameCore::AI {
inline bool MilitaryDefense::IsType(GameCore::AI::MilitaryDefense::DefenseType defType) const {
    return m_type == defType;
}
}
namespace GameCore::AI {
inline GameCore::IDType MilitaryDefense::GetId() const {
    return m_subject;
}
}
namespace GameCore::AI {
inline void MilitaryDefense::Initialize(const GameCore::City::Instance * city) {
    m_player = &Context::Globals::GetPlayer(city->GetOwner());
    m_subject = city->GetID();
    m_type = DefenseType::CITY;
    m_desiredNumUnits = 1;
}
}
namespace GameCore::AI {
inline MilitaryDefense& MilitaryDefense::operator=(MilitaryDefense&& other) {
    std::swap(m_player, other.m_player);
    std::swap(m_type, other.m_type);
    std::swap(m_subject, other.m_subject);
    std::swap(m_desiredNumUnits, other.m_desiredNumUnits);
    std::swap(m_currentNumUnits, other.m_currentNumUnits);
    std::swap(m_assignments, other.m_assignments);
    return *this;
}
}
namespace GameCore::AI {
inline MilitaryDefense::~MilitaryDefense() = default;
}

inline bool GameCore::AI::Military::HasAnalyzedForces() const {
    return m_doneOffTurn;
}
namespace GameCore::AI {
inline bool Military::CanConstructUnits() const {
    return m_allowUnitConstruction.get();
}
}
namespace GameCore::AI {
inline bool Military::IsPreparingForWarWith(GameCore::PlayerTypes player) const {
    return m_prepareForWarWith.get()[static_cast<std::uint64_t>(player)];
}
}
namespace GameCore::AI {
inline bool Military::IsOnWarFooting() const {
    return m_onWarFooting.get();
}
}
namespace GameCore::AI {
inline GameCore::TechTypes Military::GetDesiredTech() const {
    return m_mostDesiredTech.get();
}
}
namespace GameCore::AI {
inline const Military::OperationContainer& Military::GetAllOperations() const {
    return m_activeOperations;
}
}
namespace GameCore::AI {
inline int Military::GetRegionalStrengthOf(GameCore::PlayerTypes player) const {
    return m_regionalMilitaryStrength.get()[static_cast<size_t>(player)];
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint Military::PseudoYieldBonus(GameCore::PseudoYieldTypes yield) const {
    return m_pseudoYieldPreferences.get()[static_cast<size_t>(yield)];
}
}
inline const ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> > & GameCore::AI::Military::GetLevyCosts() const { return m_levyMilitaryCost.get(); }
inline const ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> > & GameCore::AI::Military::GetLevyValues() const { return m_levyMilitaryValue.get(); }
namespace GameCore::AI {
inline void Military::AllowUnitConstruction(bool allow) {
    m_allowUnitConstruction = allow;
}
}

namespace GameCore::AI {

// Linux XP2 RVA 0x210f9d0
inline ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> >& Military::GetScoutUses() {
    return m_scoutUsePreferences.edit().edit();
}

// Linux XP2 RVA 0x21143c0
inline ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >& Military::GetAllowedOperationTypes() {
    return m_allowedOperationTypes.edit();
}

} // namespace GameCore::AI
