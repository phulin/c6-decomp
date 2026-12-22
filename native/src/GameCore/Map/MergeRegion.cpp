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
#include <tuple>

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
    eastl::vector<int, eastl::allocator> rightVertsFromBottom(right.m_vertIndices);
    std::stable_sort(leftVertsFromBottom.begin(), leftVertsFromBottom.end(),
                     [&verts](int a, int b) {
                         return std::tie(verts[a].y, verts[a].x) <
                                std::tie(verts[b].y, verts[b].x);
                     });
    std::stable_sort(rightVertsFromBottom.begin(), rightVertsFromBottom.end(),
                     [&verts](int a, int b) {
                         return std::tie(verts[a].y, verts[a].x) <
                                std::tie(verts[b].y, verts[b].x);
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
        if (validEdge) {
            int leftIndex = 0;
            while (left.m_vertIndices[leftIndex] != leftVertsFromBottom[leftVert]) ++leftIndex;
            int rightIndex = 0;
            while (right.m_vertIndices[rightIndex] != rightVertsFromBottom[rightVert]) ++rightIndex;
            m_lrEdges.push_back({{leftIndex, rightIndex}});
            eastl::fixed_vector<int, 16, true, eastl::allocator> omitFromConsiderationScratch;
            while (MakeTriangle(left, right, omitFromConsiderationScratch)) {}
            break;
        }

        if (leftVert + 1 == leftVertsFromBottom.size()) {
            ++rightVert;
        } else if (rightVert + 1 == rightVertsFromBottom.size()) {
            ++leftVert;
        } else {
            const int nextLeft = leftVertsFromBottom[leftVert + 1];
            const int nextRight = rightVertsFromBottom[rightVert + 1];
            if (std::tie(verts[nextLeft].y, verts[nextLeft].x) <
                std::tie(verts[nextRight].y, verts[nextRight].x)) {
                ++leftVert;
            } else {
                ++rightVert;
            }
        }
    }

    const uint numLeftIndices = left.m_vertIndices.size();
    const uint numLeftEdges = left.m_edges.size();
    const uint numLrEdges = m_lrEdges.size();
    m_vertIndices.swap(left.m_vertIndices);
    m_edges.swap(left.m_edges);
    m_triangles.swap(left.m_triangles);
    m_vertIndices.insert(m_vertIndices.end(), right.m_vertIndices.begin(), right.m_vertIndices.end());
    for (Edge & edge : right.m_edges) {
        edge.verts[0] += numLeftIndices;
        edge.verts[1] += numLeftIndices;
    }
    for (Edge & edge : m_lrEdges) edge.verts[1] += numLeftIndices;
    m_edges.insert(m_edges.end(), m_lrEdges.begin(), m_lrEdges.end());
    m_edges.insert(m_edges.end(), right.m_edges.begin(), right.m_edges.end());

    for (TempTri & temp : m_lrTris) {
        Tri tri;
        tri.dualCell = -1;
        for (int i = 0; i != 3; ++i) {
            uint base = numLeftEdges;
            if (temp.right[i]) base += numLrEdges;
            else if (temp.left[i]) base = 0;
            tri.edges[i] = temp.edges[i] + base;
        }
        m_triangles.push_back(tri);
    }
    for (Tri & tri : right.m_triangles) {
        for (uint & edge : tri.edges) edge += numLeftEdges + numLrEdges;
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
        for (uint edgeIt : faceIt->edges) {
            if (std::fabs(HexMagnitudeSq(
                    m_pVerts->at(m_edges[edgeIt].verts[0]) -
                    m_pVerts->at(m_edges[edgeIt].verts[1])) - 3.0f) > 0.001f) {
                if (oneLongFace || 0.001f <= std::fabs(HexMagnitudeSq(
                        m_pVerts->at(m_edges[edgeIt].verts[0]) -
                        m_pVerts->at(m_edges[edgeIt].verts[1])) - 9.0f)) {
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
        Tri & face = m_triangles[i];
        const uint edgeA = face.edges[0];
        const uint edgeB = face.edges[1];
        const uint edgeC = face.edges[2];
        const int vertA = m_edges[edgeA].verts[0];
        const int vertB = m_edges[edgeA].verts[1];
        int vertC = m_edges[edgeB].verts[0];
        if (vertC == vertA || vertC == vertB) vertC = m_edges[edgeB].verts[1];
        if (!CircumCircleFunc(m_pVerts->at(m_vertIndices[vertA]),
                              m_pVerts->at(m_vertIndices[vertB]),
                              m_pVerts->at(m_vertIndices[vertC]), center, radius))
            continue;

        uint cell = 0;
        for (; cell < graph.size(); ++cell) {
            const FloatCoord & existingCenter = graph[cell].Center();
            const GameCore::FixedPoint deltaX = (existingCenter.x - center.x).Abs();
            const GameCore::FixedPoint toleranceX(0.001f);
            if (!(deltaX < toleranceX)) continue;
            const GameCore::FixedPoint deltaY = (existingCenter.y - center.y).Abs();
            const GameCore::FixedPoint toleranceY(0.001f);
            if (deltaY < toleranceY) break;
        }
        if (cell == graph.size()) {
            const uint graphCell = graph.size();
            face.dualCell = graphCell;
            graph.push_back();
            graph.back().Set(center, radius, i);
        } else {
            face.dualCell = cell;
            graph[cell].AddFace(i);
        }

        for (uint j = 0; j < i; ++j) {
            int graphCell = m_triangles[j].dualCell;
            for (uint edgeIt = 0; edgeIt < 3; ++edgeIt) {
                const int edgeIndex = edgeIt == 0 ? edgeA : edgeIt == 1 ? edgeB : edgeC;
                const Edge & edgeRef = m_edges[edgeIndex];
                const GameCore::PlotCoord testEdge =
                    m_pVerts->at(m_vertIndices[edgeRef.verts[0]]) -
                    m_pVerts->at(m_vertIndices[edgeRef.verts[1]]);
                const float distance = HexMagnitudeSq(testEdge);
                if (std::fabs(distance - 3.0f) < 0.001f) continue;
                if (m_triangles[j].edges[0] != edgeIndex &&
                    m_triangles[j].edges[1] != edgeIndex &&
                    m_triangles[j].edges[2] != edgeIndex) continue;
                if (graphCell != static_cast<int>(-1) &&
                    graphCell != face.dualCell) {
                    graph[face.dualCell].LinkTo(graphCell);
                    graph[graphCell].LinkTo(face.dualCell);
                }
                break;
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
        const int vertAIndex = edge0.verts[0];
        const int vertBIndex = edge0.verts[1];
        int vertCIndex = edge1.verts[0];
        if (vertCIndex == vertAIndex || vertCIndex == vertBIndex)
            vertCIndex = edge1.verts[1];
        const GameCore::PlotCoord & vertA = m_pVerts->at(m_vertIndices[vertAIndex]);
        const GameCore::PlotCoord & vertB = m_pVerts->at(m_vertIndices[vertBIndex]);
        const GameCore::PlotCoord & vertC = m_pVerts->at(m_vertIndices[vertCIndex]);
        GameCore::PlotCoord vecBA = vertB - vertA;
        GameCore::PlotCoord vecCA = vertC - vertA;
        const GameCore::FixedPoint d = Cross(vecBA, vecCA);
        GameCore::FixedPoint a = (Cross(point, vecCA) - Cross(vertA, vecCA)) / d;
        GameCore::FixedPoint b = (Cross(vertA, vecBA) - Cross(point, vecBA)) / d;
        if (a >= GameCore::FixedPoint(0) && b >= GameCore::FixedPoint(0) &&
            a + b <= GameCore::FixedPoint(1)) {

        GameCore::FixedPoint bestDist(-1);
        {
            const FloatCoord delta(point.x - GameCore::FixedPoint(vertA.x),
                                   point.y - GameCore::FixedPoint(vertA.y));
            const GameCore::PlotCoord edge = vertB - vertA;
            const GameCore::FixedPoint dist = Cross(delta, edge).Abs() /
                GameCore::FixedPoint(std::sqrt(HexMagnitudeSq(edge)));
            if (bestDist < GameCore::FixedPoint(0) || dist < bestDist) {
                bestDist = dist;
                endPointA = vertA;
                endPointB = vertB;
            }
        }
        {
            const FloatCoord delta(point.x - GameCore::FixedPoint(vertB.x),
                                   point.y - GameCore::FixedPoint(vertB.y));
            const GameCore::PlotCoord edge = vertC - vertB;
            const GameCore::FixedPoint dist = Cross(delta, edge).Abs() /
                GameCore::FixedPoint(std::sqrt(HexMagnitudeSq(edge)));
            if (bestDist < GameCore::FixedPoint(0) || dist < bestDist) {
                bestDist = dist;
                endPointA = vertB;
                endPointB = vertC;
            }
        }
        {
            const FloatCoord delta(point.x - GameCore::FixedPoint(vertC.x),
                                   point.y - GameCore::FixedPoint(vertC.y));
            const GameCore::PlotCoord edge = vertA - vertC;
            const GameCore::FixedPoint dist = Cross(delta, edge).Abs() /
                GameCore::FixedPoint(std::sqrt(HexMagnitudeSq(edge)));
            if (bestDist < GameCore::FixedPoint(0) || dist < bestDist) {
                bestDist = dist;
                endPointA = vertA;
                endPointB = vertA;
            }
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
