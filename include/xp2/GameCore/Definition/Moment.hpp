#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Moment : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2202860
    void SetBackgroundTexture(const char * backgroundTexture);
    // XP2 declaration 0x22028c0
    void SetCommemorationType(const char * commemorationType);
    // XP2 declaration 0x2202920
    void SetDescription(const char * description);
    // XP2 declaration 0x2202940
    void SetIconTexture(const char * iconTexture);
    // XP2 declaration 0x22029a0
    void SetInstanceDescription(const char * instanceDescription);
    // XP2 declaration 0x2202a10
    void SetMaximumGameEra(const char * maximumGameEra);
    // XP2 declaration 0x2202a70
    void SetMinimumGameEra(const char * minimumGameEra);
    // XP2 declaration 0x2202ad0
    void SetMomentIllustrationType(const char * momentIllustrationType);
    // XP2 declaration 0x2202b40
    void SetMomentType(const char * momentType);
    // XP2 declaration 0x2202b80
    void SetName(const char * name);
    // XP2 declaration 0x2202ba0
    void SetObsoleteEra(const char * obsoleteEra);
    // XP2 declaration 0x223ed30
    Moment();
    // XP2 declaration 0x223eee0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x223eef0
    // DWARF: void SetEraScore(const GameCore::Optional<int> & eraScore);
    void SetEraScore(const xp2::Type<"GameCore::Optional<int>"> & eraScore);
    // XP2 declaration 0x223ef00
    void SetInterestLevel(int32_t interestLevel);
    // XP2 declaration 0x223ef10
    // DWARF: void SetRepeatTurnCooldown(const GameCore::Optional<int> & repeatTurnCooldown);
    void SetRepeatTurnCooldown(const xp2::Type<"GameCore::Optional<int>"> & repeatTurnCooldown);
    // XP2 declaration 0x227df80
    // XP2 declaration 0x227e010
    virtual ~Moment();
    // XP2 declaration 0x2299d30
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2299d50
    void SetCommemorationReference(const GameCore::Definition::CommemorationType * commemorationReference);
    // XP2 declaration 0x2299d80
    void SetMaximumGameEraReference(const GameCore::Definition::Era * maximumGameEraReference);
    // XP2 declaration 0x2299db0
    void SetMinimumGameEraReference(const GameCore::Definition::Era * minimumGameEraReference);
    // XP2 declaration 0x2299de0
    void SetObsoleteEraReference(const GameCore::Definition::Era * obsoleteEraReference);
    // XP2 declaration 0x22e6490
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231cf40
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231cf70
    const char * GetTypeName() const;
    // XP2 declaration 0x242fb40
    const char * GetCommemorationType() const;
    // XP2 declaration 0x2792100
    int32_t GetInterestLevel() const;
    // XP2 declaration 0x2792530
    const char * GetMomentType() const;
    // XP2 declaration 0x295be90
    uint32_t GetCollectionIndex() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_MomentTypeHash;  // 0x18
    int32_t m_InterestLevel;  // 0x1c
    xp2::Type<"GameCore::Optional<int>"> m_EraScore;  // 0x20
    xp2::Type<"GameCore::Optional<int>"> m_RepeatTurnCooldown;  // 0x28
    String::Basic m_MomentType;  // 0x30
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_BackgroundTexture;  // 0x38
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_CommemorationType;  // 0x48
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_IconTexture;  // 0x58
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_MaximumGameEra;  // 0x68
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_MinimumGameEra;  // 0x78
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_MomentIllustrationType;  // 0x88
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_ObsoleteEra;  // 0x98
    String::Basic m_Description;  // 0xa8
    String::Basic m_Name;  // 0xb0
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_InstanceDescription;  // 0xb8
    const GameCore::Definition::CommemorationType * m_CommemorationReference;  // 0xc8
    const GameCore::Definition::Era * m_MaximumGameEraReference;  // 0xd0
    const GameCore::Definition::Era * m_MinimumGameEraReference;  // 0xd8
    const GameCore::Definition::Era * m_ObsoleteEraReference;  // 0xe0
};

} // namespace xp2::GameCore::Definition
