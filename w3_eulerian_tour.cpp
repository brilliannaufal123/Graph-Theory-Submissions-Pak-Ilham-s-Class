#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>
using namespace std;

class Graph {
private:
    int V;
    vector<vector<int>> adj;

public:
    Graph(int vertices) : V(vertices) {
        adj.resize(V);
    }

    void addEdge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void removeEdge(int u, int v) {
        auto it = find(adj[u].begin(), adj[u].end(), v);
        if (it != adj[u].end()) adj[u].erase(it);
        it = find(adj[v].begin(), adj[v].end(), u);
        if (it != adj[v].end()) adj[v].erase(it);
    }

    int dfsCount(int v, vector<bool>& visited) {
        visited[v] = true;
        int count = 1;
        for (int u : adj[v]) {
            if (!visited[u]) count += dfsCount(u, visited);
        }
        return count;
    }

    // Fleury bridge check
    bool isValidNextEdge(int u, int v) {
        if (adj[u].size() == 1) return true;
        vector<bool> visited(V, false);
        int count1 = dfsCount(u, visited);

        removeEdge(u, v);
        fill(visited.begin(), visited.end(), false);
        int count2 = dfsCount(u, visited);
        addEdge(u, v);

        return count1 <= count2;
    }

    // connectivity check
    bool isConnected() {
        vector<bool> visited(V, false);
        int start = -1;
        for (int i = 0; i < V; i++) if (!adj[i].empty()) { start = i; break; }
        if (start == -1) return true; 

        stack<int> st;
        st.push(start);
        visited[start] = true;

        while (!st.empty()) {
            int u = st.top(); st.pop();
            for (int v : adj[u]) {
                if (!visited[v]) {
                    visited[v] = true;
                    st.push(v);
                }
            }
        }
        for (int i = 0; i < V; i++) {
            if (!adj[i].empty() && !visited[i]) return false;
        }
        return true;
    }

    // choose start node
    int getStartVertex() {
        int oddDegree = 0, start = 0;
        for (int i = 0; i < V; i++) {
            if ((int)adj[i].size() % 2 == 1) {
                oddDegree++;
                start = i;
            }
        }
        if (oddDegree == 0 || oddDegree == 2) {
            if (oddDegree == 0) {
                for (int i = 0; i < V; ++i) if (!adj[i].empty()) return i;
                return 0;
            }
            return start;
        }
        return -1;
    }

    void findEulerianPath() {
        if (!isConnected()) {
            cout << "euler path not found\n";
            return;
        }

        int start = getStartVertex();
        if (start == -1) {
            cout << "euler path not found\n";
            return;
        }

        // Fleury’s Algorithm
        cout << " FLEURY'S ALGORITHM \n";
        Graph temp1 = *this;
        vector<int> fleuryPath;
        int curr = start;

        long long totalE = 0;
        for (int i = 0; i < temp1.V; ++i) totalE += (int)temp1.adj[i].size();
        totalE /= 2;
        long long used = 0;

        while (used < totalE) {
            int next = -1;
            // choose smallest
            sort(temp1.adj[curr].begin(), temp1.adj[curr].end()); // choose smallest
            for (int v : temp1.adj[curr]) {
                if (temp1.isValidNextEdge(curr, v)) {
                    next = v;
                    break;
                }
            }
            if (next == -1) {
                if (temp1.adj[curr].empty()) break;
                next = temp1.adj[curr][0];
            }
            fleuryPath.push_back(curr);
            temp1.removeEdge(curr, next);
            curr = next;
            ++used;
        }
        fleuryPath.push_back(curr);

        long long left = 0;
        for (int i = 0; i < temp1.V; ++i) left += (int)temp1.adj[i].size();
        if (left != 0) {
            cout << "euler path not found\n\n";
        } else {
            cout << "Euler path: ";
            for (int i = 0; i < (int)fleuryPath.size(); i++) {
                cout << fleuryPath[i];
                if (i < (int)fleuryPath.size() - 1) cout << " -> ";
            }
            cout << "\n\n";
        }

        // Hierholzer’s Algorithm
        cout << " HIERHOLZER'S ALGORITHM \n";
        Graph temp2 = *this;
        vector<int> hierPath;
        stack<int> st;

        st.push(start);
        while (!st.empty()) {
            int u = st.top();
            if (!temp2.adj[u].empty()) {
                sort(temp2.adj[u].begin(), temp2.adj[u].end()); // choose smallest
                int v = temp2.adj[u].back();
                temp2.removeEdge(u, v);
                st.push(v);
            } else {
                hierPath.push_back(st.top());
                st.pop();
            }
        }

        reverse(hierPath.begin(), hierPath.end());
        if (hierPath.empty()) {
            cout << "euler path not found\n";
        } else {
            cout << "Euler path: ";
            for (int i = 0; i < (int)hierPath.size(); i++) {
                cout << hierPath[i];
                if (i < (int)hierPath.size() - 1) cout << " -> ";
            }
            cout << "\n";
        }
    }
};

int main() {
    int V, E;
    cout << "Enter number of vertices: ";
    cin >> V;
    cout << "Enter number of edges: ";
    cin >> E;

    Graph g(V);

    cout << "Enter edges (u v):\n";
    for (int i = 0; i < E; i++) {
        int u, v;
        cin >> u >> v;
        g.addEdge(u, v);
    }

    g.findEulerianPath();
    return 0;
}
