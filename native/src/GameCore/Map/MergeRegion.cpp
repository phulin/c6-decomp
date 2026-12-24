#include "FixedPointT.inl"
#include "GameCore/TPlotCoord2.inl"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/CircumCircleFuncPtr.hpp"
#include "GameCore/Map/MapAnalysis.hpp"
#include "GameCore/Map/MergeRegion.hpp"
#include "GameCore/Map/RegionCell.hpp"

#include <algorithm>
#include <cmath>
#include <cstdlib>

namespace GameCore::Map {
extern CircumCircleFuncPtr CircumCircleFunc;
}

namespace GameCore::Map {

// Linux XP2 RVA 0x2cf1030
MergeRegion::MergeRegion(const GameCore::Map::PlotList & verts, int a, int b, int c)
    : m_pVerts(&verts) {
    m_vertIndices.push_back(a);
    if (b > 0) m_vertIndices.push_back(b);
    if (c > 0) m_vertIndices.push_back(c);
    m_edges.reserve(3);
    if (m_vertIndices.size() > 1) {
        m_edges.push_back();
        m_edges.back().verts[0] = 0;
        m_edges.back().verts[1] = 1;
    }
    if (m_vertIndices.size() > 2) {
        if (MapAnalysis::orientation(verts[a], verts[b], verts[c])) {
            m_edges.push_back();
            m_edges.back().verts[0] = 2;
            m_edges.back().verts[1] = 0;
            m_triangles.push_back();
            m_triangles.back().edges[0] = 0;
            m_triangles.back().edges[1] = 1;
            m_triangles.back().edges[2] = 2;
        }
        m_edges.push_back();
        m_edges.back().verts[0] = 1;
        m_edges.back().verts[1] = 2;
    }
}

// Linux XP2 RVA 0x2cf1ab0
MergeRegion::MergeRegion(const GameCore::Map::PlotList & verts, MergeRegion & left,
                         MergeRegion & right)
    : m_pVerts(&verts) {
    eastl::vector<int, eastl::allocator> leftVertsFromBottom(left.m_vertIndices);
    std::stable_sort(leftVertsFromBottom.begin(), leftVertsFromBottom.end(),
                     // Linux XP2 RVA 0x2cf9b60
                     [&verts](const int & a, const int & b) {
                         if (verts[a].y != verts[b].y) return verts[a].y < verts[b].y;
                         return verts[a].x < verts[b].x;
                     });

    eastl::vector<int, eastl::allocator> rightVertsFromBottom(right.m_vertIndices);
    std::stable_sort(rightVertsFromBottom.begin(), rightVertsFromBottom.end(),
                     // Linux XP2 RVA 0x2cfa780
                     [&verts](const int & a, const int & b) {
                         if (verts[a].y != verts[b].y) return verts[a].y < verts[b].y;
                         return verts[a].x < verts[b].x;
                     });

    uint leftVert = 0;
    uint rightVert = 0;
    while (leftVert < leftVertsFromBottom.size() &&
           rightVert < rightVertsFromBottom.size()) {
        const GameCore::PlotCoord & leftSide = verts[leftVertsFromBottom[leftVert]];
        const GameCore::PlotCoord & rightSide = verts[rightVertsFromBottom[rightVert]];
        bool validEdge = true;
        for (Edge edge : left.m_edges) {
            if (MapAnalysis::intersects(leftSide, rightSide,
                                        verts[left.m_vertIndices[edge.verts[0]]],
                                        verts[left.m_vertIndices[edge.verts[1]]])) {
                validEdge = false;
                break;
            }
        }
        if (validEdge) {
            for (Edge edge : right.m_edges) {
                if (MapAnalysis::intersects(leftSide, rightSide,
                                            verts[right.m_vertIndices[edge.verts[0]]],
                                            verts[right.m_vertIndices[edge.verts[1]]])) {
                    validEdge = false;
                    break;
                }
            }
        }
        if (!validEdge) {
            if (leftVert + 1 == leftVertsFromBottom.size()) {
                ++rightVert;
            } else if (rightVert + 1 == rightVertsFromBottom.size()) {
                ++leftVert;
            } else if (verts[leftVertsFromBottom[leftVert + 1]].y < verts[rightVertsFromBottom[rightVert + 1]].y) {
                ++leftVert;
            } else if (verts[rightVertsFromBottom[rightVert + 1]].y < verts[leftVertsFromBottom[leftVert + 1]].y) {
                ++rightVert;
            } else if (verts[leftVertsFromBottom[leftVert + 1]].x < verts[rightVertsFromBottom[rightVert + 1]].x) {
                ++leftVert;
            } else {
                ++rightVert;
            }
        } else {
            m_lrEdges.push_back();
            for (uint i = 0; i < left.m_vertIndices.size(); ++i) {
                if (leftVertsFromBottom[leftVert] == left.m_vertIndices[i]) {
                    m_lrEdges.back().verts[0] = i;
                    break;
                }
            }
            for (uint i = 0; i < right.m_vertIndices.size(); ++i) {
                if (rightVertsFromBottom[rightVert] == right.m_vertIndices[i]) {
                    m_lrEdges.back().verts[1] = i;
                    break;
                }
            }
            break;
        }
    }

    if (m_lrEdges.size() > 0) {
        eastl::fixed_vector<int, 16, true, eastl::allocator> omitFromConsiderationScratch;
        while (MakeTriangle(left, right, omitFromConsiderationScratch)) {}
    }

    uint numLeftIndices = left.m_vertIndices.size();
    uint numLeftEdges = left.m_edges.size();
    uint numLrEdges = m_lrEdges.size();
    std::swap(m_vertIndices, left.m_vertIndices);
    std::swap(m_edges, left.m_edges);
    std::swap(m_triangles, left.m_triangles);
    m_vertIndices.insert(m_vertIndices.end(), right.m_vertIndices.begin(), right.m_vertIndices.end());
    for (Edge & edge : right.m_edges) {
        edge.verts[0] += numLeftIndices;
        edge.verts[1] += numLeftIndices;
    }
    for (Edge & edge : m_lrEdges) edge.verts[1] += numLeftIndices;
    m_edges.insert(m_edges.end(), m_lrEdges.begin(), m_lrEdges.end());
    m_edges.insert(m_edges.end(), right.m_edges.begin(), right.m_edges.end());

    for (TempTri & temp : m_lrTris) {
        m_triangles.push_back();
        m_triangles.back().edges[0] = temp.edges[0] +
            (temp.right[0] ? numLeftEdges + numLrEdges : (!temp.left[0] ? numLeftEdges : 0));
        m_triangles.back().edges[1] = temp.edges[1] +
            (temp.right[1] ? numLeftEdges + numLrEdges : (!temp.left[1] ? numLeftEdges : 0));
        m_triangles.back().edges[2] = temp.edges[2] +
            (temp.right[2] ? numLeftEdges + numLrEdges : (!temp.left[2] ? numLeftEdges : 0));
    }
    for (Tri & tri : right.m_triangles) {
        tri.edges[0] += numLeftEdges + numLrEdges;
        tri.edges[1] += numLeftEdges + numLrEdges;
        tri.edges[2] += numLeftEdges + numLrEdges;
    }
    m_triangles.insert(m_triangles.end(), right.m_triangles.begin(), right.m_triangles.end());
    m_lrEdges.clear();
    m_lrTris.clear();
}

// Linux XP2 RVA 0x2cf2580
bool MergeRegion::MakeTriangle(MergeRegion & left, MergeRegion & right,
                               eastl::fixed_vector<int, 16, true, eastl::allocator> & omitFromConsiderationScratch) {
    const Edge curEdge = m_lrEdges.back();
    const int leftEnd = curEdge.verts[0];
    const int rightEnd = curEdge.verts[1];
    omitFromConsiderationScratch.clear();
    const GameCore::PlotCoord ab = m_pVerts->at(left.m_vertIndices[leftEnd]) -
                                   m_pVerts->at(right.m_vertIndices[rightEnd]);

    int rightSideCandidate = -1;
    for (;;) {
        const int rightIndices = right.m_vertIndices.size();
        const uint rvisize = rightIndices;
        const std::size_t allocSize = static_cast<std::size_t>(rvisize) * rvisize;
        int * reverseEdgeLookup = static_cast<int *>(std::calloc(allocSize, sizeof(int)));
        for (uint i = 0; i < right.m_edges.size(); ++i) {
            const Edge edge = right.m_edges[i];
            reverseEdgeLookup[edge.verts[0] * rvisize + edge.verts[1]] = 1;
        }

        int bestCandidate = -1;
        int nextBestCandidate = -1;
        float bestCos = 0.0f;
        float nextBestCos = 0.0f;
        float bestSideLength = 0.0f;
        float nextBestSideLength = 0.0f;
        for (uint i = 0; i < rightIndices; ++i) {
            bool omitted = false;
            for (int omittedIndex : omitFromConsiderationScratch) {
                if (omittedIndex == static_cast<int>(i)) {
                    omitted = true;
                    break;
                }
            }
            if (omitted) continue;
            const bool isConnected = reverseEdgeLookup[rightEnd * rvisize + i] != 0 ||
                                     reverseEdgeLookup[i * rvisize + rightEnd] != 0;
            if (!isConnected) continue;

            const GameCore::PlotCoord bc = m_pVerts->at(right.m_vertIndices[i]);
            if (MapAnalysis::orientation(m_pVerts->at(left.m_vertIndices[leftEnd]),
                                         m_pVerts->at(right.m_vertIndices[rightEnd]), bc) != 2)
                continue;
            const GameCore::PlotCoord bcDelta = bc - m_pVerts->at(right.m_vertIndices[rightEnd]);
            const float bcLength = std::sqrt(HexMagnitudeSq(bcDelta));
            const float cosine = HexDotProduct(ab, bcDelta) / bcLength;
            if (bestCandidate == -1 || cosine > bestCos) {
                nextBestCandidate = bestCandidate;
                nextBestCos = bestCos;
                nextBestSideLength = bestSideLength;
                bestCandidate = i;
                bestCos = cosine;
                bestSideLength = bcLength;
            } else if (nextBestCandidate == -1 || cosine > nextBestCos) {
                nextBestCandidate = i;
                nextBestCos = cosine;
                nextBestSideLength = bcLength;
            }
        }
        std::free(reverseEdgeLookup);

        if (bestCandidate != -1 && nextBestCandidate != -1 &&
            IsInCircle(m_pVerts->at(left.m_vertIndices[leftEnd]),
                       m_pVerts->at(right.m_vertIndices[rightEnd]),
                       m_pVerts->at(right.m_vertIndices[bestCandidate]),
                       m_pVerts->at(right.m_vertIndices[nextBestCandidate]))) {
            omitFromConsiderationScratch.push_back(bestCandidate);
            uint edgeIndex = 0;
            while (edgeIndex < right.m_edges.size()) {
                const Edge edge = right.m_edges[edgeIndex];
                if ((edge.verts[0] == rightEnd && edge.verts[1] == bestCandidate) ||
                    (edge.verts[1] == rightEnd && edge.verts[0] == bestCandidate)) break;
                ++edgeIndex;
            }
            for (Tri * tri = right.m_triangles.begin(); tri != right.m_triangles.end();) {
                if (tri->edges[0] == edgeIndex || tri->edges[1] == edgeIndex ||
                    tri->edges[2] == edgeIndex) {
                    tri = right.m_triangles.erase(tri);
                } else {
                    ++tri;
                }
            }
            for (TempTri * tri = m_lrTris.begin(); tri != m_lrTris.end();) {
                bool usesEdge = false;
                for (int i = 0; i != 3; ++i) {
                    if (tri->right[i] && tri->edges[i] == edgeIndex) usesEdge = true;
                }
                if (usesEdge) tri = m_lrTris.erase(tri);
                else ++tri;
            }
            for (Tri & rightTri : right.m_triangles) {
                for (uint & edge : rightTri.edges) if (edge >= edgeIndex) --edge;
            }
            for (TempTri & lrTri : m_lrTris) {
                for (int i = 0; i != 3; ++i) {
                    if (lrTri.right[i] && lrTri.edges[i] >= edgeIndex) --lrTri.edges[i];
                }
            }
            right.m_edges.erase(right.m_edges.begin() + edgeIndex);
        } else {
            rightSideCandidate = bestCandidate;
            break;
        }
    }

    int leftSideCandidate = -1;
    for (;;) {
        const int leftIndices = left.m_vertIndices.size();
        const uint lvisize = leftIndices;
        const std::size_t allocSize = static_cast<std::size_t>(lvisize) * lvisize;
        int * reverseEdgeLookup = static_cast<int *>(std::calloc(allocSize, sizeof(int)));
        for (uint i = 0; i < left.m_edges.size(); ++i) {
            const Edge edge = left.m_edges[i];
            reverseEdgeLookup[edge.verts[0] * lvisize + edge.verts[1]] = 1;
        }

        int bestCandidate = -1;
        int nextBestCandidate = -1;
        float bestCos = 0.0f;
        float nextBestCos = 0.0f;
        float bestSideLength = 0.0f;
        float nextBestSideLength = 0.0f;
        for (uint i = 0; i < leftIndices; ++i) {
            bool omitted = false;
            for (int omittedIndex : omitFromConsiderationScratch) {
                if (omittedIndex == static_cast<int>(i)) {
                    omitted = true;
                    break;
                }
            }
            if (omitted) continue;
            const bool isConnected = reverseEdgeLookup[leftEnd * lvisize + i] != 0 ||
                                     reverseEdgeLookup[i * lvisize + leftEnd] != 0;
            if (!isConnected) continue;

            const GameCore::PlotCoord bc = m_pVerts->at(left.m_vertIndices[i]);
            if (MapAnalysis::orientation(m_pVerts->at(left.m_vertIndices[leftEnd]),
                                         m_pVerts->at(right.m_vertIndices[rightEnd]), bc) != 2)
                continue;
            const GameCore::PlotCoord bcDelta = m_pVerts->at(left.m_vertIndices[leftEnd]) - bc;
            const float bcLength = std::sqrt(HexMagnitudeSq(bcDelta));
            const float cosine = HexDotProduct(ab, bcDelta) / bcLength;
            if (bestCandidate == -1 || cosine > bestCos) {
                nextBestCandidate = bestCandidate;
                nextBestCos = bestCos;
                nextBestSideLength = bestSideLength;
                bestCandidate = i;
                bestCos = cosine;
                bestSideLength = bcLength;
            } else if (nextBestCandidate == -1 || cosine > nextBestCos) {
                nextBestCandidate = i;
                nextBestCos = cosine;
                nextBestSideLength = bcLength;
            }
        }
        std::free(reverseEdgeLookup);

        if (bestCandidate != -1 && nextBestCandidate != -1 &&
            IsInCircle(m_pVerts->at(left.m_vertIndices[leftEnd]),
                       m_pVerts->at(right.m_vertIndices[rightEnd]),
                       m_pVerts->at(left.m_vertIndices[bestCandidate]),
                       m_pVerts->at(left.m_vertIndices[nextBestCandidate]))) {
            omitFromConsiderationScratch.push_back(bestCandidate);
            uint edgeIndex = 0;
            while (edgeIndex < left.m_edges.size()) {
                const Edge edge = left.m_edges[edgeIndex];
                if ((edge.verts[0] == leftEnd && edge.verts[1] == bestCandidate) ||
                    (edge.verts[1] == leftEnd && edge.verts[0] == bestCandidate)) break;
                ++edgeIndex;
            }
            for (Tri * tri = left.m_triangles.begin(); tri != left.m_triangles.end();) {
                if (tri->edges[0] == edgeIndex || tri->edges[1] == edgeIndex ||
                    tri->edges[2] == edgeIndex) {
                    tri = left.m_triangles.erase(tri);
                } else {
                    ++tri;
                }
            }
            for (TempTri * tri = m_lrTris.begin(); tri != m_lrTris.end();) {
                bool usesEdge = false;
                for (int i = 0; i != 3; ++i) {
                    if (tri->left[i] && tri->edges[i] == edgeIndex) usesEdge = true;
                }
                if (usesEdge) tri = m_lrTris.erase(tri);
                else ++tri;
            }
            for (Tri & leftTri : left.m_triangles) {
                for (uint & edge : leftTri.edges) if (edge >= edgeIndex) --edge;
            }
            for (TempTri & lrTri : m_lrTris) {
                for (int i = 0; i != 3; ++i) {
                    if (lrTri.left[i] && lrTri.edges[i] >= edgeIndex) --lrTri.edges[i];
                }
            }
            left.m_edges.erase(left.m_edges.begin() + edgeIndex);
        } else {
            leftSideCandidate = bestCandidate;
            break;
        }
    }
    if (leftSideCandidate == -1 && rightSideCandidate == -1) return false;
    const bool useLeft = rightSideCandidate == -1 ||
        (leftSideCandidate != -1 &&
         IsInCircle(m_pVerts->at(left.m_vertIndices[leftEnd]),
                    m_pVerts->at(right.m_vertIndices[rightEnd]),
                    m_pVerts->at(right.m_vertIndices[rightSideCandidate]),
                    m_pVerts->at(left.m_vertIndices[leftSideCandidate])));
    MergeRegion & part = useLeft ? left : right;
    const int end = useLeft ? leftEnd : rightEnd;
    const int chosen = useLeft ? leftSideCandidate : rightSideCandidate;
    uint edgeIndex = 0;
    while (edgeIndex < part.m_edges.size()) {
        const Edge edge = part.m_edges[edgeIndex];
        if ((edge.verts[0] == end && edge.verts[1] == chosen) ||
            (edge.verts[1] == end && edge.verts[0] == chosen)) break;
        ++edgeIndex;
    }

    const uint previous = m_lrEdges.size() - 1;
    m_lrEdges.push_back(useLeft ? Edge{{leftSideCandidate, rightEnd}}
                                : Edge{{leftEnd, rightSideCandidate}});
    TempTri temp{};
    temp.edges[0] = edgeIndex;
    temp.left[0] = useLeft;
    temp.right[0] = !useLeft;
    temp.edges[1] = previous;
    temp.edges[2] = previous + 1;
    m_lrTris.push_back(temp);
    return true;
}

// Linux XP2 RVA 0x2cf3a80
void MergeRegion::PruneUnitFaces() {
    Tri * faceIt = m_triangles.begin();
    while (faceIt != m_triangles.end()) {
        bool oneLongFace = false;
        bool isUnitFace = true;
        for (unsigned int edgeIt : faceIt->edges) {
            if (std::fabs(HexMagnitudeSq(
                    m_pVerts->at(m_edges[edgeIt].verts[0]) -
                    m_pVerts->at(m_edges[edgeIt].verts[1])) - 3.0f) > 0.001f) {
                if (oneLongFace || !(std::fabs(HexMagnitudeSq(
                        m_pVerts->at(m_edges[edgeIt].verts[0]) -
                        m_pVerts->at(m_edges[edgeIt].verts[1])) - 9.0f) < 0.001f)) {
                    isUnitFace = false;
                    break;
                }
                oneLongFace = true;
            }
        }
        if (isUnitFace) faceIt = m_triangles.erase(faceIt);
        else ++faceIt;
    }
}

// Linux XP2 RVA 0x2cf3e70
void MergeRegion::CreateDualGraph(GameCore::Map::RegionGraph & graph) {
    graph.reserve(m_triangles.size());
    GameCore::FixedPoint radius;
    FloatCoord center;
    for (uint i = 0; i < m_triangles.size(); ++i) {
        int vertA = m_edges[m_triangles[i].edges[0]].verts[0];
        int vertB = m_edges[m_triangles[i].edges[0]].verts[1];
        int vertC = m_edges[m_triangles[i].edges[1]].verts[0];
        if (vertC == vertA || vertC == vertB)
            vertC = m_edges[m_triangles[i].edges[1]].verts[1];
        if (!CircumCircleFunc(m_pVerts->at(m_vertIndices[vertA]),
                              m_pVerts->at(m_vertIndices[vertB]),
                              m_pVerts->at(m_vertIndices[vertC]), center, radius))
            continue;

        int cell = -1;
        for (uint graphCell = 0; graphCell < graph.size(); ++graphCell) {
            if ((graph[graphCell].Center().x - center.x).Abs() < GameCore::FixedPoint(0.001f) &&
                (graph[graphCell].Center().y - center.y).Abs() < GameCore::FixedPoint(0.001f)) {
                cell = graphCell;
                m_triangles[i].dualCell = cell;
                graph[graphCell].AddFace(i);
                break;
            }
        }
        if (cell == -1) {
            cell = graph.size();
            m_triangles[i].dualCell = cell;
            graph.push_back();
            graph.back().Set(center, radius, i);
        }

        const uint edgeA = m_triangles[i].edges[0];
        const uint edgeB = m_triangles[i].edges[1];
        const uint edgeC = m_triangles[i].edges[2];
        for (uint j = 0; j < i; ++j) {
            for (uint edge = 0; edge < 3; ++edge) {
                const Edge & edgeRef = m_edges[m_triangles[j].edges[edge]];
                const GameCore::PlotCoord testEdge =
                    m_pVerts->at(m_vertIndices[edgeRef.verts[0]]) -
                    m_pVerts->at(m_vertIndices[edgeRef.verts[1]]);
                if (std::fabs(HexMagnitudeSq(testEdge) - 3.0f) < 0.001f) continue;
                if (m_triangles[j].edges[edge] == edgeA || m_triangles[j].edges[edge] == edgeB ||
                    m_triangles[j].edges[edge] == edgeC) {
                    int graphCell = m_triangles[j].dualCell;
                    if (cell != graphCell) {
                        graph[cell].LinkTo(graphCell);
                        graph[graphCell].LinkTo(cell);
                    }
                    break;
                }
            }
        }
    }
}

// Linux XP2 RVA 0x2cf4be0
bool MergeRegion::GetVerts(uint tri, GameCore::PlotCoord & endPointA,
                           GameCore::PlotCoord & endPointB, GameCore::PlotCoord & endPointC) {
    if (m_triangles.size() >= tri) {
        const int a = m_edges[m_triangles[tri].edges[0]].verts[0];
        const int b = m_edges[m_triangles[tri].edges[0]].verts[1];
        int c = m_edges[m_triangles[tri].edges[1]].verts[0];
        if (c == a || c == b) c = m_edges[m_triangles[tri].edges[1]].verts[1];
        endPointA = m_pVerts->at(m_vertIndices[a]);
        endPointB = m_pVerts->at(m_vertIndices[b]);
        endPointC = m_pVerts->at(m_vertIndices[c]);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2cf4440
uint MergeRegion::FindTriangleContainingPoint(const FloatCoord & point,
                                              GameCore::PlotCoord & endPointA,
                                              GameCore::PlotCoord & endPointB) {
    for (uint i = 0; i < m_triangles.size(); ++i) {
        const Edge & edge0 = m_edges[m_triangles[i].edges[0]];
        const Edge & edge1 = m_edges[m_triangles[i].edges[1]];
        const GameCore::PlotCoord & vertA = m_pVerts->at(m_vertIndices[edge0.verts[0]]);
        const GameCore::PlotCoord & vertB = m_pVerts->at(m_vertIndices[edge0.verts[1]]);
        const GameCore::PlotCoord & vertC = (edge0.verts[0] == edge1.verts[0] || edge0.verts[1] == edge1.verts[0])
            ? m_pVerts->at(m_vertIndices[edge1.verts[1]])
            : m_pVerts->at(m_vertIndices[edge1.verts[0]]);
        GameCore::PlotCoord vecBA = vertB - vertA;
        GameCore::PlotCoord vecCA = vertC - vertA;
        GameCore::FixedPoint a = (Cross(point, vecCA) - Cross(vertA, vecCA)) /
                                 Cross(vecBA, vecCA);
        GameCore::FixedPoint b = -(Cross(point, vecBA) - Cross(vertA, vecBA)) /
                                 Cross(vecBA, vecCA);
        if (a >= GameCore::FixedPoint(0.0f) && b >= GameCore::FixedPoint(0.0f) &&
            a + b <= GameCore::FixedPoint(1.0f)) {
            GameCore::FixedPoint bestDist(-1);
            GameCore::FixedPoint dist =
                Cross(FloatCoord(point.x - GameCore::FixedPoint(vertA.x),
                                 point.y - GameCore::FixedPoint(vertA.y)), vertB - vertA).Abs() /
                GameCore::FixedPoint(std::sqrt(HexMagnitudeSq(vertB - vertA)));
            if (bestDist < GameCore::FixedPoint(0.0f) || dist < bestDist) {
                bestDist = dist;
                endPointA = vertA;
                endPointB = vertB;
            }
            dist =
                Cross(FloatCoord(point.x - GameCore::FixedPoint(vertB.x),
                                 point.y - GameCore::FixedPoint(vertB.y)), vertC - vertB).Abs() /
                GameCore::FixedPoint(std::sqrt(HexMagnitudeSq(vertC - vertB)));
            if (bestDist < GameCore::FixedPoint(0.0f) || dist < bestDist) {
                bestDist = dist;
                endPointA = vertB;
                endPointB = vertC;
            }
            dist =
                Cross(FloatCoord(point.x - GameCore::FixedPoint(vertC.x),
                                 point.y - GameCore::FixedPoint(vertC.y)), vertA - vertC).Abs() /
                GameCore::FixedPoint(std::sqrt(HexMagnitudeSq(vertA - vertC)));
            if (bestDist < GameCore::FixedPoint(0.0f) || dist < bestDist) {
                bestDist = dist;
                endPointA = vertC;
                endPointB = vertA;
            }
            return i;
        }
    }
    return static_cast<uint>(-1);
}

// Linux XP2 RVA 0x2cf37d0
MergeRegion::MergeRegion(GameCore::Map::MergeRegion && rhs) : m_pVerts(rhs.m_pVerts) {
    *this = std::move(rhs);
}

// Linux XP2 RVA 0x2cf3890
GameCore::Map::MergeRegion & MergeRegion::operator=(GameCore::Map::MergeRegion && rhs) {
    if (this == &rhs) return *this;
    m_pVerts = rhs.m_pVerts;
    m_vertIndices = std::move(rhs.m_vertIndices);
    m_edges = std::move(rhs.m_edges);
    m_triangles = std::move(rhs.m_triangles);
    m_lrEdges = std::move(rhs.m_lrEdges);
    m_lrTris = std::move(rhs.m_lrTris);
    return *this;
}

} // namespace GameCore::Map
