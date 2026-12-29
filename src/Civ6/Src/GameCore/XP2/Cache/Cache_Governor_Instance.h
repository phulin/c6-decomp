#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::City { class Instance; }
namespace GameCore::Cache::Governor::EventStream { class Entry; }
namespace GameCore::Governor { class Instance; }
namespace GameCore { class HashID; }
namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class GovernorID; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Governor_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Cache::Governor {

class Instance {
    using GovernorPromotionTypeArray = ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> >;
protected:
    GameCore::Governor::Reflection::Constants1 m_kConstants;
    GameCore::Governor::Reflection::Variants1 m_kVariants;
    GameCore::Cache::Governor::Instance::GovernorPromotionTypeArray m_abHasPromotion;
public:
    // XP2 declaration 0x276cc60
    Instance();
    // XP2 declaration 0x276cca0
    void Initialize(const GameCore::Governor::Instance * pkGovernor, bool bInitailizeChildObjects);
    // XP2 declaration 0x276cee0
    void Update(const GameCore::Governor::Instance * pkGovernor, bool bUpdateChildObjects, bool bSyncCheck);
    void Update(const GameCore::Cache::Governor::EventStream::Entry &, bool);
    // XP2 declaration 0x27974f0
    int GetID() const;
    // XP2 declaration 0x2797460
    GameCore::Player::GovernorID GetComponentID() const;
    // XP2 declaration 0x2797610
    GameCore::GovernorTypes GetType() const;
    // XP2 declaration 0x27975b0
    const char * GetName() const;
    // XP2 declaration 0x276cf80
    GameCore::Cache::City::Instance * GetAssignedCity() const;
    // XP2 declaration 0x27d8110
    const GameCore::Player::CityID GetAssignedCityID() const;
    // XP2 declaration 0x2797550
    GameCore::PlayerTypes GetOwner() const;
    // XP2 declaration 0x2797630
    int GetTurnsOnSite() const;
    // XP2 declaration 0x2797640
    int GetIdentityPressure() const;
    // XP2 declaration 0x27976a0
    bool IsEstablished() const;
    // XP2 declaration 0x27976c0
    int GetTurnsToEstablish() const;
    // XP2 declaration 0x27976b0
    bool IsGovernCityState() const;
    // XP2 declaration 0x2813050
    bool CanAssignToMajorCiv() const;
    // XP2 declaration 0x276cfe0
    bool HasPromotion(GameCore::HashID ePromotionHash) const;
    // XP2 declaration 0x27976d0
    int GetNeutralizedTurns() const;
    // XP2 declaration 0x276cce0
    static void Fill(const GameCore::Governor::Instance * pkGovernor, GameCore::Governor::Reflection::Constants1 * pkData);
    // XP2 declaration 0x276cd20
    static void Fill(const GameCore::Governor::Instance * pkGovernor, GameCore::Governor::Reflection::Variants1 * pkData, bool bOnlyChanged);
    // XP2 declaration 0x276ce60
    void FillPromotions(const GameCore::Governor::Instance * pkGovernor);
};

} // namespace GameCore::Cache::Governor

#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
namespace GameCore::Cache::Governor {
inline int Instance::GetID() const {
    return m_kVariants.m_iGovernorID;
}
}
namespace GameCore::Cache::Governor {
inline GameCore::PlayerTypes Instance::GetOwner() const {
    return m_kVariants.m_eOwningPlayer;
}
}
namespace GameCore::Cache::Governor {
inline const char * Instance::GetName() const {
    return m_kVariants.m_sGovernorName.c_str();
}
}
namespace GameCore::Cache::Governor {
inline GameCore::GovernorTypes Instance::GetType() const {
    return m_kVariants.m_eGovernorType;
}
}
namespace GameCore::Cache::Governor {
inline int Instance::GetTurnsOnSite() const {
    return m_kVariants.m_iTurnsOnSite;
}
}
namespace GameCore::Cache::Governor {
inline int Instance::GetIdentityPressure() const {
    return m_kVariants.m_iCulturalPressure;
}
}
namespace GameCore::Cache::Governor {
inline bool Instance::IsEstablished() const {
    return m_kVariants.m_bIsEstablished;
}
}
namespace GameCore::Cache::Governor {
inline bool Instance::IsGovernCityState() const {
    return m_kVariants.m_bGovernCityState;
}
}
namespace GameCore::Cache::Governor {
inline int Instance::GetTurnsToEstablish() const {
    return m_kVariants.m_iTurnsToEstablish;
}
}
namespace GameCore::Cache::Governor {
inline int Instance::GetNeutralizedTurns() const {
    return m_kVariants.m_iNeutralizedTurns;
}
}
namespace GameCore::Cache::Governor {
inline const GameCore::Player::CityID Instance::GetAssignedCityID() const {
    return m_kVariants.m_AssignedCityID;
}
}
namespace GameCore::Cache::Governor {
inline bool Instance::CanAssignToMajorCiv() const {
    return m_kVariants.m_bAssignToMajor;
}
}
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Cache::Governor {
inline void Instance::Fill(const GameCore::Governor::Instance* pkGovernor, GameCore::Governor::Reflection::Constants1* pkData) {
    pkData->m_id = pkGovernor->GetID();
    pkData->m_eTypeIndex = pkGovernor->GetType();
    pkData->m_eOriginalOwner = pkGovernor->GetOwner();
}
}
