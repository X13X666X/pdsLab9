#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>

using namespace std;

int** adjMatrix;
bool* visited;
int* bfs_num;
int counterBFS = 0;

struct Queue {
    int data[1000];
    int head = 0;
    int tail = 0;

    void push(int x) { data[tail++] = x; }
    void pop() { if (head < tail) head++; }
    int front() { return data[head]; }
    bool empty() { return head == tail; }
};

// --------------------------------------------------------------

int countRows(const string& filename) {
    ifstream fin(filename);
    int n = 0;
    string line;
    while (getline(fin, line))
        n++;
    return n;
}

// --------------------------------------------------------------

void readMatrix(const string& filename, int n) {
    ifstream fin(filename);
    adjMatrix = new int* [n];

    for (int i = 0; i < n; i++) {
        adjMatrix[i] = new int[n];
        for (int j = 0; j < n; j++)
            fin >> adjMatrix[i][j];
    }
    fin.close();
}

// --------------------------------------------------------------
// Створює рядок зі значеннями черги без першого елемента

string queueToString(Queue q) {
    if (!q.empty()) q.pop();

    string s = "";
    while (!q.empty()) {
        s += to_string(q.front()) + " ";
        q.pop();
    }
    return s;
}

// --------------------------------------------------------------

void BFS(int start, int n) {
    Queue q;

    visited = new bool[n];
    bfs_num = new int[n];

    for (int i = 0; i < n; i++) {
        visited[i] = false;
        bfs_num[i] = 0;
    }

    cout << "\n=== BFS Traversal Log ===\n\n";
    cout << "+-----------+-------------+-----------------------------+\n";
    cout << "|  Vertex   | BFS Number  |            Queue            |\n";
    cout << "+-----------+-------------+-----------------------------+\n";

    visited[start] = true;
    bfs_num[start] = ++counterBFS;
    q.push(start);

    while (!q.empty()) {
        int v = q.front();
        Queue temp = q;

        string queueStr = queueToString(temp);

        cout << "| " << setw(9) << v
            << " | " << setw(11) << bfs_num[v]
            << " | " << setw(28) << queueStr
            << "|\n";

        q.pop();

        for (int u = 0; u < n; u++) {
            if (adjMatrix[v][u] == 1 && !visited[u]) {
                visited[u] = true;
                bfs_num[u] = ++counterBFS;
                q.push(u);
            }
        }
    }

    cout << "+-----------+-------------+-----------------------------+\n";

    delete[] visited;
    delete[] bfs_num;
}

// --------------------------------------------------------------

int main() {
    string filename;
    cout << "Enter input filename: ";
    cin >> filename;

    int n = countRows(filename);
    readMatrix(filename, n);

    int start;
    cout << "Enter starting vertex: ";
    cin >> start;

    BFS(start, n);

    return 0;
}
