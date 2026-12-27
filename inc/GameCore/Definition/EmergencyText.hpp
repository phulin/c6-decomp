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

class EmergencyText final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_TypeHash;
    ::String::Basic m_Type;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Description;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_DescriptionShorter;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ExtraEffects;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ExtraFailureRewards;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ExtraRewards;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Flavor;
public:
    // XP2 declaration 0x2231fb0
    EmergencyText() = default;
    // XP2 declaration 0x227b6f0
    // XP2 declaration 0x227b750
    virtual ~EmergencyText();
    EmergencyText(const GameCore::Definition::EmergencyText &);
    EmergencyText(GameCore::Definition::EmergencyText &&);
    GameCore::Definition::EmergencyText & operator=(const GameCore::Definition::EmergencyText &);
    GameCore::Definition::EmergencyText & operator=(GameCore::Definition::EmergencyText &&);
    // XP2 declaration 0x22900c0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22320b0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c7c60
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22c8190
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231bd90
    const char * GetTypeName() const;
    // XP2 declaration 0x272ea40
    const char * GetDescription() const;
    // XP2 declaration 0x21f7570
    void SetDescription(const char * description);
    // XP2 declaration 0x272ea70
    const char * GetDescriptionShorter() const;
    // XP2 declaration 0x21f75d0
    void SetDescriptionShorter(const char * descriptionShorter);
    // XP2 declaration 0x272ec00
    const char * GetExtraEffects() const;
    // XP2 declaration 0x21f7630
    void SetExtraEffects(const char * extraEffects);
    const char * GetExtraFailureRewards() const;
    // XP2 declaration 0x21f7690
    void SetExtraFailureRewards(const char * extraFailureRewards);
    // XP2 declaration 0x272ec30
    const char * GetExtraRewards() const;
    // XP2 declaration 0x21f76f0
    void SetExtraRewards(const char * extraRewards);
    // XP2 declaration 0x272ebd0
    const char * GetFlavor() const;
    // XP2 declaration 0x21f7750
    void SetFlavor(const char * flavor);
    const char * GetType() const;
    // XP2 declaration 0x21f77b0
    void SetType(const char * type);
    // XP2 declaration 0x231bd60
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
