#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class GameSpeed_Scaling : public IProperties {
public:
    DefinitionReferenceCollection<GameSpeed_Duration> m_GameSpeedDurationCollection{};

    // Linux XP2 RVA 0x2be59d0
    [[nodiscard]] const DefinitionReferenceCollection<GameSpeed_Duration>& GetGameSpeedDurationCollection() const { return m_GameSpeedDurationCollection; }

    std::uint32_t m_ScalingTypeHash{};
    std::int32_t m_DefaultCostMultiplier{};

    // Linux XP2 RVA 0x2be5a20
    [[nodiscard]] std::int32_t GetDefaultCostMultiplier() const { return m_DefaultCostMultiplier; }
    // Linux XP2 RVA 0x2be59c0
    [[nodiscard]] std::uint32_t GetScalingTypeHash() const { return m_ScalingTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::GameSpeed_Scaling
    // XP2 declaration 0x2235450
    GameSpeed_Scaling();
    // XP2 declaration 0x227c230
    // XP2 declaration 0x227c270
    virtual ~GameSpeed_Scaling();  // virtual slot 0
    // No separate body
    GameSpeed_Scaling(const GameCore::Definition::GameSpeed_Scaling &);
    // No separate body
    GameSpeed_Scaling(GameCore::Definition::GameSpeed_Scaling &&);
    // No separate body
    GameCore::Definition::GameSpeed_Scaling & operator=(const GameCore::Definition::GameSpeed_Scaling &);
    // No separate body
    GameCore::Definition::GameSpeed_Scaling & operator=(GameCore::Definition::GameSpeed_Scaling &&);
    // XP2 declaration 0x2293b20
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22354e0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ce8e0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22cee10
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231c180
    const char * GetTypeName() const;
    // XP2 declaration 0x22354f0
    void SetDefaultCostMultiplier(int32 defaultCostMultiplier);
    // No separate body
    const char * GetGameSpeedScalingType() const;
    // No separate body
    uint32 GetGameSpeedScalingTypeHash() const;
    // XP2 declaration 0x21f9e20
    void SetGameSpeedScalingType(const char * gameSpeedScalingType);
    // No separate body
    const char * GetGameSpeedType() const;
    // XP2 declaration 0x21f9e60
    void SetGameSpeedType(const char * gameSpeedType);
    // No separate body
    const char * GetScalingType() const;
    // XP2 declaration 0x21f9e80
    void SetScalingType(const char * scalingType);
    // XP2 declaration 0x2294480
    void SetGameSpeedDurationCollection(GameCore::Definition::GameSpeed_DurationReferenceCollection && gameSpeedDurationCollection);
    // XP2 declaration 0x231c150
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_GameSpeedScalingTypeHash;  // offset 0x18
    String::Basic m_GameSpeedScalingType;  // offset 0x28
    String::Basic m_GameSpeedType;  // offset 0x30
    String::Basic m_ScalingType;  // offset 0x38
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::GameSpeed_ScalingCollectionBuilder
namespace GameCore::Definition {
class GameSpeed_ScalingCollectionBuilder {
public:
    // XP2 declaration 0x21f9ec0
    static GameCore::Definition::GameSpeed_Scaling * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f9fa0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f9fb0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GameSpeed_ScalingGameSpeedDurationCollectionPropertyBuilder
namespace GameCore::Definition {
class GameSpeed_ScalingGameSpeedDurationCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GameSpeed_ScalingGameSpeedDurationCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Duration> > {
public:
    // XP2 declaration 0x2294180
    static const char * GetPropertySql();
    // XP2 declaration 0x2294230
    static void AssignProperty(GameCore::Definition::GameSpeed_Scaling * gameSpeed_Scaling, GameCore::Definition::GameSpeed_DurationReferenceCollection && gameSpeedDurationCollection);
};
}
#endif // XP2 scaffold
