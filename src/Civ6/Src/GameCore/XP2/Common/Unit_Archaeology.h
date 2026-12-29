#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;
namespace GameCore::Cache::Unit { class Archaeology; }
namespace GameCore::City { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_Movement_PlotList.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitArchaeology_Reflection.h"

namespace GameCore::Unit { class Archaeology; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Unit::Archaeology &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Unit::Archaeology &);
}

namespace GameCore::Unit {

class Archaeology {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Unit::Archaeology &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Unit::Archaeology &);
    friend class GameCore::Cache::Unit::Archaeology;
public:
    using Variants = GameCore::UnitArchaeology::Reflection::Variants1;
private:
    GameCore::ParentPtr<GameCore::Unit::Instance> m_pUnit;
    GameCore::Unit::Archaeology::Variants m_kVariants;
    GameCore::Message::Handle m_homeCityDestroyed;
public:
    // XP2 declaration 0x2c12010
    Archaeology();
    Archaeology(GameCore::Unit::Archaeology &&);
    // XP2 declaration 0x2c12040
    ~Archaeology();
    // XP2 declaration 0x2c39e90
    GameCore::Unit::Archaeology & operator=(GameCore::Unit::Archaeology && rhs);
    // XP2 declaration 0x2c12090
    void Initialize(GameCore::Unit::Instance * pUnit);
    // XP2 declaration 0x2c120d0
    void Reset();
    // XP2 declaration 0x203b770
    GameCore::IDType GetHomeCityID() const;
    // XP2 declaration 0x28bcd60
    void SetHomeCityID(GameCore::IDType iValue);
    // XP2 declaration 0x26b2320
    GameCore::BuildingTypes GetHomeBuilding() const;
    // XP2 declaration 0x28bcd70
    void SetHomeBuilding(GameCore::BuildingTypes eNewValue);
    // XP2 declaration 0x2d9dc90
    int GetArtifactIndex() const;
    // XP2 declaration 0x297aba0
    void SetArtifactIndex(int iValue);
    // XP2 declaration 0x265b2d0
    GameCore::GreatWorkListIndex GetGreatWorkIndex() const;
    // XP2 declaration 0x297abb0
    void SetGreatWorkIndex(GameCore::GreatWorkListIndex iValue);
    // XP2 declaration 0x203b7a0
    bool IsCanExtractSeaArtifacts() const;
    // XP2 declaration 0x24228c0
    void SetCanExtractSeaArtifacts(bool bNewValue);
    // XP2 declaration 0x26b22f0
    bool IsChoosingArtifact() const;
    // XP2 declaration 0x2b59770
    void SetChoosingArtifact(bool bNewValue);
    // XP2 declaration 0x2c11f70
    void SetHomeCityCallback();
    // XP2 declaration 0x2c120f0
    void OnHomeCityDestroyed(GameCore::City::Instance * city, GameCore::BuildingTypes building, int, bool);
    // XP2 declaration 0x2c121d0
    void GetActivationPlots(GameCore::Unit::Movement::PlotList & plotList, int range) const;
    // XP2 declaration 0x2c12390
    bool GetExtractArtifact(const GameCore::Map::Plot::Instance * pkPlot) const;
    // XP2 declaration 0x2c12520
    AutoVariableString toString() const;
};

inline void Archaeology::SetCanExtractSeaArtifacts(bool bNewValue) {
    m_kVariants.m_bCanExtractSeaArtifacts = bNewValue;
}
}
namespace GameCore::Unit {
inline GreatWorkListIndex Archaeology::GetGreatWorkIndex() const {
    return m_kVariants.m_iGreatWorkIndex;
}
}
namespace GameCore::Unit {
inline bool Archaeology::IsChoosingArtifact() const {
    return m_kVariants.m_bChoosingArtifact;
}
}
namespace GameCore::Unit {
inline BuildingTypes Archaeology::GetHomeBuilding() const {
    return m_kVariants.m_eHomeBuilding;
}
}
namespace GameCore::Unit {
inline void Archaeology::SetArtifactIndex(int iValue) {
    m_kVariants.m_iArtifactIndex = iValue;
}
}
namespace GameCore::Unit {
inline void Archaeology::SetGreatWorkIndex(GreatWorkListIndex iValue) {
    m_kVariants.m_iGreatWorkIndex = iValue;
}
}
namespace GameCore::Unit {
inline void Archaeology::SetChoosingArtifact(bool bNewValue) {
    m_kVariants.m_bChoosingArtifact = bNewValue;
}
}
namespace GameCore::Unit {
inline int Archaeology::GetArtifactIndex() const {
    return m_kVariants.m_iArtifactIndex;
}
}
namespace GameCore::Unit {
inline void Archaeology::SetHomeCityID(IDType iValue) {
    m_kVariants.m_kHomeCityID = iValue;
}
}
namespace GameCore::Unit {
inline void Archaeology::SetHomeBuilding(BuildingTypes eNewValue) {
    m_kVariants.m_eHomeBuilding = eNewValue;
    SetHomeCityCallback();
}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Unit {
inline Archaeology& Archaeology::operator=(Archaeology && rhs) = default;
}

namespace GameCore::Unit {

// Linux XP2 RVA 0x203b770
inline IDType Archaeology::GetHomeCityID() const {
    return m_kVariants.m_kHomeCityID;
}

// Linux XP2 RVA 0x203b7a0
inline bool Archaeology::IsCanExtractSeaArtifacts() const {
    return m_kVariants.m_bCanExtractSeaArtifacts;
}

} // namespace GameCore::Unit
