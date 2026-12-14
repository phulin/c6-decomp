#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class RandomAgendaForCivic : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x22080b0
    void SetCivicType(const char * civicType);
    // XP2 declaration 0x22080f0
    void SetVisibilityType(const char * visibilityType);
    // XP2 declaration 0x22446c0
    RandomAgendaForCivic();
    // XP2 declaration 0x2244730
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2244740
    void SetNumAgendas(int32_t numAgendas);
    // XP2 declaration 0x227f220
    // XP2 declaration 0x227f260
    virtual ~RandomAgendaForCivic();
    // XP2 declaration 0x229c240
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x229c510
    void SetAgendaTagCollection(GameCore::Definition::AgendaTagReferenceCollection && agendaTagCollection);
    // XP2 declaration 0x229c5d0
    void SetCivicReference(const GameCore::Definition::Civic * civicReference);
    // XP2 declaration 0x229c660
    void SetVisibilityReference(const GameCore::Definition::Visibility * visibilityReference);
    // XP2 declaration 0x22f77d0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x22f7d00
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231d960
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231d990
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_CivicTypeHash;  // 0x18
    int32_t m_NumAgendas;  // 0x1c
    String::Basic m_CivicType;  // 0x20
    String::Basic m_VisibilityType;  // 0x28
    GameCore::Definition::AgendaTagReferenceCollection m_AgendaTagCollection;  // 0x30
    const GameCore::Definition::Civic * m_CivicReference;  // 0x48
    const GameCore::Definition::Visibility * m_VisibilityReference;  // 0x50
};

} // namespace xp2::GameCore::Definition
