#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Player {

enum class TechBoostNotificationTypes : uint { TechIndex = 1999253923, TechProgress = static_cast<uint>(-102059729), TechSource = static_cast<uint>(-1247343764), };

} // namespace GameCore::Player

namespace GameCore::Exports { class PlayerTechs; }

class GameAttribute;
namespace GameCore::Cache::Player { class Techs; }
namespace GameCore::City { class Instance; }
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Player { class Techs; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Player::Techs &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Player::Techs &);
}

namespace GameCore::Player {

class Techs {
    friend class ::GameCore::Exports::PlayerTechs;
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Player::Techs &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Player::Techs &);
    friend class GameCore::Cache::Player::Techs;
public:
    enum InsertMode { EXCLUSIVE = 0, PREPEND = 1, APPEND = 2, };
private:
    using ResearchQueue = GameCore::Utilities::Queue<GameCore::TechTypes, 4>;
    FAutoArchiveClassContainer<GameCore::Player::Techs> m_syncArchive;
    GameCore::ParentPtr<GameCore::Player::Instance> m_pPlayer;
    FAutoVariable<int, GameCore::Player::Techs> m_iModifiedBoost;
    FAutoVariable<GameCore::Utilities::Queue<GameCore::TechTypes, 4>, GameCore::Player::Techs> m_kResearchQueue;
    FAutoVariable<FixedPointT<8>, GameCore::Player::Techs> m_xResearchOverflow;
    FAutoVariable<FixedPointT<8>, GameCore::Player::Techs> m_xScienceRateChange;
    FAutoVariable<::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Techs> m_abHasTech;
    FAutoVariable<::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Techs> m_abBoostTriggered;
    FAutoVariable<::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Techs> m_axResearchProgress;
    FAutoVariable<int, GameCore::Player::Techs> m_iNumRandomTechBoostsOnNewEra;
    FAutoVariable<int, GameCore::Player::Techs> m_iNumTechsRepeated;
    FAutoVariable<int, GameCore::Player::Techs> m_iFreeTechBoostWonderEra;
public:
    // XP2 declaration 0x2b8a400
    Techs(GameCore::Player::Instance * pPlayer);
    // XP2 declaration 0x2b8a800
    ~Techs();
    // XP2 declaration 0x2b8a8a0
    void Initialize(GameCore::Player::Instance * pkPlayer);
    // XP2 declaration 0x2b8a940
    void Uninitialize();
    // XP2 declaration 0x2b8a280
    void Reset();
    // XP2 declaration 0x2b8e280
    const GameCore::Player::Instance & GetPlayer() const;
    // XP2 declaration 0x2b8e6a0
    GameCore::Player::Instance & EditPlayer();
    // XP2 declaration 0x2b8a950
    void DoResearch();
    // XP2 declaration 0x2b8b390
    GameAttribute CalculateScienceYield(bool bIncludeSteps) const;
    // XP2 declaration 0x2b8aa00
    GameCore::FixedPoint GetScienceYield() const;
    // XP2 declaration 0x2b3d430
    GameCore::FixedPoint GetScienceRateChange() const;
    // XP2 declaration 0x2b355e0
    void ChangeScienceRateChange(GameCore::FixedPoint xDelta);
    // XP2 declaration 0x2b8b830
    void SetScienceRateChange(GameCore::FixedPoint xNewValue);
    // XP2 declaration 0x2b8b890
    bool IsResearchingTech(GameCore::TechTypes eTech);
    // XP2 declaration 0x2b8aa50
    GameCore::TechTypes GetResearchingTech() const;
    // XP2 declaration 0x2b8b8d0
    int GetTurnsLeft() const;
    // XP2 declaration 0x21895d0
    int GetTurnsLeft(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x2b8b8f0
    int GetTurnsLeft(GameCore::TechTypes eTech, GameCore::FixedPoint xBeakersPerTurn) const;
    // XP2 declaration 0x2b8b9b0
    int EstimateTurnsTo(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x2b8ba90
    void SetResearchingTech(GameCore::TechTypes eTech, GameCore::Player::Techs::InsertMode eWhere);
    // XP2 declaration 0x2b8bcf0
    void SetResearchingTech(const GameCore::Player::Techs::ResearchQueue & kTechs, GameCore::Player::Techs::InsertMode eWhere);
    // XP2 declaration 0x2b8bfb0
    bool CanResearch(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x2b8c080
    bool IsTechRevealed(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x2b8b080
    GameCore::FixedPoint GetResearchProgress(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x2b8acd0
    bool SetResearchProgress(GameCore::TechTypes eTech, GameCore::FixedPoint iNewValue);
    // XP2 declaration 0x2b8ac20
    bool ChangeCurrentResearchProgress(GameCore::FixedPoint xChange);
    // XP2 declaration 0x2b8aa80
    bool ChangeResearchProgress(GameCore::TechTypes eTech, GameCore::FixedPoint xChange);
    // XP2 declaration 0x2b8b010
    bool MoreToResearch() const;
    // XP2 declaration 0x2b8acb0
    int GetResearchCost(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x2b8d970
    int GetNumTechsResearched(bool bIncludeRepeatedTechs) const;
    // XP2 declaration 0x2b8ac60
    bool HasTech(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x2b8b0f0
    void SetTech(GameCore::TechTypes eTech, bool bValue);
    // XP2 declaration 0x2b8c6b0
    void SetAllTechsByPreviousEra(GameCore::EraTypes eEraType);
    // XP2 declaration 0x2b8c830
    uint NumTechs() const;
    // XP2 declaration 0x2b8c840
    bool HasTechFor(GameCore::UnitTypes unit) const;
    // XP2 declaration 0x2b8c940
    bool HasTechFor(GameCore::BuildingTypes building) const;
    // XP2 declaration 0x2b8ca40
    bool HasTechFor(GameCore::ImprovementTypes improvement) const;
    // XP2 declaration 0x2b8cb40
    bool HasTechFor(GameCore::DistrictTypes district) const;
    // XP2 declaration 0x2422400
    void ChangeModifiedBoost(int iBoost);
    // XP2 declaration 0x2b8e860
    int GetModifiedBoost() const;
    // XP2 declaration 0x2b8c170
    bool HasBoostBeenTriggered(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x2b8cc40
    bool CanTriggerBoost(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x2b8c1c0
    void TriggerBoost(GameCore::TechTypes eTech, GameCore::BoostSource eSource);
    // XP2 declaration 0x2b8cd10
    void ReverseBoost(GameCore::TechTypes eTech);
    // XP2 declaration 0x2b8cd70
    void GrantRandomBoostsByEra(int iNumFreeBoosts, GameCore::EraTypes eStartEra, GameCore::EraTypes eEndEra);
    // XP2 declaration 0x2b8d010
    void GrantAllBoostsByEra(GameCore::EraTypes eStartEra, GameCore::EraTypes eEndEra);
    // XP2 declaration 0x2b8d220
    void GrantRandomBoostGoodyHut(int iNumFreeBoosts, GameCore::BoostSource eSource);
    // XP2 declaration 0x2b8d500
    void GrantRandomTechs(int iNumTechs);
    // XP2 declaration 0x2b8d680
    void SetNumFreeTechBoostOnNewEra(int numBoosts, bool applyImmediately);
    bool GetNumFreeTechBoostOnNewEra();
    // XP2 declaration 0x2b8e8e0
    int GetFreeTechBoostWonderEra() const;
    // XP2 declaration 0x2421250
    void ChangeFreeTechBoostWonderEra(int iChange);
    // XP2 declaration 0x2b8d710
    GameCore::TechTypes FindBestTechtoStealFromPlayer(GameCore::PlayerTypes targetPlayer) const;
    // XP2 declaration 0x2189570
    const GameCore::Player::Techs::ResearchQueue & GetResearchQueue() const;
    // XP2 declaration 0x2b8d8e0
    int GetPercentCompleteAllTechs() const;
    // XP2 declaration 0x2b8abe0
    void NotifyIfTechChange() const;
    // XP2 declaration 0x2b8d9e0
    void OnPlayerEraChanged(GameCore::Player::Instance * player, GameCore::EraTypes eraType);
    // XP2 declaration 0x2b8da30
    void OnPlayerTechResearched(GameCore::Player::Instance * player, GameCore::TechTypes techType);
    // XP2 declaration 0x2b8db60
    void OnBuildingConstructed(GameCore::City::Instance * city, GameCore::BuildingTypes building, int plotIndex, bool originalConstruction);
private:
    int CalculateTechTreeDepth();
    static int GetTreeDepth(GameCore::TechTypes, const ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > &);
};

} // namespace GameCore::Player

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Player {
inline const GameCore::Player::Techs::ResearchQueue & Techs::GetResearchQueue() const {
    return m_kResearchQueue.get();
}
}
namespace GameCore::Player {
inline void Techs::ChangeFreeTechBoostWonderEra(int iChange) {
    m_iFreeTechBoostWonderEra.edit() += iChange;
}
}
namespace GameCore::Player {
inline void Techs::ChangeModifiedBoost(int iBoost) {
    m_iModifiedBoost.edit() += iBoost;
}
}
namespace GameCore::Player {
inline void Techs::ChangeScienceRateChange(GameCore::FixedPoint xDelta) {
    SetScienceRateChange(GetScienceRateChange() + xDelta);
}
}

namespace GameCore::Player {
inline const GameCore::Player::Instance & Techs::GetPlayer() const {
    return *m_pPlayer;
}
}
namespace GameCore::Player {
inline GameCore::Player::Instance & Techs::EditPlayer() {
    return *m_pPlayer;
}
}
namespace GameCore::Player {
inline GameCore::FixedPoint Techs::GetScienceRateChange() const {
    return m_xScienceRateChange.get();
}
}
namespace GameCore::Player {
inline int Techs::GetModifiedBoost() const {
    return m_iModifiedBoost.get();
}
}
namespace GameCore::Player {
inline int Techs::GetFreeTechBoostWonderEra() const {
    return m_iFreeTechBoostWonderEra.get();
}
}

namespace GameCore::Player {
inline int Techs::GetTurnsLeft(GameCore::TechTypes eTech) const {
    return GetTurnsLeft(eTech, GetScienceYield());
}
}

namespace GameCore::Player::Detail {

template<class Repeated>
inline __attribute__((always_inline)) int CountTechs(
    const ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0>>& known,
    const Repeated& repeats, bool includeRepeated) {
    std::ptrdiff_t count = 0;
    for (bool researched : known) count += researched;
    if (includeRepeated) return static_cast<int>(count) + repeats.get();
    return static_cast<int>(count);
}

} // namespace GameCore::Player::Detail
