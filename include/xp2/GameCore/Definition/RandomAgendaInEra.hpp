#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class RandomAgendaInEra : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2208230
    void SetEraType(const char * eraType);
    // XP2 declaration 0x2208270
    void SetVisibilityType(const char * visibilityType);
    // XP2 declaration 0x2244a80
    RandomAgendaInEra();
    // XP2 declaration 0x2244af0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2244b00
    void SetNumAgendas(int32_t numAgendas);
    // XP2 declaration 0x227f2b0
    // XP2 declaration 0x227f2f0
    virtual ~RandomAgendaInEra();
    // XP2 declaration 0x229c6a0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x229c6c0
    void SetAgendaTagCollection(GameCore::Definition::AgendaTagReferenceCollection && agendaTagCollection);
    // XP2 declaration 0x229c6f0
    void SetEraReference(const GameCore::Definition::Era * eraReference);
    // XP2 declaration 0x229c720
    void SetVisibilityReference(const GameCore::Definition::Visibility * visibilityReference);
    // XP2 declaration 0x22f8000
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x22f8530
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231d9a0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231d9d0
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_EraTypeHash;  // 0x18
    int32_t m_NumAgendas;  // 0x1c
    String::Basic m_EraType;  // 0x20
    String::Basic m_VisibilityType;  // 0x28
    GameCore::Definition::AgendaTagReferenceCollection m_AgendaTagCollection;  // 0x30
    const GameCore::Definition::Era * m_EraReference;  // 0x48
    const GameCore::Definition::Visibility * m_VisibilityReference;  // 0x50
};

} // namespace xp2::GameCore::Definition
