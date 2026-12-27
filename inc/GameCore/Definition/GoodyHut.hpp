#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Improvement; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/GoodyHutSubTypeReferenceCollection.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class GoodyHut final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_GoodyHutTypeHash;
    int32 m_Weight;
    ::String::Basic m_GoodyHutType;
    ::String::Basic m_ImprovementType;
    bool m_ShowMoment : 1;
    const GameCore::Definition::Improvement * m_ImprovementReference;
    GameCore::Definition::GoodyHutSubTypeReferenceCollection m_SubTypeGoodyHutCollection;
public:
    // XP2 declaration 0x22357a0
    GoodyHut() = default;
    // XP2 declaration 0x227c320
    // XP2 declaration 0x227c360
    virtual ~GoodyHut();
    GoodyHut(const GameCore::Definition::GoodyHut &);
    GoodyHut(GameCore::Definition::GoodyHut &&);
    GameCore::Definition::GoodyHut & operator=(const GameCore::Definition::GoodyHut &);
    GameCore::Definition::GoodyHut & operator=(GameCore::Definition::GoodyHut &&);
    // XP2 declaration 0x22945f0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2235810
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2b07e30
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22cf410
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22cf940
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231c1d0
    const char * GetTypeName() const;
    const char * GetGoodyHutType() const;
    uint32 GetGoodyHutTypeHash() const;
    // XP2 declaration 0x21fa0e0
    void SetGoodyHutType(const char * goodyHutType);
    const char * GetImprovementType() const;
    // XP2 declaration 0x21fa120
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x29eb690
    bool IsShowMoment() const;
    // XP2 declaration 0x2235820
    void SetIsShowMoment(bool showMoment);
    // XP2 declaration 0x2b07a20
    int32 GetWeight() const;
    // XP2 declaration 0x2235830
    void SetWeight(int32 weight);
    // XP2 declaration 0x2b07a10
    const GameCore::Definition::Improvement * GetImprovementReference() const;
    // XP2 declaration 0x2294610
    void SetImprovementReference(const GameCore::Definition::Improvement * improvementReference);
    // XP2 declaration 0x2b07a30
    const GameCore::Definition::GoodyHutSubTypeReferenceCollection & GetSubTypeGoodyHutCollection() const;
    // XP2 declaration 0x2294900
    void SetSubTypeGoodyHutCollection(GameCore::Definition::GoodyHutSubTypeReferenceCollection && subTypeGoodyHutCollection);
    // XP2 declaration 0x231c1a0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
