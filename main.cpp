#include <iostream>
#include <vector>
#include <cmath>
#include <climits>
#include <algorithm>
#include <cfloat> // Necesario para DBL_MAX

using namespace std;

// Estructura para representar una arista de un grafo.
struct Edge {
    int u, v, weight; // Representa los nodos `u` y `v` que conecta la arista y su peso.
};

struct Point {
    int x, y;
};

// Función para comparar dos aristas por peso (para ordenar en el algoritmo de Kruskal).
bool compareEdge(Edge a, Edge b) {
    return a.weight < b.weight; // Retorna `true` si el peso de `a` es menor que el de `b`.
}

// Función para encontrar el representante (o raíz) de un conjunto en la estructura de conjuntos disjuntos.
int findSet(int v, vector<int>& parent) {
    if (v == parent[v]) return v; // Si el nodo es su propio padre, es la raíz del conjunto.
    return parent[v] = findSet(parent[v], parent); // Ruta de compresión para optimizar la búsqueda.
}

// Función para unir dos conjuntos, utilizando el rango para mantener la estructura de árbol balanceada.
void unionSets(int a, int b, vector<int>& parent, vector<int>& rank) {
    a = findSet(a, parent); // Encuentra la raíz del conjunto de `a`.
    b = findSet(b, parent); // Encuentra la raíz del conjunto de `b`.
    if (a != b) {
        if (rank[a] < rank[b]) swap(a, b); // Une por rango para minimizar la profundidad del árbol.
        parent[b] = a; // Asigna `a` como el padre de `b`.
        if (rank[a] == rank[b]) rank[a]++; // Incrementa el rango si ambos árboles tienen el mismo rango.
    }
}

// Función de Kruskal para encontrar el árbol de expansión mínima (MST) de un grafo.
vector<Edge> kruskal(int n, vector<vector<int>>& graph) {
    vector<Edge> edges; // Vector para almacenar todas las aristas del grafo.
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (graph[i][j] != 0) {
                edges.push_back({i, j, graph[i][j]}); // Agrega la arista `i`-`j` con peso `graph[i][j]`.
            }
        }
    }

    sort(edges.begin(), edges.end(), compareEdge); // Ordena las aristas por peso de menor a mayor.

    vector<int> parent(n), rank(n, 0); // Inicializa los arrays `parent` y `rank`.
    for (int i = 0; i < n; i++) parent[i] = i; // Cada nodo es su propio padre inicialmente.

    vector<Edge> mst; // Vector para almacenar el árbol de expansión mínima.
    for (Edge& e : edges) {
        if (findSet(e.u, parent) != findSet(e.v, parent)) { // Si `u` y `v` están en diferentes conjuntos.
            unionSets(e.u, e.v, parent, rank); // Une los conjuntos de `u` y `v`.
            mst.push_back(e); // Agrega la arista al MST.
        }
    }
    return mst; // Devuelve el MST.
}

// Función de aproximación para resolver el problema del Viajante de Comercio (TSP).
vector<int> tsp(int n, vector<vector<int>>& graph) {
    vector<int> route; // Almacena la ruta final.
    vector<bool> visited(n, false); // Marca los nodos visitados.
    int current = 0; // Comienza desde el nodo 0.
    visited[current] = true;
    route.push_back(current);

    // Encuentra el camino más corto desde el nodo actual hasta el siguiente nodo no visitado.
    for (int i = 1; i < n; i++) {
        int next = -1;
        int minDist = INT_MAX;
        for (int j = 0; j < n; j++) {
            if (!visited[j] && graph[current][j] < minDist) {
                minDist = graph[current][j];
                next = j;
            }
        }
        visited[next] = true;
        route.push_back(next);
        current = next;
    }

    route.push_back(route[0]); // Regresa al nodo de inicio para formar un ciclo.
    return route; // Devuelve la ruta completa.
}

// Algoritmo de Ford-Fulkerson para encontrar el flujo máximo en una red de flujo.
int fordFulkerson(int n, vector<vector<int>>& capacity, int source, int sink) {
    vector<vector<int>> flow(n, vector<int>(n, 0)); // Matriz de flujo inicializada en 0.
    vector<int> parent(n); // Array para almacenar el camino de augmentación.
    int maxFlow = 0; // Variable para almacenar el flujo máximo.

    while (true) {
        vector<bool> visited(n, false); // Marcador de nodos visitados.
        visited[source] = true; // Marca el nodo fuente como visitado.
        parent[source] = -1; // Inicializa el padre del nodo fuente como -1.

        vector<int> residual(n); // Arreglo para almacenar el flujo residual.
        residual[source] = INT_MAX; // El flujo residual en el origen es infinito.

        // Búsqueda en profundidad (DFS) para encontrar un camino de augmentación.
        for (int u = 0; u < n; u++) {
            if (!visited[u]) continue;
            for (int v = 0; v < n; v++) {
                if (!visited[v] && capacity[u][v] - flow[u][v] > 0) {
                    visited[v] = true;
                    parent[v] = u;
                    residual[v] = min(residual[u], capacity[u][v] - flow[u][v]);
                    if (v == sink) break; // Si se ha llegado al nodo sumidero, se interrumpe.
                }
            }
        }

        if (residual[sink] == 0) break; // Si no hay más camino de augmentación, se termina.

        int pathFlow = residual[sink]; // El flujo del camino encontrado.
        maxFlow += pathFlow; // Suma el flujo al flujo máximo.

        // Actualiza el flujo en la red.
        for (int v = sink; v != source; v = parent[v]) {
            int u = parent[v];
            flow[u][v] += pathFlow; // Incrementa el flujo en la dirección de la arista.
            flow[v][u] -= pathFlow; // Disminuye el flujo en la dirección opuesta.
        }
    }

    return maxFlow; // Devuelve el flujo máximo encontrado.
}


int findClosestCentral(const std::vector<Point>& centrals, const Point& newLocation) {
    int minDistance = INT_MAX;
    int closestIndex = -1;

    for (int i = 0; i < centrals.size(); ++i) {
        int distance = std::pow(centrals[i].x - newLocation.x, 2) + std::pow(centrals[i].y - newLocation.y, 2);
        if (distance < minDistance) {
            minDistance = distance;
            closestIndex = i;
        }
    }
    return closestIndex;
}



int main() {
    // Number of nodes
    int n;
    cin >> n;

    // Distance matrix
    vector<vector<int>> graph(n, vector<int>(n));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> graph[i][j];

    // Capacity matrix
    vector<vector<int>> capacity(n, vector<int>(n));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> capacity[i][j];

    // Read central locations
    vector<Point> centrals(n);
    for (int i = 0; i < n; ++i) {
        char paren1, paren2, comma;
        cin >> paren1 >> centrals[i].x >> comma >> centrals[i].y >> paren2;
    }

    // Read new contract location
    Point newLocation;
    char paren1, paren2, comma;
    cin >> paren1 >> newLocation.x >> comma >> newLocation.y >> paren2;

    // 1. Minimum Spanning Tree (Kruskal)
    cout << "1.\n";
    auto mst = kruskal(n, graph);
    for (auto &edge : mst)
        cout << "(" << char('A' + edge.u) << ", " << char('A' + edge.v) << ")\n";

    // 2. Traveling Salesman Problem
    cout << "2.\n";
    auto route = tsp(n, graph);
    for (auto &city : route)
        cout << char('A' + city) << " ";
    cout << "\n";

    // 3. Maximum Flow (Ford-Fulkerson)
    int source = 0, sink = n - 1;
    int max_flow = fordFulkerson(n, capacity, source, sink);
    cout << "3.\n" << max_flow << "\n";

    // 4. Closest Central Location
    int closestCentral = findClosestCentral(centrals, newLocation);
    cout << "4.\n(" 
         << centrals[closestCentral].x << ", " 
         << centrals[closestCentral].y << ")\n";

    return 0;
}