#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Resolution : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2037af0
    uint32_t GetAITargetChooserHash() const;
    // XP2 declaration 0x210e420
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2214980
    void SetAILuaTargetChooser(const char * aILuaTargetChooser);
    // XP2 declaration 0x22149e0
    void SetAITargetChooser(const char * aITargetChooser);
    // XP2 declaration 0x2214a60
    void SetEarliestEra(const char * earliestEra);
    // XP2 declaration 0x2214ae0
    void SetEffect1Description(const char * effect1Description);
    // XP2 declaration 0x2214b40
    void SetEffect2Description(const char * effect2Description);
    // XP2 declaration 0x2214bb0
    void SetLatestEra(const char * latestEra);
    // XP2 declaration 0x2214c30
    void SetName(const char * name);
    // XP2 declaration 0x2214c50
    void SetResolutionType(const char * resolutionType);
    // XP2 declaration 0x2214c90
    void SetTargetKind(const char * targetKind);
    // XP2 declaration 0x2214cd0
    void SetValidationLua(const char * validationLua);
    // XP2 declaration 0x226b060
    Resolution();
    // XP2 declaration 0x226b1e0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x226b1f0
    void SetIsInjectionOnly(bool injectionOnly);
    // XP2 declaration 0x227f9e0
    // XP2 declaration 0x227fa80
    virtual ~Resolution();
    // XP2 declaration 0x22fc1a0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231dcf0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231f4e0
    void SetAiChangeCollectionReference(GameCore::Definition::CongressAiChangeReferenceCollection && aiChangeCollectionReference);
    // XP2 declaration 0x231f7d0
    void SetEffects(GameCore::Definition::ResolutionEffectReferenceCollection && effects);
    // XP2 declaration 0x280cd30
    uint32_t GetResolutionTypeHash() const;
    // XP2 declaration 0x280cd60
    const char * GetEffect1Description() const;
    // XP2 declaration 0x280cd90
    const char * GetEffect2Description() const;
    // XP2 declaration 0x295e110
    const char * GetName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_ResolutionTypeHash;  // 0x18
    uint32_t m_TargetKindHash;  // 0x1c
    uint32_t m_AITargetChooserHash;  // 0x20
    uint32_t m_EarliestEraHash;  // 0x24
    uint32_t m_LatestEraHash;  // 0x28
    String::Basic m_Name;  // 0x30
    String::Basic m_ResolutionType;  // 0x38
    String::Basic m_TargetKind;  // 0x40
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_AILuaTargetChooser;  // 0x48
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_AITargetChooser;  // 0x58
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_EarliestEra;  // 0x68
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Effect1Description;  // 0x78
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Effect2Description;  // 0x88
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_LatestEra;  // 0x98
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_ValidationLua;  // 0xa8
    bool m_InjectionOnly;  // 0xb8
    GameCore::Definition::CongressAiChangeReferenceCollection m_AiChangeCollectionReference;  // 0xc0
    GameCore::Definition::ResolutionEffectReferenceCollection m_Effects;  // 0xd8
};

} // namespace xp2::GameCore::Definition
