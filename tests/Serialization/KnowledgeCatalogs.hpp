#pragma once

#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/TargetType.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "Serialization/MessageStream.hpp"

namespace GameCore::Definition {

struct RepositoryTest {
    template<class Row, class Hash>
    static void install(auto& table, Hash Row::*field, std::istream& in) {
        using Simulation::MessageStream::Read;
        unsigned count;
        Read(in, count);
        table.clear();
        for (unsigned i = 0; i < count; ++i) {
            auto row = std::make_unique<Row>();
            if constexpr (std::is_same_v<Row, Resource>) row->collection_index = i;
            else row->SetCollectionIndex(i);
            Read(in, (*row).*field);
            table.push_back(std::move(row));
        }
    }

    static void installTargets(Repository& repo, std::istream& in) {
        installKnowledge(repo, in);
        install(repo.m_TargetTypeDefinitions, &TargetType::m_TargetTypeHash, in);
    }

    static void installKnowledge(Repository& repo, std::istream& in) {
        install(repo.m_YieldDefinitions, &Yield::m_YieldTypeHash, in);
        install(repo.m_BuildingDefinitions, &Building::m_BuildingTypeHash, in);
        install(repo.m_DistrictDefinitions, &District::m_DistrictTypeHash, in);
        install(repo.m_ResourceDefinitions, &Resource::hash, in);
        install(repo.m_UnitDefinitions, &Unit::m_UnitTypeHash, in);
        install(repo.m_ReligionDefinitions, &Religion::m_ReligionTypeHash, in);
    }
};

} // namespace GameCore::Definition
