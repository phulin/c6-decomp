#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Trade/Graph.cpp.h"

namespace Serialization {

static const int CurrentVersion_Trade_Graph = 1;

// Linux XP2 RVA 0x2bf7fe0
OStream& operator<<(OStream& stream, const GameCore::Trade::Graph& value) {
    stream << CurrentVersion_Trade_Graph;
    stream << value.m_iTotalEdgesCreated;
    stream << static_cast<int>(value.m_kOriginMap.size());

    for (auto outer = value.m_kOriginMap.begin(); outer != value.m_kOriginMap.end(); ++outer) {
        outer->first.Write(stream);
        stream << static_cast<int>(outer->second.size());
        for (auto edge = outer->second.begin(); edge != outer->second.end(); ++edge) {
            edge.key().Write(stream);
            edge.value()->Write(stream);
        }
    }
    return stream;
}

// Linux XP2 RVA 0x2bf8210
IStream& operator>>(IStream& stream, GameCore::Trade::Graph& value) {
    int version;
    stream >> version;
    stream >> value.m_iTotalEdgesCreated;

    int outerCount;
    stream >> outerCount;
    for (int i = 0; i < outerCount; ++i) {
        GameCore::Trade::Vertex origin;
        origin.Read(stream);
        auto* originEntry = value.m_kOriginMap.insert(origin).first.operator->();

        int edgeCount;
        stream >> edgeCount;
        for (int j = 0; j < edgeCount; ++j) {
            GameCore::Trade::Vertex destination;
            destination.Read(stream);

            GameCore::Trade::Edge* edge = value.m_kEdgeAlloc.Alloc();
            edge->Read(stream);
            edge->AttachAutoArchive();
            value.m_kEdgeMap.Set(edge->GetID(), edge);
            originEntry->second.Set(destination, edge);
            value.m_kDestinationMap.insert(destination).first->second.Set(origin, edge);
        }
    }
    return stream;
}

} // namespace Serialization
