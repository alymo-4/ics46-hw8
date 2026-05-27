#include <gtest/gtest.h>

#include "graph.h"

// Sum Weights
TEST(SumWeights, EmptyList)
{
    EdgeList edges;
    EXPECT_EQ(sum_weights(edges), 0);
}

TEST(SumWeights, OneEdge)
{
    EdgeList edges = {
        {0, 1, 7}
    };

    EXPECT_EQ(sum_weights(edges), 7);
}

TEST(SumWeights, MultipleEdges)
{
    EdgeList edges = {
        {0, 1, 7},
        {1, 2, 3},
        {2, 3, 5}
    };

    EXPECT_EQ(sum_weights(edges), 15);
}


// File to Graph
TEST(FileToGraph, ReadsSmallFile)
{
    Graph G;
    file_to_graph("src/small.txt", G);

    EXPECT_EQ(G.numVertices, 4);
    EXPECT_EQ(G.size(), 6);
    EXPECT_EQ(G[0].u, 0);
    EXPECT_EQ(G[0].v, 3);
    EXPECT_EQ(G[0].weight, 1);
}


// Graph Sort Edges
TEST(GraphSortEdges, EmptyGraph)
{
    Graph G;

    Graph sorted = G.sort_edges();

    EXPECT_TRUE(sorted.empty());
}

TEST(GraphSortEdges, SingleEdge)
{
    Graph G;
    G.push_back({0, 1, 10});

    Graph sorted = G.sort_edges();

    EXPECT_EQ(sorted.size(), 1);
    EXPECT_EQ(sorted[0].weight, 10);
}

TEST(GraphSortEdges, AlreadySorted)
{
    Graph G;
    G.push_back({0, 1, 1});
    G.push_back({1, 2, 3});
    G.push_back({2, 3, 5});

    Graph sorted = G.sort_edges();

    EXPECT_EQ(sorted[0].weight, 1);
    EXPECT_EQ(sorted[1].weight, 3);
    EXPECT_EQ(sorted[2].weight, 5);
}

TEST(GraphSortEdges, ReverseOrder)
{
    Graph G;
    G.push_back({0, 1, 9});
    G.push_back({1, 2, 5});
    G.push_back({2, 3, 1});

    Graph sorted = G.sort_edges();

    EXPECT_EQ(sorted[0].weight, 1);
    EXPECT_EQ(sorted[1].weight, 5);
    EXPECT_EQ(sorted[2].weight, 9);
}

TEST(GraphSortEdges, DuplicateWeights)
{
    Graph G;
    G.push_back({0, 1, 5});
    G.push_back({1, 2, 5});
    G.push_back({2, 3, 1});

    Graph sorted = G.sort_edges();

    EXPECT_EQ(sorted[0].weight, 1);
    EXPECT_EQ(sorted[1].weight, 5);
    EXPECT_EQ(sorted[2].weight, 5);
}

TEST(GraphSortEdges, SortsByWeightAscending)
{
    Graph G;
    G.numVertices = 4;

    G.push_back({0, 1, 7});
    G.push_back({0, 3, 5});
    G.push_back({5, 6, 1});

    Graph sorted = G.sort_edges();

    EXPECT_EQ(sorted.numVertices, 4);
    EXPECT_EQ(sorted[0].weight, 1);
    EXPECT_EQ(sorted[1].weight, 5);
    EXPECT_EQ(sorted[2].weight, 7);
}


// Graph Edges From
TEST(EdgesFrom, EmptyGraph)
{
    Graph G;

    VertexList neighbors = G.edges_from(0);

    EXPECT_TRUE(neighbors.empty());
}

TEST(EdgesFrom, NoOutgoingEdges)
{
    Graph G;
    G.push_back({0, 1, 5});

    VertexList neighbors = G.edges_from(2);

    EXPECT_TRUE(neighbors.empty());
}

TEST(EdgesFrom, OneNeighbor)
{
    Graph G;
    G.push_back({0, 1, 5});

    VertexList neighbors = G.edges_from(0);

    ASSERT_EQ(neighbors.size(), 1);
    EXPECT_EQ(neighbors[0], 1);
}

TEST(EdgesFrom, MultipleNeighbors)
{
    Graph G;

    G.push_back({0, 1, 5});
    G.push_back({0, 2, 7});
    G.push_back({0, 3, 1});

    VertexList neighbors = G.edges_from(0);

    ASSERT_EQ(neighbors.size(), 3);

    EXPECT_EQ(neighbors[0], 1);
    EXPECT_EQ(neighbors[1], 2);
    EXPECT_EQ(neighbors[2], 3);
}

TEST(EdgesFrom, IgnoresOtherEdges)
{
    Graph G;

    G.push_back({0, 1, 5});
    G.push_back({2, 3, 7});
    G.push_back({1, 4, 1});

    VertexList neighbors = G.edges_from(0);

    ASSERT_EQ(neighbors.size(), 1);
    EXPECT_EQ(neighbors[0], 1);
}


// Disjoint Set
TEST(DisjointSet, ConstructorCreatesSingletonSets)
{
    DisjointSet ds(5);

    EXPECT_EQ(ds.findSet(0), 0);
    EXPECT_EQ(ds.findSet(1), 1);
    EXPECT_EQ(ds.findSet(2), 2);
    EXPECT_EQ(ds.findSet(3), 3);
    EXPECT_EQ(ds.findSet(4), 4);
}

TEST(DisjointSet, ConstructorHandlesOneVertex)
{
    DisjointSet ds(1);

    EXPECT_EQ(ds.findSet(0), 0);
}

TEST(DisjointSet, MakeSetKeepsVertexAsOwnParent)
{
    DisjointSet ds(3);

    ds.makeSet(1);

    EXPECT_EQ(ds.findSet(1), 1);
}

TEST(DisjointSet, MakeSetWorksForFirstAndLastVertex)
{
    DisjointSet ds(4);

    ds.makeSet(0);
    ds.makeSet(3);

    EXPECT_EQ(ds.findSet(0), 0);
    EXPECT_EQ(ds.findSet(3), 3);
}

TEST(DisjointSet, FindSetCanBeCalledRepeatedly)
{
    DisjointSet ds(3);

    EXPECT_EQ(ds.findSet(2), 2);
    EXPECT_EQ(ds.findSet(2), 2);
    EXPECT_EQ(ds.findSet(2), 2);
}

TEST(DisjointSet, UnionSetsConnectsTwoVertices)
{
    DisjointSet ds(3);

    ds.unionSets(0, 1);

    EXPECT_EQ(ds.findSet(0), ds.findSet(1));
}

TEST(DisjointSet, UnionSetsLeavesUnconnectedVertexSeparate)
{
    DisjointSet ds(3);

    ds.unionSets(0, 1);

    EXPECT_NE(ds.findSet(0), ds.findSet(2));
}

TEST(DisjointSet, UnionSetsConnectsMultipleVertices)
{
    DisjointSet ds(4);

    ds.unionSets(0, 1);
    ds.unionSets(1, 2);

    EXPECT_EQ(ds.findSet(0), ds.findSet(1));
    EXPECT_EQ(ds.findSet(1), ds.findSet(2));
    EXPECT_NE(ds.findSet(0), ds.findSet(3));
}

TEST(DisjointSet, UnionSameVertexDoesNotBreakSet)
{
    DisjointSet ds(3);

    ds.unionSets(1, 1);

    EXPECT_EQ(ds.findSet(1), 1);
}


// Disjoint Set Recursive Find Set
TEST(DisjointSet, FindSetInitiallyReturnsSelf)
{
    DisjointSet ds(3);

    EXPECT_EQ(ds.findSet(0), 0);
    EXPECT_EQ(ds.findSet(1), 1);
    EXPECT_EQ(ds.findSet(2), 2);
}

TEST(DisjointSet, FindSetAfterUnion)
{
    DisjointSet ds(3);

    ds.unionSets(0, 1);

    EXPECT_EQ(ds.findSet(0), ds.findSet(1));
}

TEST(DisjointSet, RecursiveFindSetWorks)
{
    DisjointSet ds(4);

    ds.unionSets(0, 1);
    ds.unionSets(1, 2);

    EXPECT_EQ(ds.findSet(2), ds.findSet(0));
}


// Kruskals
TEST(Kruskals, EmptyGraph)
{
    Graph G;
    G.numVertices = 0;

    EdgeList mst = Kruskals(G);

    EXPECT_TRUE(mst.empty());
}

TEST(Kruskals, SingleEdgeGraph)
{
    Graph G;
    G.numVertices = 2;

    G.push_back({0, 1, 5});

    EdgeList mst = Kruskals(G);

    ASSERT_EQ(mst.size(), 1);
    EXPECT_EQ(sum_weights(mst), 5);
}

TEST(Kruskals, TriangleGraphAvoidsCycle)
{
    Graph G;
    G.numVertices = 3;

    G.push_back({0, 1, 1});
    G.push_back({1, 2, 2});
    G.push_back({0, 2, 3});

    EdgeList mst = Kruskals(G);

    EXPECT_EQ(mst.size(), 2);
    EXPECT_EQ(sum_weights(mst), 3);
}

TEST(Kruskals, UsesSmallestEdges)
{
    Graph G;
    G.numVertices = 4;

    G.push_back({0, 1, 10});
    G.push_back({0, 2, 1});
    G.push_back({2, 3, 2});
    G.push_back({1, 3, 50});

    EdgeList mst = Kruskals(G);

    EXPECT_EQ(sum_weights(mst), 13);
}


// DFS
TEST(DFS, EmptyGraph)
{
    Graph G;
    G.numVertices = 0;

    VertexList result = dfs(G, 0);

    EXPECT_TRUE(result.empty());
}

TEST(DFS, SingleVertex)
{
    Graph G;
    G.numVertices = 1;

    VertexList result = dfs(G, 0);

    ASSERT_EQ(result.size(), 1);
    EXPECT_EQ(result[0], 0);
}

TEST(DFS, SimplePath)
{
    Graph G;
    G.numVertices = 4;

    G.push_back({0, 1, 1});
    G.push_back({1, 2, 1});
    G.push_back({2, 3, 1});

    VertexList result = dfs(G, 0);

    ASSERT_EQ(result.size(), 4);
    EXPECT_EQ(result[0], 0);
    EXPECT_EQ(result[1], 1);
    EXPECT_EQ(result[2], 2);
    EXPECT_EQ(result[3], 3);
}

TEST(DFS, DoesNotVisitDisconnectedVertex)
{
    Graph G;
    G.numVertices = 4;

    G.push_back({0, 1, 1});
    G.push_back({2, 3, 1});

    VertexList result = dfs(G, 0);

    ASSERT_EQ(result.size(), 2);
    EXPECT_EQ(result[0], 0);
    EXPECT_EQ(result[1], 1);
}


// BFS
TEST(BFS, EmptyGraph)
{
    Graph G;
    G.numVertices = 0;

    VertexList result = bfs(G, 0);

    EXPECT_TRUE(result.empty());
}

TEST(BFS, SingleVertex)
{
    Graph G;
    G.numVertices = 1;

    VertexList result = bfs(G, 0);

    ASSERT_EQ(result.size(), 1);
    EXPECT_EQ(result[0], 0);
}

TEST(BFS, SimplePath)
{
    Graph G;
    G.numVertices = 4;

    G.push_back({0, 1, 1});
    G.push_back({1, 2, 1});
    G.push_back({2, 3, 1});

    VertexList result = bfs(G, 0);

    ASSERT_EQ(result.size(), 4);
    EXPECT_EQ(result[0], 0);
    EXPECT_EQ(result[1], 1);
    EXPECT_EQ(result[2], 2);
    EXPECT_EQ(result[3], 3);
}

TEST(BFS, VisitsBreadthBeforeDepth)
{
    Graph G;
    G.numVertices = 4;

    G.push_back({0, 1, 1});
    G.push_back({0, 2, 1});
    G.push_back({1, 3, 1});

    VertexList result = bfs(G, 0);

    ASSERT_EQ(result.size(), 4);
    EXPECT_EQ(result[0], 0);
    EXPECT_EQ(result[1], 1);
    EXPECT_EQ(result[2], 2);
    EXPECT_EQ(result[3], 3);
}

TEST(BFS, DoesNotVisitDisconnectedVertex)
{
    Graph G;
    G.numVertices = 4;

    G.push_back({0, 1, 1});
    G.push_back({2, 3, 1});

    VertexList result = bfs(G, 0);

    ASSERT_EQ(result.size(), 2);
    EXPECT_EQ(result[0], 0);
    EXPECT_EQ(result[1], 1);
}
