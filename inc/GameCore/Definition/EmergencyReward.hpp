#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Optional.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    virtual ~EmergencyReward();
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
