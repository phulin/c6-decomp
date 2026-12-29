#pragma once
namespace GameCore::Exports { class PlayerTechs; }

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Player { class Instance; }
namespace GameCore::Cache::PlayerTechs::EventStream { class Entry; }
namespace GameCore::Player { class Techs; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerTechs_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Cache::Player {

class Techs {
    friend class ::GameCore::Exports::PlayerTechs;
public:
    struct Values;
private:
    using ResearchQueue = ::Types::Vector<GameCore::TechTypes, ::Types::LinearAlloc::Default<1, 0> >;
    using BoolArray = ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> >;
    using FixedPointArray = ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> >;
public:
    struct Values {
        GameCore::Cache::Player::Techs::BoolArray m_abHasTech;
        GameCore::Cache::Player::Techs::BoolArray m_abTechRevealed;
        GameCore::Cache::Player::Techs::BoolArray m_abBoostTriggered;
        GameCore::Cache::Player::Techs::BoolArray m_abCanTriggerBoost;
        GameCore::Cache::Player::Techs::FixedPointArray m_axResearchProgress;
        GameCore::Cache::Player::Techs::ResearchQueue m_kResearchQueue;
        GameAttribute m_ScienceYield;
        GameCore::PlayerTechs::Reflection::Variants1 m_kVariants;
    };
private:
    GameCore::Cache::Player::Instance * m_pkPlayer;
    GameCore::Cache::Player::Techs::Values m_kValues;
    std::vector<int, std::allocator<int> > m_TurnsLeftForTech;
public:
    // XP2 declaration 0x27ec5d0
    Techs(GameCore::Cache::Player::Instance * pkPlayer);
    // XP2 declaration 0x27ec600
    ~Techs();
    // XP2 declaration 0x27ec620
    void Initialize(const GameCore::Player::Techs * pkTechs, bool bInitailizeChildObjects);
    // XP2 declaration 0x27ec6a0
    void Uninitialize();
    // XP2 declaration 0x27ec630
    void Update(const GameCore::Player::Techs * pkTechs, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27ec9d0
    void Update(const GameCore::Cache::PlayerTechs::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x27a8be0
    GameCore::FixedPoint GetScienceYield() const;
    // XP2 declaration 0x27eca90
    std::string GetScienceYieldToolTip() const;
    // XP2 declaration 0x27ecae0
    bool IsResearchingTech(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x27a8d50
    GameCore::TechTypes GetResearchingTech() const;
    // XP2 declaration 0x27ecb10
    int GetResearchCost(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x27a8e50
    GameCore::FixedPoint GetResearchProgress(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x27a8b30
    int GetTurnsLeft() const;
    // XP2 declaration 0x27ecb40
    int GetTurnsLeft(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x27ecb70
    bool CanResearch(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x27a8b00
    const GameCore::Cache::Player::Techs::ResearchQueue & GetResearchQueue() const;
    // XP2 declaration 0x27a8b40
    bool HasTech(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x27a8f20
    bool IsTechRevealed(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x27a8ea0
    bool HasBoostBeenTriggered(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x27a8ee0
    bool CanTriggerBoost(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x27ec760
    static void Fill(const GameCore::Player::Techs * pkTechs, GameCore::Cache::Player::Techs::Values & kValues, bool bUpdateChildObjects);
    // XP2 declaration 0x27ec6b0
    static void Check(const GameCore::Player::Techs * pkTechs, const GameCore::Cache::Player::Techs::Values & kValues);
    // XP2 declaration 0x27ecab0
    static void Fill(const GameCore::Player::Techs * pkTechs, GameCore::PlayerTechs::Reflection::Variants1 * pkBuffer);
    // XP2 declaration 0x27ec950
    static void GetTurnsLeftForTechs(const GameCore::Player::Techs * pkTechs, std::vector<int, std::allocator<int> > & rTurnsLeftForTech, GameCore::FixedPoint xScienceYield);
};

} // namespace GameCore::Cache::Player

#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Reconstruction/inc/Localization/String.hpp"
namespace GameCore::Cache::Player {
inline int Techs::GetTurnsLeft() const {
    return m_kValues.m_kVariants.m_iTurnsLeft;
}
}
namespace GameCore::Cache::Player {
inline bool Techs::HasTech(GameCore::TechTypes eTech) const {
    const int index = static_cast<int>(eTech);
    return static_cast<unsigned>(index) < m_kValues.m_abHasTech.size() ? m_kValues.m_abHasTech[index] : false;
}
}
namespace GameCore::Cache::Player {
inline GameCore::TechTypes Techs::GetResearchingTech() const {
    return m_kValues.m_kVariants.m_eCurrentResearch;
}
}
namespace GameCore::Cache::Player {
inline bool Techs::HasBoostBeenTriggered(GameCore::TechTypes eTech) const {
    const int index = static_cast<int>(eTech);
    return static_cast<unsigned>(index) < m_kValues.m_abBoostTriggered.size() ? m_kValues.m_abBoostTriggered[index] : false;
}
}
namespace GameCore::Cache::Player {
inline bool Techs::CanTriggerBoost(GameCore::TechTypes eTech) const {
    const int index = static_cast<int>(eTech);
    if (static_cast<unsigned>(index) < m_kValues.m_abBoostTriggered.size())
        return m_kValues.m_abCanTriggerBoost[index];
    return false;
}
}
namespace GameCore::Cache::Player {
inline bool Techs::IsTechRevealed(GameCore::TechTypes eTech) const {
    const int index = static_cast<int>(eTech);
    return static_cast<unsigned>(index) < m_kValues.m_abTechRevealed.size() ? m_kValues.m_abTechRevealed[index] : false;
}
}
namespace GameCore::Cache::Player {
inline GameCore::FixedPoint Techs::GetScienceYield() const {
    return m_kValues.m_ScienceYield.Value();
}
}
namespace GameCore::Cache::Player {
inline GameCore::FixedPoint Techs::GetResearchProgress(GameCore::TechTypes eTech) const {
    const int index = static_cast<int>(eTech);
    if (static_cast<unsigned>(index) < m_kValues.m_axResearchProgress.size()) return m_kValues.m_axResearchProgress[index];
    return FixedPointT<8>{-1};
}
}
namespace GameCore::Cache::Player {
inline const GameCore::Cache::Player::Techs::ResearchQueue & Techs::GetResearchQueue() const {
    return m_kValues.m_kResearchQueue;
}
}
namespace GameCore::Cache::Player {
inline Techs::~Techs() = default;
}
