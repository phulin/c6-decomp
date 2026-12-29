#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class EmergencyAlliance; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class Discussion final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_DiscussionTypeHash;
    uint32 m_ProposalTypeHash;
    uint32 m_EmergencyTypeHash;
    ::String::Basic m_Description;
    ::String::Basic m_DiscussionType;
    ::String::Basic m_Name;
    ::String::Basic m_ProposalType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_EmergencyType;
    GameCore::Definition::CongressAiChangeReferenceCollection m_AiChangeCollectionReference;
    const GameCore::Definition::EmergencyAlliance * m_EmergencyReference;
public:
    // XP2 declaration 0x222e170
    Discussion() = default;
    // XP2 declaration 0x227abc0
    // XP2 declaration 0x227ac20
    Discussion(const GameCore::Definition::Discussion &);
    Discussion(GameCore::Definition::Discussion &&);
    GameCore::Definition::Discussion & operator=(const GameCore::Definition::Discussion &);
    GameCore::Definition::Discussion & operator=(GameCore::Definition::Discussion &&);
    // XP2 declaration 0x210e4b0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x222e230
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2038e00
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c2350
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x20511f0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231ba20
    const char * GetTypeName() const;
    // XP2 declaration 0x27ba8d0
    const char * GetDescription() const;
    // XP2 declaration 0x21f45b0
    void SetDescription(const char * description);
    // XP2 declaration 0x2c4feb0
    const char * GetDiscussionType() const;
    // XP2 declaration 0x2c4f9d0
    uint32 GetDiscussionTypeHash() const;
    // XP2 declaration 0x21f45d0
    void SetDiscussionType(const char * discussionType);
    // XP2 declaration 0x2c4f9a0
    const char * GetEmergencyType() const;
    // XP2 declaration 0x27ba8c0
    uint32 GetEmergencyTypeHash() const;
    // XP2 declaration 0x21f4610
    void SetEmergencyType(const char * emergencyType);
    // XP2 declaration 0x27ba8b0
    const char * GetName() const;
    // XP2 declaration 0x21f4690
    void SetName(const char * name);
    const char * GetProposalType() const;
    // XP2 declaration 0x27ba890
    uint32 GetProposalTypeHash() const;
    // XP2 declaration 0x21f46b0
    void SetProposalType(const char * proposalType);
    // XP2 declaration 0x203bba0
    const GameCore::Definition::CongressAiChangeReferenceCollection & GetAiChangeCollectionReference() const;
    // XP2 declaration 0x228d0b0
    void SetAiChangeCollectionReference(GameCore::Definition::CongressAiChangeReferenceCollection && aiChangeCollectionReference);
    // XP2 declaration 0x2038dd0
    const GameCore::Definition::EmergencyAlliance * GetEmergencyReference() const;
    // XP2 declaration 0x228d1d0
    void SetEmergencyReference(const GameCore::Definition::EmergencyAlliance * emergencyReference);
    // XP2 declaration 0x231b9f0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Discussion; }

namespace GameCore::Definition {

class DiscussionCollectionBuilder {
public:
    // XP2 declaration 0x21f46f0
    static GameCore::Definition::Discussion * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f4820
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f4830
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline uint32 GameCore::Definition::Discussion::GetTypeHash() const {
    return m_DiscussionTypeHash;
}
inline int32 GameCore::Definition::Discussion::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Discussion::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Discussion::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Discussion::GetEmergencyTypeHash() const {
    return m_EmergencyTypeHash;
}

namespace GameCore::Definition {
inline void Discussion::SetEmergencyReference(const GameCore::Definition::EmergencyAlliance * emergencyReference) { m_EmergencyReference = emergencyReference; }
}
namespace GameCore::Definition {
inline void Discussion::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * Discussion::GetTypeName() const {
    return m_DiscussionType.c_str();
}
}
namespace GameCore::Definition {
inline const char * Discussion::GetName() const {
    return m_Name.c_str();
}
}
namespace GameCore::Definition {
inline const char * Discussion::GetEmergencyType() const { return m_EmergencyType.IsValid() ? m_EmergencyType.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const char * Discussion::GetDiscussionType() const {
    return m_DiscussionType.c_str();
}
}
namespace GameCore::Definition {
inline const CongressAiChangeReferenceCollection & Discussion::GetAiChangeCollectionReference() const {
    return m_AiChangeCollectionReference;
}
}
namespace GameCore::Definition {
inline void Discussion::SetAiChangeCollectionReference(CongressAiChangeReferenceCollection && aiChangeCollectionReference) {
    m_AiChangeCollectionReference = std::move(aiChangeCollectionReference);
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2038e00
inline uint32 Discussion::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2c4f9d0
inline uint32 Discussion::GetDiscussionTypeHash() const {
    return m_DiscussionTypeHash;
}

// Linux XP2 RVA 0x2038dd0
inline const GameCore::Definition::EmergencyAlliance * Discussion::GetEmergencyReference() const { return m_EmergencyReference; }

} // namespace GameCore::Definition

// Linux XP2 RVA 0x27ba890
inline uint32 GameCore::Definition::Discussion::GetProposalTypeHash() const {
    return m_ProposalTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x27ba8d0
inline const char * Discussion::GetDescription() const {
    return m_Description.c_str();
}

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

namespace GameCore::Definition {

// XP2 declaration 0x21f4840
void ResolveReferences_DiscussionAiChangeCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiscussionCollection & discussion, const GameCore::Definition::CongressAiChangeCollection & congressAiChangeDefinitions);
// XP2 declaration 0x21f4850
void ResolveReferences_DiscussionEmergencyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiscussionCollection & discussion, const GameCore::Definition::EmergencyAllianceCollection & emergencyAllianceDefinitions);

} // namespace GameCore::Definition
