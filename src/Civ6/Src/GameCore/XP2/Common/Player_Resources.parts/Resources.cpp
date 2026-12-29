#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableCopy.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/Serialization/GameCore/Player/Resources.cpp.h"

namespace Serialization {

static const int CurrentVersion_Player_Resources = 16;

// Linux XP2 RVA 0x2b6b0f0
OStream& operator<<(OStream& stream, const GameCore::Player::Resources& value) {
    stream << CurrentVersion_Player_Resources;
    WriteIndexHashArray(stream, value.m_aFreeResourceVisibility.get().begin(),
                        GameCore::Definitions::GetResourceDefinitions());
    stream << value.m_iExtraAmenitiesPerOwnedLuxuryResource;
    stream << value.m_iExtraAmenitiesPerOwnedBonusResource;
    stream << value.m_bFullAccessOneStrategic;
    stream << value.m_iPreventHarvestResource;
    WriteIndexHashArray(stream, value.m_aResourceOwnership.get().begin(),
                        GameCore::Definitions::GetResourceDefinitions());
    stream << value.m_aAccumulatedResourcePerTurn;
    stream << value.m_aLuxuryAllocations;
    WriteIndexHashArray(stream, value.m_aiReservedResources.get().begin(),
                        GameCore::Definitions::GetResourceDefinitions());
    WriteIndexHashArray(stream, value.m_aiBannedResources.get().begin(),
                        GameCore::Definitions::GetResourceDefinitions());
    WriteIndexHashArray(stream, value.m_aiNoCapResources.get().begin(),
                        GameCore::Definitions::GetResourceDefinitions());
    WriteIndexHashArray(stream, value.m_iExportResourceExtracted.get().begin(),
                        GameCore::Definitions::GetResourceDefinitions());
    WriteIndexHashArray(stream, value.m_iImportResourceExtracted.get().begin(),
                        GameCore::Definitions::GetResourceDefinitions());
    WriteIndexHashArray(stream, value.m_iFreeResourcesExtracted.get().begin(),
                        GameCore::Definitions::GetResourceDefinitions());
    WriteIndexHashArray(stream, value.m_aiExtraAccumulationModifier.get().begin(),
                        GameCore::Definitions::GetResourceDefinitions());
    WriteIndexHashArray(stream, value.m_aiResourceStockpileCapModifier.get().begin(),
                        GameCore::Definitions::GetResourceDefinitions());
    WriteIndexHashArray(stream, value.m_aUnitResourceDemandPerTurn.get().begin(),
                        GameCore::Definitions::GetResourceDefinitions());
    WriteIndexHashArray(stream, value.m_aPowerResourceDemandPerTurn.get().begin(),
                        GameCore::Definitions::GetResourceDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2b6b310
IStream& operator>>(IStream& stream, GameCore::Player::Resources& value) {
    int iVersion;
    stream >> iVersion;
    value.Reset();

    if (iVersion <= 1) {
        ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > vUnused;
        int numResources = GameCore::Definitions::GetResourceDefinitions().GetCount();
        vUnused.resize(numResources, 0);
        ReadIndexHashArray(stream, vUnused.data(),
                           GameCore::Definitions::GetResourceDefinitions());
    }

    ReadIndexHashArrayVersioned(stream, value.m_aFreeResourceVisibility.edit().begin(),
                                GameCore::Definitions::GetResourceDefinitions(), iVersion, 3, false);
    ReadVersioned(stream, value.m_iExtraAmenitiesPerOwnedLuxuryResource, iVersion, 4, 0);
    ReadVersioned(stream, value.m_iExtraAmenitiesPerOwnedBonusResource, iVersion, 5, 0);
    ReadVersioned(stream, value.m_bFullAccessOneStrategic, iVersion, 8, 0);
    ReadVersioned(stream, value.m_iPreventHarvestResource, iVersion, 10, 0);

    GameCore::Player::Resources::ResourceOwnershipArray aDefaultArray;
    aDefaultArray.resize(3, 0);
    ReadIndexHashArrayVersioned(stream, value.m_aResourceOwnership.edit().begin(),
                                GameCore::Definitions::GetResourceDefinitions(), iVersion, 6,
                                aDefaultArray);

    value.m_aAccumulatedResourcePerTurn.edit().Reset(FixedPointT<8>(0));
    ReadVersioned(stream, value.m_aAccumulatedResourcePerTurn, iVersion, 9,
                  value.m_aAccumulatedResourcePerTurn);
    ReadVersioned(stream, value.m_aLuxuryAllocations.edit(), iVersion, 7,
                  value.m_aLuxuryAllocations.get());

    ReadIndexHashArrayVersioned(stream, value.m_aiReservedResources.edit().begin(),
                                GameCore::Definitions::GetResourceDefinitions(), iVersion, 9, 0);
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >& kArray =
        value.m_aiReservedResources.edit();
    for (int* itr = kArray.begin(); itr != kArray.end(); ++itr) {
        if (*itr < 0) *itr = 0;
    }

    ReadIndexHashArrayVersioned(stream, value.m_aiBannedResources.edit().begin(),
                                GameCore::Definitions::GetResourceDefinitions(), iVersion, 11, 0);
    ReadIndexHashArrayVersioned(stream, value.m_aiNoCapResources.edit().begin(),
                                GameCore::Definitions::GetResourceDefinitions(), iVersion, 11, 0);
    ReadIndexHashArrayVersioned(stream, value.m_iExportResourceExtracted.edit().begin(),
                                GameCore::Definitions::GetResourceDefinitions(), iVersion, 12, 0);
    ReadIndexHashArrayVersioned(stream, value.m_iImportResourceExtracted.edit().begin(),
                                GameCore::Definitions::GetResourceDefinitions(), iVersion, 12, 0);
    ReadIndexHashArrayVersioned(stream, value.m_iFreeResourcesExtracted.edit().begin(),
                                GameCore::Definitions::GetResourceDefinitions(), iVersion, 12, 0);
    ReadIndexHashArrayVersioned(stream, value.m_aiExtraAccumulationModifier.edit().begin(),
                                GameCore::Definitions::GetResourceDefinitions(), iVersion, 13, 0);
    ReadIndexHashArrayVersioned(stream, value.m_aiResourceStockpileCapModifier.edit().begin(),
                                GameCore::Definitions::GetResourceDefinitions(), iVersion, 14, 0);

    ReadIndexHashArrayVersioned(stream, value.m_aUnitResourceDemandPerTurn.edit().begin(),
                                GameCore::Definitions::GetResourceDefinitions(), iVersion, 15, 0);
    ReadIndexHashArrayVersioned(stream, value.m_aPowerResourceDemandPerTurn.edit().begin(),
                                GameCore::Definitions::GetResourceDefinitions(), iVersion, 15, 0);
    return stream;
}

} // namespace Serialization
