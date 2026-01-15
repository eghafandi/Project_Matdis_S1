#include <iostream>
#include <string>
#include <vector>
using namespace std;

void type(bool &directed){

    int c;

    cout << "Is the graph directed or undirected?"<<endl;
    cout << "[1] Directed\n[2] Undirected"<< endl;

    do{

        cout << "Choice: "; cin >> c;

        if (c == 1){

            directed = true;

        } else if (c == 2) {

            directed = false;

        } else {

            cout << "Invalid input, try again!" << endl;

        }

    } while (c < 1 || c > 2);

    cout <<endl;

}

void nodes(int &node){

    cout << "How many nodes does the graph have?"<<endl;
    cout << "Input: "; cin >> node;

}

void edges(int &edge){

    cout << "How many edges does the graph have?" << endl;
    cout << "Input: "; cin >> edge;

}

void edgex(int edge, int node, vector<int> &from, vector<int> &to, vector<int> &weight){

    int f, t, w;

    cout << "Let's connect your " << node << " node(s) with your " << edge << " edge(s)!" << endl<<endl;

    for (int i = 0; i < edge; i++){
        
        cout << "Edge #" << i + 1 << endl;

        do{

            cout << "From node: "; cin >> f;

            if(f < 1 || f > node){

                cout << "Invalid input, try again!"<<endl;

            }

        } while (f < 1 || f > node);

        do{

            cout << "To node: "; cin >> t;

            if(t < 1 || t > node){

                cout << "Invalid input, try again!"<<endl;

            }

        } while (t < 1 || t > node);

        cout << "Weight: "; cin >> w;
        
        from.push_back(f - 1);
        to.push_back(t - 1);
        weight.push_back(w);

        cout <<endl;

    }
}

void djikstra(int node, int start, int end, bool directed, vector<int> &from, vector<int> &to, vector<int> &weight) {
    const int INF = 1000000000;

    // Adjacency matrix
    vector<vector<int>> graph(node, vector<int>(node, INF));

    for (int i = 0; i < node; i++) {
        graph[i][i] = 0;
    }

    for (int i = 0; i < from.size(); i++) {
        int u = from[i];
        int v = to[i];
        int w = weight[i];

        graph[u][v] = w;
        if (!directed) {
            graph[v][u] = w;
        }
    }

    vector<int> dist(node, INF);
    vector<bool> visited(node, false);
    vector<int> parent(node, -1);

    dist[start] = 0;

    // Main Dijkstra loop
    for (int i = 0; i < node - 1; i++) {
        int u = -1;
        int minDist = INF;

        // Pick unvisited node with smallest distance
        for (int j = 0; j < node; j++) {
            if (!visited[j] && dist[j] < minDist) {
                minDist = dist[j];
                u = j;
            }
        }

        if (u == -1) break;
        visited[u] = true;

        // Relax neighbors
        for (int v = 0; v < node; v++) {
            if (!visited[v] && graph[u][v] != INF &&
                dist[u] + graph[u][v] < dist[v]) {

                dist[v] = dist[u] + graph[u][v];
                parent[v] = u;
            }
        }
    }

    if (dist[end] == INF) {
        cout << "No path found!" << endl;
        return;
    }

    cout << "Distance = " << dist[end] << endl;

    // Manual path reverse
    vector<int> path;
    int cur = end;
    while (cur != -1) {
        path.push_back(cur);
        cur = parent[cur];
    }

    cout << "Path: ";
    for (int i = path.size() - 1; i >= 0; i--) {
        cout << path[i] + 1;
        if (i != 0) cout << " -> ";
    }
    cout << endl;
}

void run(int &node, bool directed, vector<int> &from, vector<int> &to, vector<int> &weight){

    int start;
    int end;
    int c;

    do{

        cout << "You have " << node << " node(s)..."<<endl;

        do{

            cout << "Select starting node: "; cin >> start;

            if (start < 1 || start > node){

                cout << "Invalid input, try again!"<< endl;

            }

        } while (start < 1 || start > node);

        do{

            cout << "Select destination: "; cin >> end;

            if (end < 1 || end > node){

                cout << "Invalid input, try again!"<<endl;

            }

        } while (end < 1 || end > node);

        cout << "Closest path from node #" << start << " to node #" << end << " is: " <<endl;

        start--;
        end--;
        
        djikstra(node, start, end, directed, from, to, weight);

        cout << "\nAnother go?" << endl;
        cout << "[1] Yes\n[0] Exit program"<<endl;

        do{

            cout << "Choice: "; cin >> c;

            if (c < 0 || c > 1){

                cout << "Invalid input, try again!" <<endl;

            } else {

                cout <<endl<<endl;

            }

        } while (c < 0 || c > 1);

    } while (c != 0);

}

int main() {

    int node;
    int edge;
    bool directed;
    vector<int> from;
    vector<int> to;
    vector<int> weight;

    system("cls");
    type(directed);
    nodes(node);
    edges(edge);

    system("cls");
    edgex(edge, node, from, to, weight);

    bool negative = false;

    for (int i = 0; i < weight.size(); i++) {

        if (weight[i] < 0) {

            negative = true;
            break;

        }

    }

    if (negative == true) {

        cout << "WARNING!! Dijkstra's algorithm doesn't support negative weighted edges, results may incorrect..." << endl << endl;

    }

    run(node, directed, from, to, weight);

    return 0;
}