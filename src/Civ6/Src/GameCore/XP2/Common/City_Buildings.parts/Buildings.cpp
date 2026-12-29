#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"
#include "au/Serialization/GameCore/City/Buildings.cpp.h"

namespace Serialization {

static const int CurrentVersion_City_Buildings = 10;

// Linux XP2 RVA 0x2862690
OStream& operator<<(OStream& stream, const GameCore::City::GreatWorkSlot& value) {
    stream << CurrentVersion_City_Buildings;
    stream << value.m_eSlotType;
    stream << value.m_eGreatWorkIndex;
    return stream;
}

// Linux XP2 RVA 0x28626d0
IStream& operator>>(IStream& stream, GameCore::City::GreatWorkSlot& value) {
    int version;
    stream >> version;
    stream >> value.m_eSlotType;
    if (version < 5) {
        GameCore::GreatWorkObjectTypes oldObjectType;
        stream >> oldObjectType;
    }
    const bool resetIndex = version < 6;
    stream >> value.m_eGreatWorkIndex;
    if (resetIndex) value.m_eGreatWorkIndex = GameCore::GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM;
    return stream;
}

// Linux XP2 RVA 0x2862740
OStream& operator<<(OStream& stream, const GameCore::City::YieldChangeFromFeatures& value) {
    stream << CurrentVersion_City_Buildings;
    stream << value.m_eFeature;
    stream << value.m_eYield;
    stream << value.m_iAmount;
    return stream;
}

// Linux XP2 RVA 0x2862790
IStream& operator>>(IStream& stream, GameCore::City::YieldChangeFromFeatures& value) {
    int version;
    stream >> version;
    stream >> value.m_eFeature;
    stream >> value.m_eYield;
    stream >> value.m_iAmount;
    return stream;
}

// Linux XP2 RVA 0x28627e0
OStream& operator<<(OStream& stream, const GameCore::City::BuildingName& value) {
    stream << CurrentVersion_City_Buildings;
    stream << value.m_eBuilding;
    stream << value.m_sNameLocString;
    return stream;
}

// Linux XP2 RVA 0x2862820
IStream& operator>>(IStream& stream, GameCore::City::BuildingName& value) {
    int version;
    stream >> version;
    stream >> value.m_eBuilding;
    stream >> value.m_sNameLocString;
    return stream;
}

// Linux XP2 RVA 0x2862860
OStream& operator<<(OStream& stream, const GameCore::City::Buildings& value) {
    const auto& buildingDefinitions = GameCore::Definitions::GetBuildingDefinitions();
    GameCore::Definitions::GetYieldDefinitions();

    stream << CurrentVersion_City_Buildings;
    WriteIndexHashArray(stream, &value.m_aiBuildingLoc.front(), buildingDefinitions);
    WriteIndexHashArray(stream, &value.m_abPillaged.front(), buildingDefinitions);
    WriteIndexHashArray(stream, &value.m_aeEraCreated.front(), buildingDefinitions);
    WriteIndexHashArray(stream, &value.m_aiNumUnitsSupported.front(), buildingDefinitions);

    {
        uint count = value.m_aYieldModifiers.size();
        stream << count;
        for (uint i = 0; i < count; ++i) {
            GameCore::BuildingTypes building = value.m_aYieldModifiers[i].m_eBuilding;
            stream << building;
            uint yieldHash = GameCore::Types::GetHash(value.m_aYieldModifiers[i].m_eYield);
            stream << yieldHash;
            stream << value.m_aYieldModifiers[i].m_iModifier;
        }
    }

    {
        uint count = value.m_aYieldChanges.size();
        stream << count;
        for (uint i = 0; i < count; ++i) {
            GameCore::BuildingTypes building = value.m_aYieldChanges[i].m_eBuilding;
            stream << building;
            uint yieldHash = GameCore::Types::GetHash(value.m_aYieldChanges[i].m_eYield);
            stream << yieldHash;
            stream << value.m_aYieldChanges[i].m_iModifier;
        }
    }

    {
        uint count = value.m_aYieldChangesCityStates.size();
        stream << count;
        for (uint i = 0; i < count; ++i) {
            GameCore::BuildingTypes building = value.m_aYieldChangesCityStates[i].m_eBuilding;
            stream << building;
            uint yieldHash = GameCore::Types::GetHash(value.m_aYieldChangesCityStates[i].m_eYield);
            stream << yieldHash;
            stream << value.m_aYieldChangesCityStates[i].m_iModifier;
        }
    }

    {
        uint count = value.m_aWonderYieldChanges.size();
        stream << count;
        for (uint i = 0; i < count; ++i) {
            uint yieldHash = GameCore::Types::GetHash(value.m_aWonderYieldChanges[i].m_eYield);
            stream << yieldHash;
            stream << value.m_aWonderYieldChanges[i].m_iModifier;
        }
    }

    {
        uint count = value.m_aGreatWorkBuildings.size();
        stream << count;
        for (uint i = 0; i < count; ++i) {
            GameCore::BuildingTypes building = value.m_aGreatWorkBuildings[i].m_eBuilding;
            stream << building;
            stream << value.m_aGreatWorkBuildings[i].m_kSlots;
        }
    }

    {
        uint count = value.m_aExtraGreatWorks.size();
        stream << count;
        for (uint i = 0; i < count; ++i) {
            GameCore::BuildingTypes building = value.m_aExtraGreatWorks[i].m_eBuilding;
            stream << building;
            stream << value.m_aExtraGreatWorks[i].m_eSlot;
            stream << value.m_aExtraGreatWorks[i].m_iAmount;
        }
    }

    stream << value.m_aYieldChangeFromFeatures;
    stream << value.m_aBuildingNameOverrides;
    return stream;
}

// Linux XP2 RVA 0x2862c70
IStream& operator>>(IStream& stream, GameCore::City::Buildings& value) {
    value.Reset();

    const auto& buildingDefinitions = GameCore::Definitions::GetBuildingDefinitions();
    const auto& yieldDefinitions = GameCore::Definitions::GetYieldDefinitions();

    int version;
    stream >> version;
    ReadIndexHashArray(stream, &value.m_aiBuildingLoc.front(), buildingDefinitions);
    ReadIndexHashArray(stream, &value.m_abPillaged.front(), buildingDefinitions);

    if (version >= 7) {
        ReadIndexHashArray(stream, &value.m_aeEraCreated.front(), buildingDefinitions);
    } else {
        value.m_aeEraCreated.clear();
        const uint buildingCount = buildingDefinitions.GetCount();
        const short noEra = -1;
        value.m_aeEraCreated.resize(buildingCount, noEra);
    }

    if (version >= 3) {
        ReadIndexHashArray(stream, &value.m_aiNumUnitsSupported.front(), buildingDefinitions);
    } else {
        value.m_aiNumUnitsSupported.clear();
        const uint buildingCount = buildingDefinitions.GetCount();
        const short noUnits = -1;
        value.m_aiNumUnitsSupported.resize(buildingCount, noUnits);
    }

    uint count;
    uint hash;
    {
        stream >> count;
        value.m_aYieldModifiers.clear();
        GameCore::City::BuildingYieldModifier modifier;
        for (uint i = 0; i < count; ++i) {
            stream >> hash;
            modifier.m_eBuilding = static_cast<GameCore::BuildingTypes>(
                HashToIndex(hash, buildingDefinitions));
            stream >> hash;
            modifier.m_eYield = static_cast<GameCore::YieldTypes>(HashToIndex(hash, yieldDefinitions));
            stream >> modifier.m_iModifier;
            if (modifier.m_eBuilding != static_cast<GameCore::BuildingTypes>(-1) &&
                modifier.m_eYield != static_cast<GameCore::YieldTypes>(-1)) {
                value.m_aYieldModifiers.push_back(modifier);
            }
        }

        stream >> count;
        value.m_aYieldChanges.clear();
        for (uint i = 0; i < count; ++i) {
            stream >> hash;
            modifier.m_eBuilding = static_cast<GameCore::BuildingTypes>(
                HashToIndex(hash, buildingDefinitions));
            stream >> hash;
            modifier.m_eYield = static_cast<GameCore::YieldTypes>(HashToIndex(hash, yieldDefinitions));
            stream >> modifier.m_iModifier;
            if (modifier.m_eBuilding != static_cast<GameCore::BuildingTypes>(-1) &&
                modifier.m_eYield != static_cast<GameCore::YieldTypes>(-1)) {
                value.m_aYieldChanges.push_back(modifier);
            }
        }

        if (version > 7) {
            stream >> count;
            value.m_aYieldChangesCityStates.clear();
            for (uint i = 0; i < count; ++i) {
                stream >> hash;
                modifier.m_eBuilding = static_cast<GameCore::BuildingTypes>(
                    HashToIndex(hash, buildingDefinitions));
                stream >> hash;
                modifier.m_eYield = static_cast<GameCore::YieldTypes>(HashToIndex(hash, yieldDefinitions));
                stream >> modifier.m_iModifier;
                if (modifier.m_eBuilding != static_cast<GameCore::BuildingTypes>(-1) &&
                    modifier.m_eYield != static_cast<GameCore::YieldTypes>(-1)) {
                    value.m_aYieldChangesCityStates.push_back(modifier);
                }
            }
        }
    }

    if (version >= 4) {
        stream >> count;
        value.m_aWonderYieldChanges.clear();
        {
            GameCore::City::WonderYieldModifier wonderChange;
            for (uint i = 0; i < count; ++i) {
                stream >> hash;
                wonderChange.m_eYield = static_cast<GameCore::YieldTypes>(HashToIndex(hash, yieldDefinitions));
                stream >> wonderChange.m_iModifier;
                value.m_aWonderYieldChanges.push_back(wonderChange);
            }
        }
    }

    if (version >= 2) {
        stream >> count;
        value.m_aGreatWorkBuildings.clear();
        for (uint i = 0; i < count; ++i) {
            GameCore::City::GreatWorkBuilding building;
            stream >> hash;
            building.m_eBuilding = static_cast<GameCore::BuildingTypes>(
                HashToIndex(hash, buildingDefinitions));
            stream >> building.m_kSlots;
            if (building.m_eBuilding != static_cast<GameCore::BuildingTypes>(-1)) {
                value.m_aGreatWorkBuildings.push_back(building);
            }
        }
    }

    if (version >= 5) {
        stream >> count;
        value.m_aExtraGreatWorks.clear();
        for (uint i = 0; i < count; ++i) {
            GameCore::City::ExtraGreatWorkSlots extra;
            stream >> hash;
            extra.m_eBuilding = static_cast<GameCore::BuildingTypes>(
                HashToIndex(hash, buildingDefinitions));
            stream >> extra.m_eSlot;
            stream >> extra.m_iAmount;
            if (extra.m_eBuilding != static_cast<GameCore::BuildingTypes>(-1)) {
                value.m_aExtraGreatWorks.push_back(extra);
            }
        }
    }

    ReadVersioned(stream, value.m_aYieldChangeFromFeatures, version, 9,
                  value.m_aYieldChangeFromFeatures);
    ReadVersioned(stream, value.m_aBuildingNameOverrides, version, 10,
                  value.m_aBuildingNameOverrides);
    return stream;
}

} // namespace Serialization
