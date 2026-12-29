#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class EmergencyReward final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_EmergencyTypeHash;
    uint32 m_ModifierIDHash;
    ::String::Basic m_EmergencyType;
    ::String::Basic m_ModifierID;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Description;
    bool m_BottomTier : 1;
    bool m_FirstPlace : 1;
    bool m_OnSuccess : 1;
    bool m_TopTier : 1;
public:
    // XP2 declaration 0x2231c20
    EmergencyReward() = default;
    // XP2 declaration 0x227b610
    // XP2 declaration 0x227b650
    EmergencyReward(const GameCore::Definition::EmergencyReward &);
    EmergencyReward(GameCore::Definition::EmergencyReward &&);
    GameCore::Definition::EmergencyReward & operator=(const GameCore::Definition::EmergencyReward &);
    GameCore::Definition::EmergencyReward & operator=(GameCore::Definition::EmergencyReward &&);
    // XP2 declaration 0x2290210
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2231ca0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c7110
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x272e9d0
    bool IsBottomTier() const;
    // XP2 declaration 0x2231cb0
    void SetIsBottomTier(bool bottomTier);
    // XP2 declaration 0x272e980
    const char * GetDescription() const;
    // XP2 declaration 0x21f6c40
    void SetDescription(const char * description);
    const char * GetEmergencyType() const;
    uint32 GetEmergencyTypeHash() const;
    // XP2 declaration 0x21f6ca0
    void SetEmergencyType(const char * emergencyType);
    // XP2 declaration 0x272e9c0
    bool IsFirstPlace() const;
    // XP2 declaration 0x2231cc0
    void SetIsFirstPlace(bool firstPlace);
    // XP2 declaration 0x2939120
    const char * GetModifierID() const;
    uint32 GetModifierIDHash() const;
    // XP2 declaration 0x21f6ce0
    void SetModifierID(const char * modifierID);
    // XP2 declaration 0x272e9b0
    bool IsOnSuccess() const;
    // XP2 declaration 0x2231cd0
    void SetIsOnSuccess(bool onSuccess);
    // XP2 declaration 0x272e9e0
    bool IsTopTier() const;
    // XP2 declaration 0x2231ce0
    void SetIsTopTier(bool topTier);
    // XP2 declaration 0x231bcb0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class EmergencyReward; }

namespace GameCore::Definition {

class EmergencyRewardCollectionBuilder {
public:
    // XP2 declaration 0x21f6d20
    static GameCore::Definition::EmergencyReward * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f6e80
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f6e90
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

// Linux XP2 RVA 0x272e9b0
inline bool GameCore::Definition::EmergencyReward::IsOnSuccess() const {
    return m_OnSuccess;
}

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::EmergencyReward::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::EmergencyReward::SetIsBottomTier(bool bottomTier) {
    this->m_BottomTier = bottomTier;
}
inline void GameCore::Definition::EmergencyReward::SetIsFirstPlace(bool firstPlace) {
    this->m_FirstPlace = firstPlace;
}
inline void GameCore::Definition::EmergencyReward::SetIsOnSuccess(bool onSuccess) {
    this->m_OnSuccess = onSuccess;
}
inline void GameCore::Definition::EmergencyReward::SetIsTopTier(bool topTier) {
    this->m_TopTier = topTier;
}
inline int32 GameCore::Definition::EmergencyReward::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::EmergencyReward::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {
inline void EmergencyReward::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * EmergencyReward::GetDescription() const {
    return m_Description.IsValid() ? m_Description.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const char * EmergencyReward::GetModifierID() const { return m_ModifierID.c_str(); }
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x272e9c0
inline bool EmergencyReward::IsFirstPlace() const {
    return m_FirstPlace;
}

// Linux XP2 RVA 0x272e9d0
inline bool EmergencyReward::IsBottomTier() const {
    return m_BottomTier;
}

// Linux XP2 RVA 0x272e9e0
inline bool EmergencyReward::IsTopTier() const {
    return m_TopTier;
}

} // namespace GameCore::Definition
