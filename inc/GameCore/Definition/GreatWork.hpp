#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Era; }
namespace GameCore::Definition { class GreatPersonIndividual; }
namespace GameCore::Definition { class GreatWorkObjectType; }

#include "GameCore/Definition/BuildingReferenceCollection.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/GreatWork_YieldChangeReferenceCollection.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Optional.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class GreatWork final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_GreatWorkObjectTypeHash;
    uint32 m_GreatWorkTypeHash;
    int32 m_Tourism;
    ::String::Basic m_GreatWorkObjectType;
    ::String::Basic m_GreatWorkType;
    ::String::Basic m_Name;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Audio;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_EraType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_GreatPersonIndividualType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Image;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Quote;
    GameCore::Definition::BuildingReferenceCollection m_BuildingCollection;
    const GameCore::Definition::Era * m_EraReference;
    const GameCore::Definition::GreatPersonIndividual * m_GreatPersonReference;
    const GameCore::Definition::GreatWorkObjectType * m_GreatWorkObjectReference;
    GameCore::Definition::GreatWork_YieldChangeReferenceCollection m_YieldChanges;
public:
    // XP2 declaration 0x2238860
    GreatWork() = default;
    // XP2 declaration 0x227cdb0
    // XP2 declaration 0x227ce30
    virtual ~GreatWork();
    GreatWork(const GameCore::Definition::GreatWork &);
    GreatWork(GameCore::Definition::GreatWork &&);
    GameCore::Definition::GreatWork & operator=(const GameCore::Definition::GreatWork &);
    GameCore::Definition::GreatWork & operator=(GameCore::Definition::GreatWork &&);
    // XP2 declaration 0x2296140
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22389a0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x264cd10
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22d8840
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22d8d70
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231c770
    const char * GetTypeName() const;
    const char * GetAudio() const;
    // XP2 declaration 0x21fd440
    void SetAudio(const char * audio);
    const char * GetEraType() const;
    // XP2 declaration 0x21fd4a0
    void SetEraType(const char * eraType);
    // XP2 declaration 0x2869c90
    const char * GetGreatPersonIndividualType() const;
    // XP2 declaration 0x21fd500
    void SetGreatPersonIndividualType(const char * greatPersonIndividualType);
    // XP2 declaration 0x2869ba0
    const char * GetGreatWorkObjectType() const;
    // XP2 declaration 0x264cd00
    uint32 GetGreatWorkObjectTypeHash() const;
    // XP2 declaration 0x21fd560
    void SetGreatWorkObjectType(const char * greatWorkObjectType);
    // XP2 declaration 0x242fb70
    const char * GetGreatWorkType() const;
    // XP2 declaration 0x297aa30
    uint32 GetGreatWorkTypeHash() const;
    // XP2 declaration 0x21fd5a0
    void SetGreatWorkType(const char * greatWorkType);
    const char * GetImage() const;
    // XP2 declaration 0x21fd5e0
    void SetImage(const char * image);
    // XP2 declaration 0x264ce80
    const char * GetName() const;
    // XP2 declaration 0x21fd640
    void SetName(const char * name);
    const char * GetQuote() const;
    // XP2 declaration 0x21fd660
    void SetQuote(const char * quote);
    // XP2 declaration 0x2059310
    int32 GetTourism() const;
    // XP2 declaration 0x22389b0
    void SetTourism(int32 tourism);
    // XP2 declaration 0x26d7520
    const GameCore::Definition::BuildingReferenceCollection & GetBuildingCollection() const;
    // XP2 declaration 0x2296460
    void SetBuildingCollection(GameCore::Definition::BuildingReferenceCollection && buildingCollection);
    // XP2 declaration 0x2059230
    const GameCore::Definition::Era * GetEraReference() const;
    // XP2 declaration 0x2296490
    void SetEraReference(const GameCore::Definition::Era * eraReference);
    // XP2 declaration 0x20591c0
    const GameCore::Definition::GreatPersonIndividual * GetGreatPersonReference() const;
    // XP2 declaration 0x22964c0
    void SetGreatPersonReference(const GameCore::Definition::GreatPersonIndividual * greatPersonReference);
    // XP2 declaration 0x203b8f0
    const GameCore::Definition::GreatWorkObjectType * GetGreatWorkObjectReference() const;
    // XP2 declaration 0x22964f0
    void SetGreatWorkObjectReference(const GameCore::Definition::GreatWorkObjectType * greatWorkObjectReference);
    // XP2 declaration 0x20592c0
    const GameCore::Definition::GreatWork_YieldChangeReferenceCollection & GetYieldChanges() const;
    // XP2 declaration 0x22967e0
    void SetYieldChanges(GameCore::Definition::GreatWork_YieldChangeReferenceCollection && yieldChanges);
    // XP2 declaration 0x231c740
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
