#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class EmergencyText : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21f7570
    void SetDescription(const char * description);
    // XP2 declaration 0x21f75d0
    void SetDescriptionShorter(const char * descriptionShorter);
    // XP2 declaration 0x21f7630
    void SetExtraEffects(const char * extraEffects);
    // XP2 declaration 0x21f7690
    void SetExtraFailureRewards(const char * extraFailureRewards);
    // XP2 declaration 0x21f76f0
    void SetExtraRewards(const char * extraRewards);
    // XP2 declaration 0x21f7750
    void SetFlavor(const char * flavor);
    // XP2 declaration 0x21f77b0
    void SetType(const char * type);
    // XP2 declaration 0x2231fb0
    EmergencyText();
    // XP2 declaration 0x22320b0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227b6f0
    // XP2 declaration 0x227b750
    virtual ~EmergencyText();
    // XP2 declaration 0x22900c0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22c7c60
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x22c8190
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231bd60
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231bd90
    const char * GetTypeName() const;
    // XP2 declaration 0x272ea40
    const char * GetDescription() const;
    // XP2 declaration 0x272ea70
    const char * GetDescriptionShorter() const;
    // XP2 declaration 0x272ebd0
    const char * GetFlavor() const;
    // XP2 declaration 0x272ec00
    const char * GetExtraEffects() const;
    // XP2 declaration 0x272ec30
    const char * GetExtraRewards() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_TypeHash;  // 0x18
    String::Basic m_Type;  // 0x20
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Description;  // 0x28
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_DescriptionShorter;  // 0x38
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_ExtraEffects;  // 0x48
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_ExtraFailureRewards;  // 0x58
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_ExtraRewards;  // 0x68
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Flavor;  // 0x78
};

} // namespace xp2::GameCore::Definition
