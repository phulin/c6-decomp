#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Governor : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2118eb0
    const GameCore::Definition::SecretSocietyReferenceCollection & GetSecretSocietyCollection() const;
    // XP2 declaration 0x21fb3e0
    void SetDescription(const char * description);
    // XP2 declaration 0x21fb400
    void SetGovernorType(const char * governorType);
    // XP2 declaration 0x21fb440
    void SetImage(const char * image);
    // XP2 declaration 0x21fb460
    void SetName(const char * name);
    // XP2 declaration 0x21fb480
    void SetShortTitle(const char * shortTitle);
    // XP2 declaration 0x21fb4a0
    void SetTitle(const char * title);
    // XP2 declaration 0x21fb4c0
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x2236850
    Governor();
    // XP2 declaration 0x2236960
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2236970
    void SetIsAssignCityState(bool assignCityState);
    // XP2 declaration 0x2236980
    void SetIdentityPressure(int32_t identityPressure);
    // XP2 declaration 0x2236990
    void SetTransitionStrength(int32_t transitionStrength);
    // XP2 declaration 0x227c760
    // XP2 declaration 0x227c7d0
    virtual ~Governor();
    // XP2 declaration 0x2294f30
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2295210
    void SetPromotionCollection(GameCore::Definition::GovernorPromotionReferenceCollection && promotionCollection);
    // XP2 declaration 0x2295590
    void SetSecretSocietyCollection(GameCore::Definition::SecretSocietyReferenceCollection && secretSocietyCollection);
    // XP2 declaration 0x22d4070
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c4a0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231c4d0
    const char * GetTypeName() const;
    // XP2 declaration 0x295d3d0
    const char * GetName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_GovernorTypeHash;  // 0x18
    uint32_t m_TraitTypeHash;  // 0x1c
    int32_t m_IdentityPressure;  // 0x20
    int32_t m_TransitionStrength;  // 0x24
    String::Basic m_GovernorType;  // 0x28
    String::Basic m_Image;  // 0x30
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_TraitType;  // 0x38
    bool m_AssignCityState;  // 0x48
    String::Basic m_Description;  // 0x50
    String::Basic m_Name;  // 0x58
    String::Basic m_ShortTitle;  // 0x60
    String::Basic m_Title;  // 0x68
    GameCore::Definition::GovernorPromotionReferenceCollection m_PromotionCollection;  // 0x70
    GameCore::Definition::SecretSocietyReferenceCollection m_SecretSocietyCollection;  // 0x88
};

} // namespace xp2::GameCore::Definition
