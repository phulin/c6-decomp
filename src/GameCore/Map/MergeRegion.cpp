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
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Hexspace/Functions.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "au/GameCore/Map/MergeRegion.cpp.h"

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
    int leftSideCandidate = -1;
    while (rightSideCandidate == -1) {
        float bestCos = 0.0f, nextBestCos = 0.0f;
        float bestSideLength = 0.0f, nextBestSideLength = 0.0f;
        int bestCandidate = -1, nextBestCandidate = -1;
        const int rightIndices = right.m_vertIndices.size();
        auto & redges = right.m_edges;
        const uint rvisize = right.m_vertIndices.size();
        const std::size_t allocSize = static_cast<std::size_t>(rvisize) * rvisize * sizeof(int);
        int * reverseEdgeLookup = static_cast<int *>(std::calloc(allocSize, 1));
        for (uint i = 0; i < redges.size(); ++i) {
            reverseEdgeLookup[redges[i].verts[0] * rvisize + redges[i].verts[1]] = 1;
        }
        for (int i = 0; i < rightIndices; ++i) {
            if (i == rightEnd || std::find(omitFromConsiderationScratch.begin(), omitFromConsiderationScratch.end(), i)
                                    != omitFromConsiderationScratch.end()) continue;
            bool isConnected = false;
            if (reverseEdgeLookup[i * rvisize + rightEnd] != 0 ||
                reverseEdgeLookup[rightEnd * rvisize + i] != 0) {
                isConnected = true;
            }
            if (!isConnected) continue;
            if (MapAnalysis::orientation(m_pVerts->at(left.m_vertIndices[leftEnd]),
                                      m_pVerts->at(right.m_vertIndices[rightEnd]),
                                         m_pVerts->at(right.m_vertIndices[i])) != 2) continue;
            const GameCore::PlotCoord bc = m_pVerts->at(right.m_vertIndices[i]) - m_pVerts->at(right.m_vertIndices[rightEnd]);
            const float bcLength = std::sqrt(HexMagnitudeSq(bc));
            const float cosine = HexDotProduct(ab, bc) / bcLength;
            if (bestCandidate == -1 || cosine > bestCos) {
                nextBestSideLength = bestSideLength;
                nextBestCos = bestCos;
                nextBestCandidate = bestCandidate;
                bestSideLength = bcLength;
                bestCos = cosine;
                bestCandidate = i;
            } else if (nextBestCandidate == -1 || cosine > nextBestCos) {
                nextBestSideLength = bcLength;
                nextBestCos = cosine;
                nextBestCandidate = i;
            }
        }
        std::free(reverseEdgeLookup);

        if (bestCandidate == -1) break;
        if (nextBestCandidate != -1 &&
            IsInCircle(m_pVerts->at(left.m_vertIndices[leftEnd]),
                       m_pVerts->at(right.m_vertIndices[rightEnd]),
                       m_pVerts->at(right.m_vertIndices[bestCandidate]),
                       m_pVerts->at(right.m_vertIndices[nextBestCandidate]))) {
            omitFromConsiderationScratch.base_type::push_back(bestCandidate);
            for (uint i = 0; i < redges.size(); ++i) {
                const Edge edge = redges[i];
                if ((edge.verts[0] == bestCandidate || edge.verts[1] == bestCandidate) &&
                    (edge.verts[0] == rightEnd || edge.verts[1] == rightEnd)) {
                    for (auto tri = right.m_triangles.begin(); tri != right.m_triangles.end();) {
                        if (tri->edges[0] == i || tri->edges[1] == i || tri->edges[2] == i)
                            tri = right.m_triangles.erase(tri);
                        else
                            ++tri;
                    }
                    for (auto tri = m_lrTris.begin(); tri != m_lrTris.end();) {
                        if (tri->right[0] && tri->edges[0] == i)
                            tri = m_lrTris.erase(tri);
                        else
                            ++tri;
                    }
                    for (Tri & rightTri : right.m_triangles) {
                        if (rightTri.edges[0] >= i) --rightTri.edges[0];
                        if (rightTri.edges[1] >= i) --rightTri.edges[1];
                        if (rightTri.edges[2] >= i) --rightTri.edges[2];
                    }
                    for (TempTri & lrTri : m_lrTris) {
                        if (lrTri.right[0] && lrTri.edges[0] >= i) --lrTri.edges[0];
                        if (lrTri.right[1] && lrTri.edges[1] >= i) --lrTri.edges[1];
                        if (lrTri.right[2] && lrTri.edges[2] >= i) --lrTri.edges[2];
                    }
                    redges.erase(redges.begin() + i);
                    break;
                }
            }
        } else {
            rightSideCandidate = bestCandidate;
        }
    }

    omitFromConsiderationScratch.clear();
    while (leftSideCandidate == -1) {
        float bestCos = 0.0f, nextBestCos = 0.0f;
        float bestSideLength = 0.0f, nextBestSideLength = 0.0f;
        int bestCandidate = -1, nextBestCandidate = -1;
        const int leftIndices = left.m_vertIndices.size();
        auto & ledges = left.m_edges;
        const uint lvisize = left.m_vertIndices.size();
        const std::size_t allocSize = static_cast<std::size_t>(lvisize) * lvisize * sizeof(int);
        int * reverseEdgeLookup = static_cast<int *>(std::calloc(allocSize, 1));
        for (uint i = 0; i < ledges.size(); ++i) {
            reverseEdgeLookup[ledges[i].verts[0] * lvisize + ledges[i].verts[1]] = 1;
        }
        for (int i = 0; i < leftIndices; ++i) {
            if (i == leftEnd || std::find(omitFromConsiderationScratch.begin(), omitFromConsiderationScratch.end(), i)
                                    != omitFromConsiderationScratch.end()) continue;
            bool isConnected = false;
            if (reverseEdgeLookup[i * lvisize + leftEnd] != 0 ||
                reverseEdgeLookup[leftEnd * lvisize + i] != 0) {
                isConnected = true;
            }
            if (!isConnected) continue;
            if (MapAnalysis::orientation(m_pVerts->at(left.m_vertIndices[leftEnd]),
                                      m_pVerts->at(right.m_vertIndices[rightEnd]),
                                         m_pVerts->at(left.m_vertIndices[i])) != 2) continue;
            const GameCore::PlotCoord bc = m_pVerts->at(left.m_vertIndices[leftEnd]) - m_pVerts->at(left.m_vertIndices[i]);
            const float bcLength = std::sqrt(HexMagnitudeSq(bc));
            const float cosine = HexDotProduct(ab, bc) / bcLength;
            if (bestCandidate == -1 || cosine > bestCos) {
                nextBestSideLength = bestSideLength;
                nextBestCos = bestCos;
                nextBestCandidate = bestCandidate;
                bestSideLength = bcLength;
                bestCos = cosine;
                bestCandidate = i;
            } else if (nextBestCandidate == -1 || cosine > nextBestCos) {
                nextBestSideLength = bcLength;
                nextBestCos = cosine;
                nextBestCandidate = i;
            }
        }
        std::free(reverseEdgeLookup);

        if (bestCandidate == -1) break;
        if (nextBestCandidate != -1 &&
            IsInCircle(m_pVerts->at(left.m_vertIndices[leftEnd]),
                       m_pVerts->at(right.m_vertIndices[rightEnd]),
                       m_pVerts->at(left.m_vertIndices[bestCandidate]),
                       m_pVerts->at(left.m_vertIndices[nextBestCandidate]))) {
            omitFromConsiderationScratch.base_type::push_back(bestCandidate);
            for (uint i = 0; i < ledges.size(); ++i) {
                const Edge edge = ledges[i];
                if ((edge.verts[0] == bestCandidate || edge.verts[1] == bestCandidate) &&
                    (edge.verts[0] == leftEnd || edge.verts[1] == leftEnd)) {
                    for (auto tri = left.m_triangles.begin(); tri != left.m_triangles.end();) {
                        if (tri->edges[0] == i || tri->edges[1] == i || tri->edges[2] == i)
                            tri = left.m_triangles.erase(tri);
                        else
                            ++tri;
                    }
                    for (auto tri = m_lrTris.begin(); tri != m_lrTris.end();) {
                        if (tri->left[0] && tri->edges[0] == i)
                            tri = m_lrTris.erase(tri);
                        else
                            ++tri;
                    }
                    for (Tri & leftTri : left.m_triangles) {
                        if (leftTri.edges[0] >= i) --leftTri.edges[0];
                        if (leftTri.edges[1] >= i) --leftTri.edges[1];
                        if (leftTri.edges[2] >= i) --leftTri.edges[2];
                    }
                    for (TempTri & lrTri : m_lrTris) {
                        if (lrTri.left[0] && lrTri.edges[0] >= i) --lrTri.edges[0];
                        if (lrTri.left[1] && lrTri.edges[1] >= i) --lrTri.edges[1];
                        if (lrTri.left[2] && lrTri.edges[2] >= i) --lrTri.edges[2];
                    }
                    ledges.erase(ledges.begin() + i);
                    break;
                }
            }
        } else {
            leftSideCandidate = bestCandidate;
        }
    }

    if (leftSideCandidate == -1) {
        if (rightSideCandidate == -1) return false;
        m_lrEdges.push_back();
        m_lrEdges.back().verts[0] = leftEnd;
        m_lrEdges.back().verts[1] = rightSideCandidate;
        m_lrTris.push_back();
        m_lrTris.back().edges[0] = -1;
        m_lrTris.back().left[0] = false;
        m_lrTris.back().right[0] = true;
        for (uint i = 0; i < right.m_edges.size(); ++i) {
            if ((right.m_edges[i].verts[0] == rightEnd || right.m_edges[i].verts[0] == rightSideCandidate) &&
                (right.m_edges[i].verts[1] == rightEnd || right.m_edges[i].verts[1] == rightSideCandidate)) {
                m_lrTris.back().edges[0] = i;
            }
        }
        m_lrTris.back().edges[1] = m_lrEdges.size() - 1;
        m_lrTris.back().left[1] = false;
        m_lrTris.back().right[1] = false;
        m_lrTris.back().edges[2] = m_lrEdges.size() - 2;
        m_lrTris.back().left[2] = false;
        m_lrTris.back().right[2] = false;
    } else if (rightSideCandidate == -1) {
        m_lrEdges.push_back();
        m_lrEdges.back().verts[0] = leftSideCandidate;
        m_lrEdges.back().verts[1] = rightEnd;
        m_lrTris.push_back();
        m_lrTris.back().edges[0] = -1;
        m_lrTris.back().left[0] = true;
        m_lrTris.back().right[0] = false;
        for (uint i = 0; i < left.m_edges.size(); ++i) {
            if ((left.m_edges[i].verts[0] == leftEnd || left.m_edges[i].verts[0] == leftSideCandidate) &&
                (left.m_edges[i].verts[1] == leftEnd || left.m_edges[i].verts[1] == leftSideCandidate)) {
                m_lrTris.back().edges[0] = i;
            }
        }
        m_lrTris.back().edges[1] = m_lrEdges.size() - 2;
        m_lrTris.back().left[1] = false;
        m_lrTris.back().right[1] = false;
        m_lrTris.back().edges[2] = m_lrEdges.size() - 1;
        m_lrTris.back().left[2] = false;
        m_lrTris.back().right[2] = false;
    } else {
        m_lrEdges.push_back();
        if (IsInCircle(m_pVerts->at(left.m_vertIndices[leftEnd]),
                          m_pVerts->at(right.m_vertIndices[rightEnd]),
                          m_pVerts->at(right.m_vertIndices[rightSideCandidate]),
                          m_pVerts->at(left.m_vertIndices[leftSideCandidate]))) {
            m_lrEdges.back().verts[0] = leftSideCandidate;
            m_lrEdges.back().verts[1] = rightEnd;
            m_lrTris.push_back();
            m_lrTris.back().edges[0] = -1;
            m_lrTris.back().left[0] = true;
            m_lrTris.back().right[0] = false;
            for (uint i = 0; i < left.m_edges.size(); ++i) {
                if ((left.m_edges[i].verts[0] == leftEnd || left.m_edges[i].verts[0] == leftSideCandidate) &&
                    (left.m_edges[i].verts[1] == leftEnd || left.m_edges[i].verts[1] == leftSideCandidate)) {
                    m_lrTris.back().edges[0] = i;
                }
            }
            m_lrTris.back().edges[1] = m_lrEdges.size() - 2;
            m_lrTris.back().left[1] = false;
            m_lrTris.back().right[1] = false;
            m_lrTris.back().edges[2] = m_lrEdges.size() - 1;
            m_lrTris.back().left[2] = false;
            m_lrTris.back().right[2] = false;
        } else {
            m_lrEdges.back().verts[0] = leftEnd;
            m_lrEdges.back().verts[1] = rightSideCandidate;
            m_lrTris.push_back();
            m_lrTris.back().edges[0] = -1;
            m_lrTris.back().left[0] = false;
            m_lrTris.back().right[0] = true;
            for (uint i = 0; i < right.m_edges.size(); ++i) {
                if ((right.m_edges[i].verts[0] == rightEnd || right.m_edges[i].verts[0] == rightSideCandidate) &&
                    (right.m_edges[i].verts[1] == rightEnd || right.m_edges[i].verts[1] == rightSideCandidate)) {
                    m_lrTris.back().edges[0] = i;
                }
            }
            m_lrTris.back().edges[1] = m_lrEdges.size() - 1;
            m_lrTris.back().left[1] = false;
            m_lrTris.back().right[1] = false;
            m_lrTris.back().edges[2] = m_lrEdges.size() - 2;
            m_lrTris.back().left[2] = false;
            m_lrTris.back().right[2] = false;
        }
    }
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

// Linux XP2 RVA 0x2cf3c50
void MergeRegion::LogRegion() {
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(0x94ee4ab3u);
    if (!log) return;
    for (uint i = 0; i < m_triangles.size(); ++i) {
        const int a = m_edges[m_triangles[i].edges[0]].verts[0];
        const int b = m_edges[m_triangles[i].edges[0]].verts[1];
        int c = m_edges[m_triangles[i].edges[1]].verts[0];
        const int other = m_edges[m_triangles[i].edges[1]].verts[1];
        if (c == a || c == b) c = other;
        m_edges[m_triangles[i].edges[2]].verts[0];
        m_edges[m_triangles[i].edges[2]].verts[1];
        const PlotCoord& plotA = m_pVerts->at(m_vertIndices[a]);
        const PlotCoord& plotB = m_pVerts->at(m_vertIndices[b]);
        const PlotCoord& plotC = m_pVerts->at(m_vertIndices[c]);
        log->Message(", %d:%d, %d:%d, %d:%d", Hexspace::XToPlotX(plotA.x, plotA.y), plotA.y,
                     Hexspace::XToPlotX(plotB.x, plotB.y), plotB.y, Hexspace::XToPlotX(plotC.x, plotC.y), plotC.y);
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
