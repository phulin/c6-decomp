#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Moment : public IProperties {
public:
    std::optional<std::int32_t> m_EraScore{};
    std::optional<std::int32_t> m_RepeatTurnCooldown{};
    std::string m_Description{};
    std::string m_Name{};
    std::optional<std::string> m_InstanceDescription{};
    const Era* m_MaximumGameEraReference{};
    const Era* m_MinimumGameEraReference{};
    const Era* m_ObsoleteEraReference{};

    // Linux XP2 RVA 0x29e12f0
    [[nodiscard]] const char* GetDescription() const { return m_Description.c_str(); }
    // Linux XP2 RVA 0x29db630
    [[nodiscard]] std::optional<std::int32_t> GetEraScore() const { return m_EraScore; }
    // Linux XP2 RVA 0x29e12c0
    [[nodiscard]] const char* GetInstanceDescription() const { return m_InstanceDescription ? m_InstanceDescription->c_str() : nullptr; }
    // Linux XP2 RVA 0x29db680
    [[nodiscard]] const Era* GetMaximumGameEraReference() const { return m_MaximumGameEraReference; }
    // Linux XP2 RVA 0x29db670
    [[nodiscard]] const Era* GetMinimumGameEraReference() const { return m_MinimumGameEraReference; }
    // Linux XP2 RVA 0x295bea0
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }
    // Linux XP2 RVA 0x29db690
    [[nodiscard]] const Era* GetObsoleteEraReference() const { return m_ObsoleteEraReference; }
    // Linux XP2 RVA 0x29db6a0
    [[nodiscard]] std::optional<std::int32_t> GetRepeatTurnCooldown() const { return m_RepeatTurnCooldown; }

    std::uint32_t m_MomentTypeHash{};

    // Linux XP2 RVA 0x22e69c0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_MomentTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::Moment
    // XP2 declaration 0x223ed30
    Moment();
    // XP2 declaration 0x227df80
    // XP2 declaration 0x227e010
    virtual ~Moment();  // virtual slot 0
    // No separate body
    Moment(const GameCore::Definition::Moment &);
    // No separate body
    Moment(GameCore::Definition::Moment &&);
    // No separate body
    GameCore::Definition::Moment & operator=(const GameCore::Definition::Moment &);
    // No separate body
    GameCore::Definition::Moment & operator=(GameCore::Definition::Moment &&);
    // XP2 declaration 0x2299d30
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223eee0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x295be90
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e6490
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231cf70
    const char * GetTypeName() const;
    // No separate body
    const char * GetBackgroundTexture() const;
    // XP2 declaration 0x2202860
    void SetBackgroundTexture(const char * backgroundTexture);
    // XP2 declaration 0x242fb40
    const char * GetCommemorationType() const;
    // XP2 declaration 0x22028c0
    void SetCommemorationType(const char * commemorationType);
    // XP2 declaration 0x2202920
    void SetDescription(const char * description);
    // XP2 declaration 0x223eef0
    void SetEraScore(const GameCore::Optional<int> & eraScore);
    // No separate body
    const char * GetIconTexture() const;
    // XP2 declaration 0x2202940
    void SetIconTexture(const char * iconTexture);
    // XP2 declaration 0x22029a0
    void SetInstanceDescription(const char * instanceDescription);
    // XP2 declaration 0x2792100
    int32 GetInterestLevel() const;
    // XP2 declaration 0x223ef00
    void SetInterestLevel(int32 interestLevel);
    // No separate body
    const char * GetMaximumGameEra() const;
    // XP2 declaration 0x2202a10
    void SetMaximumGameEra(const char * maximumGameEra);
    // No separate body
    const char * GetMinimumGameEra() const;
    // XP2 declaration 0x2202a70
    void SetMinimumGameEra(const char * minimumGameEra);
    // No separate body
    const char * GetMomentIllustrationType() const;
    // XP2 declaration 0x2202ad0
    void SetMomentIllustrationType(const char * momentIllustrationType);
    // XP2 declaration 0x2792530
    const char * GetMomentType() const;
    // No separate body
    uint32 GetMomentTypeHash() const;
    // XP2 declaration 0x2202b40
    void SetMomentType(const char * momentType);
    // XP2 declaration 0x2202b80
    void SetName(const char * name);
    // No separate body
    const char * GetObsoleteEra() const;
    // XP2 declaration 0x2202ba0
    void SetObsoleteEra(const char * obsoleteEra);
    // XP2 declaration 0x223ef10
    void SetRepeatTurnCooldown(const GameCore::Optional<int> & repeatTurnCooldown);
    // No separate body
    const GameCore::Definition::CommemorationType * GetCommemorationReference() const;
    // XP2 declaration 0x2299d50
    void SetCommemorationReference(const GameCore::Definition::CommemorationType * commemorationReference);
    // XP2 declaration 0x2299d80
    void SetMaximumGameEraReference(const GameCore::Definition::Era * maximumGameEraReference);
    // XP2 declaration 0x2299db0
    void SetMinimumGameEraReference(const GameCore::Definition::Era * minimumGameEraReference);
    // XP2 declaration 0x2299de0
    void SetObsoleteEraReference(const GameCore::Definition::Era * obsoleteEraReference);
    // XP2 declaration 0x231cf40
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    int32 m_InterestLevel;  // offset 0x1c
    String::Basic m_MomentType;  // offset 0x30
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_BackgroundTexture;  // offset 0x38
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_CommemorationType;  // offset 0x48
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_IconTexture;  // offset 0x58
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_MaximumGameEra;  // offset 0x68
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_MinimumGameEra;  // offset 0x78
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_MomentIllustrationType;  // offset 0x88
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_ObsoleteEra;  // offset 0x98
    const GameCore::Definition::CommemorationType * m_CommemorationReference;  // offset 0xc8
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::MomentCollectionBuilder
namespace GameCore::Definition {
class MomentCollectionBuilder {
public:
    // XP2 declaration 0x2202c10
    static GameCore::Definition::Moment * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2202fd0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2202fe0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::MomentCommemorationReferencePropertyBuilder
namespace GameCore::Definition {
class MomentCommemorationReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MomentCommemorationReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2299d00
    static const char * GetPropertySql();
    // XP2 declaration 0x2299d40
    static void AssignProperty(GameCore::Definition::Moment * moment, const GameCore::Definition::CommemorationType * commemorationReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::MomentMaximumGameEraReferencePropertyBuilder
namespace GameCore::Definition {
class MomentMaximumGameEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MomentMaximumGameEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2299d60
    static const char * GetPropertySql();
    // XP2 declaration 0x2299d70
    static void AssignProperty(GameCore::Definition::Moment * moment, const GameCore::Definition::Era * maximumGameEraReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::MomentMinimumGameEraReferencePropertyBuilder
namespace GameCore::Definition {
class MomentMinimumGameEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MomentMinimumGameEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2299d90
    static const char * GetPropertySql();
    // XP2 declaration 0x2299da0
    static void AssignProperty(GameCore::Definition::Moment * moment, const GameCore::Definition::Era * minimumGameEraReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::MomentObsoleteEraReferencePropertyBuilder
namespace GameCore::Definition {
class MomentObsoleteEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MomentObsoleteEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2299dc0
    static const char * GetPropertySql();
    // XP2 declaration 0x2299dd0
    static void AssignProperty(GameCore::Definition::Moment * moment, const GameCore::Definition::Era * obsoleteEraReference);
};
}
#endif // XP2 scaffold
