#include <iostream>
using namespace std;

#define MAX 25

int graph[MAX][MAX];
int path[MAX];
int V;


bool isSafe(int v, int pos) {
   
    if (graph[path[pos - 1]][v] == 0)
        return false;

    for (int i = 0; i < pos; i++)
        if (path[i] == v)
            return false;

    return true;
}

bool hamCycleUtil(int pos) {
    if (pos == V) {
        if (graph[path[pos - 1]][path[0]] == 1)
            return true;
        else
            return false;
    }

    for (int v = 1; v < V; v++) {
        if (isSafe(v, pos)) {
            path[pos] = v;

            if (hamCycleUtil(pos + 1))
                return true;

            path[pos] = -1; 
        }
    }

    return false;
}

void hamCycle() {
    for (int i = 0; i < V; i++)
        path[i] = -1;

    path[0] = 0; 

    if (!hamCycleUtil(1)) {
        cout << "\n? No Hamiltonian Cycle exists\n";
        return;
    }

    cout << "\n? Hamiltonian Cycle found:\n";
    for (int i = 0; i < V; i++)
        cout << path[i] << " -> ";
    cout << path[0] << endl;
}

int main() {
    cout << "Enter number of tourist spots: ";
    cin >> V;

    cout << "\nEnter adjacency matrix (0 or 1):\n";
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            cin >> graph[i][j];
        }
    }

    hamCycle();

    return 0;
}
