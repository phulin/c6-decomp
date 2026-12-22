#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Resources.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "Serialization/FieldStreams.inl"
#include "Types/Vector.inl"

namespace GameCore::IndexSerializer {
template<class T>
void YieldTypes_ReadArray(
    ::Serialization::IStream& readFrom,
    ::GameCore::IndexList<
        T,
        ::GameCore::Definition::DefinitionCollectionWithTypeIndex<::GameCore::Definition::Yield>,
        &::GameCore::Definitions::GetYieldDefinitions,
        void>& writeTo,
    bool needsize);
} // namespace GameCore::IndexSerializer

namespace Serialization {

static const int CurrentVersion = 10;

// Linux XP2 RVA 0x28c6190
OStream& operator<<(OStream& stream, const GameCore::City::Resources& value) {
    stream << CurrentVersion;
    stream << value.GetCity().GetComponentID();
    stream << value.m_HarvestBonusModifier;
    stream << value.m_aResourceYieldByCount;
    stream << value.m_aYieldByNumberOfResources;
    stream << value.m_iExtraAccumulationModifier;
    stream << value.m_iExtraAccumulationForStrategicDiversityModifier;
    stream << value.m_iExtraAmenityModifier;
    WriteIndexHashArray(stream, value.m_aiExtraAccumulationTerrainModifier.data(),
                        GameCore::Definitions::GetTerrainDefinitions());
    WriteIndexHashArray(stream, value.m_aiExtraAccumulationSpecificResourceModifier.data(),
                        GameCore::Definitions::GetResourceDefinitions());
    return stream;
}

// Linux XP2 RVA 0x28c6270
IStream& operator>>(IStream& stream, GameCore::City::Resources& value) {
    int version;
    stream >> version;

    GameCore::Player::ComponentID cityID;
    stream >> cityID;
    value.Initialize(GameCore::City::CManager::EditCity(cityID));

    if (version <= 2) {
        if (version == 2) {
            Types::Vector<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >,
                          Types::LinearAlloc::Default<1, 0> > v;
            int numResources = static_cast<int>(
                GameCore::Definitions::GetResourceDefinitions().GetCount());
            v.resize(numResources);
            for (auto& vOwnership : v) {
                int zero = 0;
                vOwnership.resize(3, zero);
            }
            ReadIndexHashArray(stream, v.data(),
                               GameCore::Definitions::GetResourceDefinitions());
        } else {
            Types::Vector<int, Types::LinearAlloc::Default<1, 0> > v;
            int numResources =
                GameCore::Definitions::GetResourceDefinitions().GetCount();
            int zero = 0;
            v.resize(numResources, zero);
            ReadIndexHashArray(stream, v.data(),
                               GameCore::Definitions::GetResourceDefinitions());
        }
    }

    ReadVersioned(stream, value.m_HarvestBonusModifier, version, 4, 0);
    if (version >= 9) {
        GameCore::IndexSerializer::YieldTypes_ReadArray(stream, value.m_aResourceYieldByCount, false);
        if (version >= 10) {
            GameCore::IndexSerializer::YieldTypes_ReadArray(
                stream, value.m_aYieldByNumberOfResources, false);
        } else {
            value.m_aYieldByNumberOfResources.Reset(0);
        }
    } else {
        value.m_aResourceYieldByCount.Reset(0);
    }

    ReadVersioned(stream, value.m_iExtraAccumulationModifier, version, 5, 0);
    ReadVersioned(stream, value.m_iExtraAccumulationForStrategicDiversityModifier,
                  version, 7, 0);
    ReadVersioned(stream, value.m_iExtraAmenityModifier, version, 5, 0);

    value.m_aiExtraAccumulationTerrainModifier.resize(
        GameCore::Definitions::GetTerrainDefinitions().GetCount(), 0);
    ReadIndexHashArrayVersioned(stream, value.m_aiExtraAccumulationTerrainModifier.data(),
                                GameCore::Definitions::GetTerrainDefinitions(), version, 6, 0);
    value.m_aiExtraAccumulationSpecificResourceModifier.resize(
        GameCore::Definitions::GetResourceDefinitions().GetCount(), 0);
    ReadIndexHashArrayVersioned(stream, value.m_aiExtraAccumulationSpecificResourceModifier.data(),
                                GameCore::Definitions::GetResourceDefinitions(), version, 8, 0);
    return stream;
}

} // namespace Serialization
