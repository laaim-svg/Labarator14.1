#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>

using namespace std;

// Функция для получения максимального номера вершины из списка рёбер
int getMaxVertex(const vector<pair<int, int>>& edges) {
    int maxV = -1;
    for (const auto& e : edges) {
        maxV = max(maxV, max(e.first, e.second));
    }
    return maxV;
}

// Упражнение 1: Создание матрицы смежности
vector<vector<int>> createAdjacencyMatrix(const vector<pair<int, int>>& edges, int n) {
    vector<vector<int>> M(n, vector<int>(n, 0));
    for (const auto& e : edges) {
        int u = e.first;
        int v = e.second;
        M[u][v] = 1;
        M[v][u] = 1;
    }
    return M;
}

// Вывод матрицы в файл
void saveAdjacencyMatrix(const vector<vector<int>>& M, const string& filename) {
    ofstream out(filename);
    int n = M.size();
    out << n << "\n";
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            out << M[i][j] << " ";
        }
        out << "\n";
    }
    out.close();
    cout << "Записано в файл: " << filename << endl;
}

// Упражнение 2: Построение массива номеров смежных вершин (L, S, D)
struct AdjacencyArray {
    vector<int> L;
    vector<int> S;
    vector<int> D;
    int n;
    int m;
};

AdjacencyArray buildAdjacencyArray(const vector<vector<int>>& M) {
    int n = M.size();
    AdjacencyArray res;
    res.n = n;
    res.L.assign(n, 0);

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (M[i][j] == 1) {
                res.L[i]++;
            }
        }
    }

    res.S.assign(n, 0);
    for (int i = 1; i < n; ++i) {
        res.S[i] = res.S[i - 1] + res.L[i - 1];
    }

    int totalDeg = 0;
    for (int i = 0; i < n; ++i) totalDeg += res.L[i];
    res.m = totalDeg / 2;
    res.D.assign(totalDeg, -1);

    vector<int> currentPos = res.S;

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (M[i][j] == 1) {
                int pos = currentPos[i];
                res.D[pos] = j;
                currentPos[i]++;
            }
        }
    }

    return res;
}

// Вывод массива смежных вершин в файл
void saveAdjacencyArray(const AdjacencyArray& adj, const string& filename) {
    ofstream out(filename);
    out << "n = " << adj.n << "\n";
    out << "m = " << adj.m << "\n\n";

    out << "L (степени вершин):\n";
    for (int i = 0; i < adj.n; ++i) {
        out << "L[" << i << "] = " << adj.L[i] << "\n";
    }

    out << "\nS (указатели):\n";
    for (int i = 0; i < adj.n; ++i) {
        out << "S[" << i << "] = " << adj.S[i] << "\n";
    }

    out << "\nD (массив смежных вершин):\n";
    for (size_t i = 0; i < adj.D.size(); ++i) {
        out << "D[" << i << "] = " << adj.D[i] << "\n";
    }

    out << "\nСписки смежности:\n";
    for (int i = 0; i < adj.n; ++i) {
        out << i << ": ";
        int start = adj.S[i];
        int end = start + adj.L[i];
        for (int j = start; j < end; ++j) {
            out << adj.D[j] << " ";
        }
        out << "\n";
    }

    out.close();
    cout << "Записано в файл: " << filename << endl;
}

// Упражнение 3: Восстановление последовательности рёбер из массива D, S, L
vector<pair<int, int>> restoreEdges(const AdjacencyArray& adj) {
    vector<pair<int, int>> edges;

    for (int u = 0; u < adj.n; ++u) {
        int start = adj.S[u];
        int end = start + adj.L[u];
        for (int j = start; j < end; ++j) {
            int v = adj.D[j];
            if (u < v) {
                edges.push_back({ u, v });
            }
        }
    }

    return edges;
}

// Сохранение списка рёбер в файл
void saveEdges(const vector<pair<int, int>>& edges, const string& filename) {
    ofstream out(filename);
    out << edges.size() << "\n";
    for (const auto& e : edges) {
        out << e.first << " " << e.second << "\n";
    }
    out.close();
    cout << "Записано в файл: " << filename << endl;
}


vector<pair<int, int>> readEdgesFromFile(const string& filename) {
    vector<pair<int, int>> edges;
    ifstream in(filename);
    int u, v;
    while (in >> u >> v) {
        edges.push_back({ u, v });
    }
    in.close();
    return edges;
}

int main() {
    setlocale(LC_ALL, "ru_RU.UTF-8");  
    string inputFile = "neortGraph.txt";
    string matrixFile = "matrixAdj.txt";
    string adjArrayFile = "arrayAdj.txt";
    string restoredEdgesFile = "edgesRest.txt";

    cout << "Чтение графа из файла: " << inputFile << endl;
    vector<pair<int, int>> originalEdges = readEdgesFromFile(inputFile);
    cout << "Прочитано рёбер: " << originalEdges.size() << endl << endl;

    int maxVertex = getMaxVertex(originalEdges);
    int n = maxVertex + 1;
    cout << "Количество вершин: " << n << endl << endl;

    cout << "Упражнение 1. Создание матрицы смежности" << endl;
    vector<vector<int>> M = createAdjacencyMatrix(originalEdges, n);
    saveAdjacencyMatrix(M, matrixFile);

    cout << "\nУпражнение 2. Построение массива номеров смежных вершин" << endl;
    AdjacencyArray adjArray = buildAdjacencyArray(M);
    saveAdjacencyArray(adjArray, adjArrayFile);

    cout << "\nУпражнение 3. Восстановление последовательности рёбер" << endl;
    vector<pair<int, int>> restoredEdges = restoreEdges(adjArray);
    saveEdges(restoredEdges, restoredEdgesFile);

    cout << "\nВсе файлы успешно записаны!" << endl;

    return 0;
}