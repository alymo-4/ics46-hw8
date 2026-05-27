#include "graph.h"

void error(string msg)
{
    cerr << "ERROR: " << msg << endl;
}

DisjointSet::DisjointSet(int numVertices)
{
    subsets.resize(numVertices);
	for (Vertex v = 0; v < numVertices; ++v) {makeSet(v);}
}

void DisjointSet::makeSet(Vertex x)
{
    subsets[x].parent = x;
}

Vertex DisjointSet::findSet(Vertex x)
{
    if (subsets[x].parent != x) {subsets[x].parent = findSet(subsets[x].parent);}
	return subsets[x].parent;
}

void DisjointSet::unionSets(Vertex x, Vertex y)
{
    Vertex rootX = findSet(x);
	Vertex rootY = findSet(y);
	if (rootX != rootY) {subsets[rootY].parent = rootX;}
}

bool compare_edges_by_weight(const Edge& a, const Edge& b)
{
    return a.weight < b.weight;
}

Graph Graph::sort_edges() const
{
    Graph sorted_graph = *this;
    sort(sorted_graph.begin(), sorted_graph.end(), compare_edges_by_weight);
    return sorted_graph;
}

VertexList Graph::edges_from(Vertex vertex) const
{
    VertexList neighbors;
	for (const Edge& edge : *this) {
	    if (edge.u == vertex) {neighbors.push_back(edge.v);}
	}
    return neighbors;
}

EdgeList Kruskals(const Graph& G)
{
    DisjointSet ds (G.numVertices);
	Graph sorted_edges = G.sort_edges();
	EdgeList result;

	for (const Edge& e : sorted_edges) {
	    Vertex rootU = ds.findSet(e.u);
		Vertex rootV = ds.findSet(e.v);
		if (rootU != rootV) {
		    result.push_back(e);
		    ds.unionSets(rootU, rootV);
		}
	}
	return result;
}

int sum_weights(EdgeList const& L)
{
    int total = 0;

	for (const Edge& edge : L) {
	    total += edge.weight;
	}

    return total;
}

void file_to_graph(string filename, Graph & G)
{
    ifstream in(filename);
	if (!in) {error("unable to open file " + filename);}
	in >> G;
}

VertexList dfs(const Graph& graph, Vertex startVertex)
{
    VertexList result;
	if (graph.numVertices == 0 ) {return result;}

	vector<bool> visited(graph.numVertices, false);
	stack<Vertex> stk;

	visited[startVertex] = true;
	stk.push(startVertex);

	while (!stk.empty()) {
	    Vertex vertex = stk.top();
		stk.pop();
		result.push_back(vertex);

		for (Vertex neighbor : graph.edges_from(vertex)) {
		    if (!visited[neighbor]) {
			    visited[neighbor] = true;
				stk.push(neighbor);
			}
		}
	}
	return result;
}

VertexList bfs(const Graph& graph, Vertex startVertex)
{
    VertexList result;
	if (graph.numVertices == 0) {return result;}

	vector<bool> visited(graph.numVertices, false);
    queue<Vertex> q;

	visited[startVertex] = true;
    q.push(startVertex);

	while (!q.empty()) {
        Vertex vertex = q.front();
        q.pop();
        result.push_back(vertex);

        for (Vertex neighbor : graph.edges_from(vertex)) {
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                q.push(neighbor);
            }
        }
    }
    return result;
}

string get_arg(int argc, char *argv[], string def)
{
    if (argc >= 2) {return argv[1];}
	return def;
}
